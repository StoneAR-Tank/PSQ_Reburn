#pragma once
#include <xaudio2.h>
struct Audio {
    ComPtr<IXAudio2> engine;
    IXAudio2MasteringVoice* master=nullptr;
    IXAudio2SourceVoice* source=nullptr;
    struct Block{const BYTE* data;UINT32 size;};
    vector<Block> sound;
    bool quiet=false,game=false;
    int bus=0;
    float volume=.77f;
    bool available()const{return source!=nullptr;}
    void load(){
        for(int id=120;id<=132;id++){
            if(id==130)continue;
            Reader data(id);
            data.tag("RIFF");auto n=data.get<UINT32>();require(n==data.size(),"RIFF length");
            data.tag("WAVE");data.tag("fmt ");require(data.get<UINT32>()==16,"PCM");
            require(data.get<UINT16>()==1&&data.get<UINT16>()==2&&data.get<UINT32>()==48000,"Studio audio format");
            require(data.get<UINT32>()==192000&&data.get<UINT16>()==4&&data.get<UINT16>()==16,"Audio channels");
            data.tag("data");auto samples=data.get<UINT32>();
            require(samples==12*192000u&&samples==data.size(),"Sample length");
            sound.push_back({data.p,samples});
        }
    }
    bool open(bool silentTest=false){
        if(FAILED(XAudio2Create(&engine)))return false;
        if(FAILED(engine->CreateMasteringVoice(&master)))return false;
        if(silentTest)hr(master->SetVolume(0.f));
        WAVEFORMATEX fmt{WAVE_FORMAT_PCM,2,48000,192000,4,16,0};
        if(FAILED(engine->CreateSourceVoice(&source,&fmt,0,2.0f)))return false;
        return true;
    }
    void halt(){
        if(!source)return;
        source->Stop();source->FlushSourceBuffers();
    }
    // Up to two milliseconds on either side. Keep cuts near the quietest
    // stereo sample so replaying a very short mark doesn't chop a bass hit.
    static UINT32 nearZero(const Block& pcm,UINT32 index){
        if(index==0||index>=576000)return index;
        int best=65537;
        UINT32 edge=index;
        for(UINT32 i=index>95?index-95:0;i<min(576000u,index+96);++i){
            short pair[2];memcpy(pair,pcm.data+4*i,4);
            int cost=abs(int(pair[0]))+abs(int(pair[1]))+abs(int(index)-int(i));
            if(cost<best){best=cost;edge=i;}
        }
        return edge;
    }
    bool play(double pos,float speed,bool enabled,bool wings,double end=12.){
        if(!source)return false;
        halt();
        if(!enabled||quiet||pos>=12)return false;
        auto& block=sound.at(bus?bus:game?(wings?10:11):wings?0:9);
        XAUDIO2_BUFFER audio{};
        audio.Flags=XAUDIO2_END_OF_STREAM;
        audio.PlayBegin=nearZero(block,UINT32(clamp(pos*48000.,0.,575999.)));
        const auto stop=nearZero(block,UINT32(clamp(end*48000.,0.,576000.)));
        if(stop<=audio.PlayBegin)return false;
        audio.PlayLength=stop-audio.PlayBegin;
        audio.AudioBytes=block.size;audio.pAudioData=block.data;
        if(FAILED(source->SetVolume(volume))||FAILED(source->SetFrequencyRatio(speed))||FAILED(source->SubmitSourceBuffer(&audio)))return false;
        return SUCCEEDED(source->Start());
    }
    ~Audio(){
        if(source)source->DestroyVoice();if(master)master->DestroyVoice();
        if(engine)engine->StopEngine();
    }
};
enum Command{
    Prev=1, Toggle, Next, Slow, Restart, Loop, Mute, Stems, Less, More, Director, Straight, Profile, Rear, High, Orbit, Three, Compare, BodyType, Flash, Wings, Skin, Info, Hide, Snap, Full, Outline, Scrub, Quit, AudioMix, Arrival, SetRange, InPoint, OutPoint, ResetRange, Lower, Taller, ResetHeight, ShapeDown, ShapeUp, ShapeRange, Timing, Focus, ReturnNow, Angle, Normal, Expansion, Breakdown,
    Reference,Single,Trace,SwapPose,WeightDown,WeightUp,WeightSet,MixTrack,ToLeft,ToRight
};
struct Mixer {
    inline static const wchar_t* const splitNames[]={L"仅身形",L"仅身高",L"同步渐变"};
    Audio audio;
    bool repeat=true,running=true,tools=true,help=false,stems=false;
    int view=2;
    int layout=4;
    float speed=1;
    double cursor=0,lo=0,hi=12.;
    int marked=0;
    double first()const{return marked==2?lo:0.;}
    double fade=0;
    wstring notice;
    inline static const wstring names[]={L"绯夜加冕",L"起誓 · 双重心跳",L"消融 · 逆向衣料",L"冠阵 · 风压与共鸣",L"织装 · 扣合",L"封印 · 下沉",L"破壳 · 碎晶",L"展翼 · 振翅",L"落地 · 余响"};
    inline static const wstring views[]={L"运镜",L"正面",L"侧面",L"后 45°",L"俯视",L"自由",L"斜侧"};
    inline static const float beats[]={0,.60f,.88f,1.21f,1.75f,1.96f,2.36f,2.76f,3.16f,3.56f,4.f,4.20f,4.63f,4.78f,4.93f,5.08f,5.23f,5.38f,5.93f,6.2f,7.4f,7.88f,8.22f,8.65f,8.79f,9.f,9.36f,9.9f};
    float time()const{return float(cursor-.6);}
    bool proof()const{return layout>=4;}
    int panes()const{return layout==0||layout==5?1:layout==2?2:3;}
    inline static constexpr float refStops[]={-.60f,.14f,2.4f,4.66f,5.40f,6.14f,8.4f,10.66f,11.4f};
    wstring section()const{
        if(proof())return cursor<.74?L"原始身形":cursor<5.26?L"身形渐变":cursor<6.74?L"目标身形":cursor<11.26?L"身形复原":L"原始身形";
        const float x=time();
        if(x<0)return L"序章";
        if(x<.60f)return L"起誓";
        if(x<1.22f)return L"旧衣消融";
        if(x<2.76f)return L"身形渐变";
        if(x<4.20f)return L"弧光织装";
        if(x<4.63f)return L"落印";
        if(x<5.5f)return L"破壳展翼";
        if(x<6.2f)return L"轻落";
        if(x<7.4f)return L"魅魔形态";
        if(x<8.22f)return L"解除变身";
        if(x<9.36f)return L"身形复原";
        if(x<9.9f)return L"旧衣归位";
        return L"原形";
    }
    void shot(Camera& c,float t)const{
        c.grid=false;c.fixed=true;c.directed=view==0;
        if(view==5)return;
        c.slide=0.f;
        if(view==0){
            // One uninterrupted 3/4 dolly. Avoid zooming during the scale curve.
            float launch=smooth(-.12f,.9f,t);
            float release=smooth(5.27f,6.22f,t);
            float back=smooth(7.34f,7.98f,t),settle=smooth(9.18f,10.24f,t);
            c.az=72.f-34.f*smooth(-.60f,2.28f,t)+49.f*smooth(1.96f,5.57f,t)+38.f*smooth(6.08f,8.82f,t)-53.f*smooth(8.89f,10.88f,t);
            c.alt=4.4f-3.8f*smooth(.05f,1.64f,t)+11.8f*smooth(1.82f,4.18f,t)-6.5f*release-1.6f*back;
            c.zoom=1.242f-.267f*launch-.033f*smooth(2.67f,3.86f,t)+.163f*release-.17f*back+.293f*settle;
            c.pan=-17.15f+26.65f*launch-19.5f*release+22.6f*back-29.75f*settle;
        }else{
            c.az=view==1?90.f:view==2?0.f:view==3?-51.f:view==6?62.f:78.f;
            c.alt=view==4?52.f:5.6f;c.zoom=view==4?1.02f:.975f;c.pan=.82f;
        }
        if(proof()){
            c.directed=false;
            if(view==0){c.az=90.f-90.f*cosf(float(cursor)*pi/6.f);c.alt=4.f;}
            c.zoom=(view==1||view==0||view==6)?1.082f:1.165f;
            if(view==4)c.zoom=1.04f;
            c.pan=1.8f;
            if(tools){c.zoom*=.878f;c.pan-=1.9f;}
            return;
        }
        if(layout==2&&view==0){c.az=62.f;c.alt=5.6f;c.pan=.82f;}
        if((layout==2||layout==3)&&view!=4)c.zoom=.91f;
        if(tools){c.zoom*=layout==2?.90f:.831f;c.pan-=3.2f;}
    }
};
