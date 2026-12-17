// Decode the delivered H.264/AAC stream on the host, no preview windows or audio playback.
#define NOMINMAX
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <wrl.h>
#include <algorithm>
#include <filesystem>
#include <cmath>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>
using namespace Microsoft::WRL;
using namespace std;
namespace fs=std::filesystem;
static void check(HRESULT h){if(FAILED(h)){cerr<<"MF failure 0x"<<hex<<h<<dec<<endl;throw runtime_error("host decoder");}}
static void ensure(bool value,const char* problem){if(!value)throw runtime_error(problem);}
template<class T> T attr(IMFMediaType* type,REFGUID key){UINT32 val=0;check(type->GetUINT32(key,&val));return T(val);}
static void picture(const fs::path& f,BYTE* base,unsigned stride,unsigned uvStart,int w,int h){
    // 1/2 size contact frames for human review only.
    unsigned half=w/2,high=h/2,bytes=(3*half+3)&~3;
    BITMAPFILEHEADER header{};BITMAPINFOHEADER info{};
    header.bfType=0x4d42;header.bfOffBits=sizeof(header)+sizeof(info);header.bfSize=header.bfOffBits+bytes*high;
    info.biSize=sizeof(info);info.biWidth=half;info.biHeight=-(int)high;info.biBitCount=24;info.biPlanes=1;info.biCompression=BI_RGB;
    ofstream o(f,ios::binary);o.write((char*)&header,sizeof(header));o.write((char*)&info,sizeof(info));
    vector<BYTE> row(bytes);
    auto sat=[](float u){return BYTE(std::clamp(u+.5f,0.f,255.f));};
    for(unsigned y=0;y<high;y++){
        BYTE* yp=base+stride*(2*y);BYTE* cp=base+uvStart+stride*y;
        for(unsigned x=0;x<half;x++){
            auto k=x*2;float u=cp[k]-128.f,v=cp[k+1]-128.f,a=((yp[k]+yp[k+1]+yp[stride+k]+yp[stride+k+1])*.25f-16)*1.16438f;
            row[3*x]=sat(a+2.1124f*u);row[3*x+1]=sat(a-.2132f*u-.5329f*v);row[3*x+2]=sat(a+1.7927f*v);
        }
        o.write((char*)row.data(),row.size());
    }
}
static void validate(fs::path path,bool audio,int no){
    ComPtr<IMFSourceReader> source;
    check(MFCreateSourceReaderFromURL(path.c_str(),nullptr,&source));
    DWORD stream=audio?MF_SOURCE_READER_FIRST_AUDIO_STREAM:MF_SOURCE_READER_FIRST_VIDEO_STREAM;
    check(source->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS,FALSE));check(source->SetStreamSelection(stream,TRUE));
    ComPtr<IMFMediaType> native,out,mt;check(source->GetNativeMediaType(stream,0,&native));
    GUID media{};check(native->GetGUID(MF_MT_SUBTYPE,&media));
    ensure(media==(audio?MFAudioFormat_AAC:MFVideoFormat_H264),"unexpected media");
    check(MFCreateMediaType(&out));check(out->SetGUID(MF_MT_MAJOR_TYPE,audio?MFMediaType_Audio:MFMediaType_Video));
    check(out->SetGUID(MF_MT_SUBTYPE,audio?MFAudioFormat_PCM:MFVideoFormat_NV12));
    check(source->SetCurrentMediaType(stream,nullptr,out.Get()));check(source->GetCurrentMediaType(stream,&mt));
    UINT32 w{},h{},rate{},den{},bits{},channels{};
    if(audio){
        rate=attr<int>(mt.Get(),MF_MT_AUDIO_SAMPLES_PER_SECOND);channels=attr<int>(mt.Get(),MF_MT_AUDIO_NUM_CHANNELS);bits=attr<int>(mt.Get(),MF_MT_AUDIO_BITS_PER_SAMPLE);
        ensure(rate==48000&&channels==2&&bits==16,"PCM layout");
    }else{
        check(MFGetAttributeSize(mt.Get(),MF_MT_FRAME_SIZE,&w,&h));check(MFGetAttributeRatio(mt.Get(),MF_MT_FRAME_RATE,&rate,&den));
        ensure(rate==60*den&&h==720&&w==1280,"video geometry or rate");
    }
    int n=0;LONGLONG first=0,last=0,stepMax=0;long long samples=0,pre=0,post=0;int peak=0;
    for(;;){
        DWORD flags=0;LONGLONG stamp=0;ComPtr<IMFSample> sample;
        check(source->ReadSample(stream,0,nullptr,&flags,&stamp,&sample));
        if(flags&MF_SOURCE_READERF_ENDOFSTREAM)break;
        if(!sample)continue;
        if(n==0)first=stamp;
        if(n>0)stepMax=max(stepMax,stamp-last);
        last=stamp;
        if(true||n==0||n==146||n==180||n==222||n==366||n==540||n==563||n==660){
            ComPtr<IMFMediaBuffer> buf;check(sample->ConvertToContiguousBuffer(&buf));DWORD length=0;BYTE* p=nullptr;
            check(buf->Lock(&p,nullptr,&length));
            if(audio){
                for(DWORD i=0;i<length/2;i++){
                    int v=((const short*)p)[i];peak=max(peak,abs(v));if(stamp<80000000)pre+=1LL*v*v;else post+=1LL*v*v;
                }
                samples+=length/4;
            }else{
                unsigned stride=MFGetAttributeUINT32(mt.Get(),MF_MT_DEFAULT_STRIDE,w);
                if(stride<w||stride>w+640||length<stride*h*3/2)stride=w;
                ensure(length>=stride*h*3/2,"truncated surface");
                unsigned padded=(h+15)&~15u;
                unsigned storedH=length>=stride*padded*3/2?padded:h;
                if(!n)cout<<"NV12 stride="<<stride<<" visible="<<h<<" padded="<<storedH<<" bytes="<<length<<endl;
                int grey=0; for(unsigned y=0;y<h;y+=4)for(unsigned x=0;x<w;x+=4){int c=p[y*stride+x];if(c>=191&&c<=199)grey++;}if(grey>700)cout<<"inspect "<<n<<" "<<grey<<endl;
            }
            check(buf->Unlock());
        }
        ++n;
    }
    if(audio){
        cout<<no<<" AAC decoded stereo "<<rate<<" samples="<<samples<<" peak="<<peak<<" hasIn="<<(pre>0)<<" hasReturn="<<(post>0)<<endl;
        ensure(abs(samples-48*48000)<5000&&pre>0&&post>0&&peak>0&&peak<32767,"AAC content");
    }else{
        cout<<no<<" H264 decoded "<<w<<"x"<<h<<" @"<<rate/double(den)<<" frames="<<n<<" span="<<(last-first)/1e7<<" maxStepMs="<<stepMax/10000.<<endl;
        ensure(n==2880&&abs(last-first-(2879LL*10000000)/60)<1600&&stepMax<171000,"Frame continuity");
    }
}
int wmain(int argc,wchar_t** argv){
    try{
        check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
        fs::create_directories("decoded");
        for(int i=1;i<argc;i++){
            auto file=fs::absolute(argv[i]);auto name=file.filename().wstring();
            validate(file,false,i);
            if(name.find(L"Transformation")!=wstring::npos||name.find(L"Shape-Height")!=wstring::npos)
                validate(file,true,i);
        }
        MFShutdown();CoUninitialize();
        return 0;
    }catch(const exception& ex){cerr<<ex.what()<<endl;return 1;}
}

