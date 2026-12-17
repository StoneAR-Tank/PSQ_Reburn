#include "ritual_render.hpp"
#include <chrono>
#include "audition.hpp"
#include "canvas_core.hpp"
using Clock=chrono::steady_clock;
struct Lab{
    Bank bank; Stage stage;Camera cam;unique_ptr<GPU> gpu;
    void open(HWND window,int w,int h){
        gpu=make_unique<GPU>(bank,window);
        gpu->resize(w,h);gpu->fire.prepare(bank);cam.grid=false;cam.fixed=true;cam.az=78;cam.alt=9.4f;cam.zoom=.904f;
    }
    void draw(float time,int grid=0){
        stage.ticks=int(round(time*120));
        Pose z;V root;float yaw0;
        if(grid>=4)bank.at("ritual").sample(gpu->dial.pose*30,z,root,yaw0);
        else if(time<bloom::startBack)bank.at("ritual").sample(clamp(time,0.f,6.2f)*30,z,root,yaw0);
        else bank.at("reverse").sample(clamp(time-bloom::startBack,0.f,2.5f)*30,z,root,yaw0);
        // The two HKX clips have constant local digit lengths. Adopt the
        // studio hand's actual NIF bind length and keep all authored rotations.
        for(int j=67;j<=96;++j){
            const auto& parent=bank.rest[bank.parent[j]];
            z[j].p=parent.q.inv().rot(bank.rest[j].p-parent.p);
        }
        bank.compose(z,stage.lane[0].abs);
        gpu->clock=time;
        gpu->time=bloom::fxTime(time);
        auto framing=cam;
        float extra=grid==0&&cam.directed?clamp((gpu->dial.target-108)/8.f,0.f,1.f):0.f;
        framing.zoom*=1.f-.060f*extra;framing.pan+=4.5f*extra;
        framing.az=76-23*smooth(0.f,2.6f,time)+44*smooth(2.6f,5.6f,time)+24*smooth(5.7f,7.9f,time)-46*smooth(8.1f,10.6f,time);
        framing.alt=4+5*smooth(.4f,3.f,time)-7*smooth(3.6f,5.4f,time);
        framing.zoom=.99f-.15f*smooth(.2f,2.f,time)-.06f*smooth(3.7f,4.7f,time)+.16f*smooth(5.5f,6.4f,time)-.134f*smooth(7.3f,8.1f,time)+.19f*smooth(9.1f,10.4f,time);
        framing.pan=12+13*smooth(.1f,2.f,time)-15*smooth(5.f,6.2f,time)+13*smooth(7.4f,8.f,time)-12*smooth(9.f,10.f,time);
        if(!gpu->style){float r=smooth(1.4f,4.95f,time)-smooth(8.2f,10.4f,time);framing.az-=183*r;framing.zoom+=.058f*r;framing.pan+=0*r;} 
        float closeUp=1-smooth(.63f,1.68f,time);
        framing.az=mix(framing.az,90.f,closeUp);
        framing.zoom=mix(framing.zoom,2.60f,closeUp);
        framing.pan=mix(framing.pan,-32.f+19*smooth(.01f,.75f,time),closeUp);
        if(gpu->style){
            float focus=smooth(5.46f,6.25f,time)-smooth(7.24f,7.96f,time);
            float close=smooth(6.24f,6.62f,time)-smooth(6.93f,7.32f,time);
            framing.zoom+=(.75f+1.44f*close)*focus;
            framing.pan-=24*close;
            framing.az=mix(framing.az,87.f,focus);
            framing.pan-=10*focus;
        }
        gpu->frame(bank,stage,framing,grid);
    }
};
#include "player.inc"
#include "validation.inc"
static int offline(int argc,wchar_t** argv){
    auto run=make_unique<Lab>();auto& lab=*run;
    fs::path folder=argc>2?argv[2]:L"preview";fs::create_directories(folder);
    int w=argc>3?_wtoi(argv[3]):1280,h=argc>4?_wtoi(argv[4]):800;
    lab.open(nullptr,w,h);auto& g=*lab.gpu;
    g.dial.step=false;
    g.regalia.actual=false;
    auto start=Clock::now();size_t peak=0;int count=0;
    auto shot=[&](float t,int layout,const wstring& file){
        lab.draw(t,layout);peak=max(peak,g.fire.lines.size());g.save(folder/file);count++;
    };
    if(wstring(argv[1])==L"--sample"){
        require(argc>=9,"--sample directory width height view layout step t1 ...");
        Mixer m;m.tools=false;m.view=_wtoi(argv[5]);m.layout=_wtoi(argv[6]);g.dial.step=_wtoi(argv[7])!=0;
        wchar_t set[32]={};if(GetEnvironmentVariableW(L"MORPH_HEIGHT",set,32))g.dial.target=clamp(_wtoi(set),90,116);
        if(GetEnvironmentVariableW(L"MORPH_RANGE",set,32))g.dial.body=clamp(_wtoi(set),0,100);
        if(GetEnvironmentVariableW(L"MORPH_DURATION",set,32))g.dial.profile=clamp(_wtoi(set),0,2);
        if(GetEnvironmentVariableW(L"MORPH_YARIN",set,32))g.dial.yarin7=_wtoi(set)==7;
        if(GetEnvironmentVariableW(L"MORPH_POSE",set,32))g.dial.pose=float(_wtof(set));
        if(GetEnvironmentVariableW(L"MORPH_WEIGHT",set,32))g.dial.weight=clamp(_wtoi(set),0,100);
        for(int i=8;i<argc;i++){
            float t=float(_wtof(argv[i]));m.cursor=t+.6;m.shot(lab.cam,t);
            if(GetEnvironmentVariableW(L"MORPH_ZOOM",set,32))lab.cam.zoom=clamp(float(_wtof(set)),.40f,8.f);
            if(GetEnvironmentVariableW(L"MORPH_SLIDE",set,32))lab.cam.slide=clamp(float(_wtof(set)),-105.f,105.f);
            if(GetEnvironmentVariableW(L"MORPH_PAN",set,32))lab.cam.pan=clamp(float(_wtof(set)),-128.f,105.f);
            if(GetEnvironmentVariableW(L"MORPH_TRACE",set,32))g.dial.trace=_wtoi(set)!=0;
            if(GetEnvironmentVariableW(L"MORPH_NEUTRAL",set,32))lab.cam.clay=_wtoi(set)!=0;
            shot(t,_wtoi(argv[6]),to_wstring(int(round(t*1000)))+L".png");
        }
    }else if(wstring(argv[1])==L"--frames"){
        int layout=argc>5?_wtoi(argv[5]):0;
        for(int i=6;i<argc;i++){
            float t=float(_wtof(argv[i]));
            shot(t,layout,to_wstring(int(round(t*1000)))+L".png");
        }
    }else {
        for(int i=0;i<=114;i++){
            lab.draw(i*.1f);peak=max(peak,g.fire.lines.size());count++;
        }
        shot(2.84f,1,L"test.jpg");
    }
    ofstream log(folder/L"smoke.txt");
    log<<count<<" frames, "<<w<<"x"<<h<<" msaa="<<g.ms<<" warp="<<g.warp<<" maxVertices="<<peak<<" fkError="<<lab.bank.worstFK
    <<" wall="<<chrono::duration<double>(Clock::now()-start).count()<<endl;
    return 0;
}
int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int){
    SetProcessDPIAware();
    int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    int status=1;
    try{
        if(argc==1||wstring(argv[1])==L"--probe"){auto app=make_unique<Player>();status=app->run(argc>1);}
        else if(wstring(argv[1])==L"--film"||wstring(argv[1])==L"--test")status=exercise(argc,argv);
        else status=offline(argc,argv);
    }catch(const exception& e){
        ofstream("ritual_error.txt")<<e.what()<<endl;
        if(argc<2)MessageBoxA(nullptr,e.what(),"Helena Studio",MB_OK|MB_ICONERROR);
    }
    LocalFree(argv);CoUninitialize();return status;
}


