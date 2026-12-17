struct Player{
    Lab lab;Mixer m;HUD hud;
    HWND win=nullptr;bool shown=false,sizing=false,pan=false,busy=false;
    int drag=0;POINT old{};RECT restore{};
    Clock::time_point tick=Clock::now();
    void sound(){m.audio.play(m.cursor,m.speed,m.running,lab.gpu->parts&2,m.hi);tick=Clock::now();}
    void say(const wstring& s){m.notice=s;m.fade=1.8;}
    void seek(double pos,bool pause=true){
        m.cursor=clamp(pos,0.,12.);
        if(pause)m.running=false;
        sound();
    }
    void advance(double delta){
        if(m.running){
            m.cursor+=delta*m.speed;
            if(m.cursor>=m.hi){
                if(m.repeat)m.cursor=m.first()+fmod(m.cursor-m.hi,m.hi-m.first());else{m.cursor=m.hi;m.running=false;}
                sound();
            }
        }
        m.fade=max(0.,m.fade-delta);
    }
    void draw(){
        if(m.view!=5)m.shot(lab.cam,m.time());
        lab.draw(m.time(),m.layout);
        hud.draw(*lab.gpu,m);
    }
    void snapshot(){
        auto dir=fs::path();wchar_t path[32768]{};GetModuleFileNameW(nullptr,path,32768);
        dir=fs::path(path).parent_path()/L"captures";
        error_code ec;fs::create_directories(dir,ec);
        if(ec){say(L"截图目录不可写");return;}
        auto file=dir/(wstring(m.layout==2?L"Compare-":lab.gpu->dial.step?L"Step-":L"Morph-")+to_wstring(int(round(m.time()*1000)))+L"ms-"+to_wstring(GetTickCount64())+L".png");
        lab.draw(m.time(),m.layout);lab.gpu->save(file);
        say(L"已保存到 captures");
    }
    void full(){
        if(!win)return;
        if(!shown){
            GetWindowRect(win,&restore);MONITORINFO mi{sizeof(mi)};
            GetMonitorInfoW(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&mi);
            auto r=mi.rcMonitor;shown=true;
            SetWindowLongPtrW(win,GWL_STYLE,WS_POPUP|WS_VISIBLE|WS_CLIPCHILDREN);
            SetWindowPos(win,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
        }else{
            shown=false;SetWindowLongPtrW(win,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
            SetWindowPos(win,HWND_TOP,restore.left,restore.top,restore.right-restore.left,restore.bottom-restore.top,SWP_FRAMECHANGED);
        }
    }
    void command(int key,bool shift=false){
        auto& g=*lab.gpu;auto& audio=m.audio;
        if(key!=Stems)m.stems=false;
        if(key!=Info)m.help=false;
        if(key>=100&&key<=108){audio.bus=key-100;if(audio.bus)audio.game=false;audio.quiet=false;sound();return;}
        if(key>=Director&&key<=Orbit){m.view=key-Director;if(key==Orbit)lab.cam.directed=false;if(m.layout==1||key==Director)m.layout=0;return;}
        switch(key){
        case Prev:case Next:{
            int k=key==Next?1:-1;
            if(shift){
                float x=k>0?11.4f:-.6f;
                for(float beat:Mixer::beats){
                    if(k>0&&beat>m.time()+.003f)x=min(x,beat);
                    if(k<0&&beat<m.time()-.003f)x=max(x,beat);
                }
                seek(double(x)+.6);
            }else seek((round(m.cursor*60)+k)/60.);
            break;}
        case SetRange:command(!m.marked?InPoint:m.marked==1?OutPoint:ResetRange);break;
        case InPoint:
            if(m.cursor>11.88){say(L"请向前移动起点，片段至少需要 0.12 秒");break;}
            m.marked=1;m.lo=m.cursor;m.hi=12.;say(L"已设起点，移动到收尾位置按 O");sound();break;
        case OutPoint:
            if(!m.marked||m.cursor<m.lo+.12){say(L"先用 I 设置起点，终点至少再晚 0.12 秒");break;}
            m.hi=m.cursor;m.marked=2;m.repeat=true;m.running=true;
            seek(m.lo,false);say(L"正在循环所选片段，按 P 恢复全段");break;
        case ResetRange:m.lo=0;m.hi=12.;m.marked=0;sound();say(L"已恢复全段");break;
        case Toggle:if(m.cursor>=m.hi||m.cursor<m.first())m.cursor=m.first();m.running=!m.running;sound();break;
        case Slow:m.speed=m.speed==1.f?.5f:m.speed==.5f?.25f:1.f;sound();break;
        case Restart:m.running=true;seek(m.first(),false);break;
        case Loop:m.repeat=!m.repeat;break;
        case Mute:audio.quiet=!audio.quiet;sound();if(!audio.available())say(L"没有可用音频设备");break;
        case Stems:m.stems=!m.stems;break;
        case Less:case More:audio.volume=clamp(audio.volume+(key==More?.1f:-.1f),0.f,1.f);
            if(audio.source)audio.source->SetVolume(audio.volume);say(L"音量  "+to_wstring(int(round(audio.volume*100)))+L" %");break;
        case Three:m.layout=m.layout==1?0:1;g.dial.step=false;m.fade=0;break;
        case Compare:m.layout=m.layout==2?0:2;if(m.layout==2&&m.view==0)m.view=6;g.dial.step=false;m.fade=0;break;
        case Breakdown:m.layout=m.layout==3?0:3;if(m.layout==3&&m.view==0)m.view=6;g.dial.step=false;m.fade=0;break;
        case BodyType:m.layout=0;g.dial.step=!g.dial.step;say(g.dial.step?L"瞬切示意 · 相同动作和身形端点":L"平滑渐变");break;
        case Expansion:g.dial.expand=!g.dial.expand;say(g.dial.expand?L"丰盈 · 身形端点对调":L"收束 · 两套装备的原有身形");break;
        case Normal:g.dial={};m.layout=0;m.view=6;say(L"已恢复默认身形和高度");break;
        case Angle:m.view=6;if(m.layout==1)m.layout=0;break;
        case Lower:case Taller:case ResetHeight:
            g.dial.target=key==ResetHeight?100:clamp(g.dial.target+(key==Taller?1:-1),90,116);
            say(L"目标身高  "+to_wstring(g.dial.target)+L"%");break;
        case ShapeRange:case ShapeDown:case ShapeUp:
            if(key==ShapeRange)g.dial.body=g.dial.body<=0?100:max(0,g.dial.body-25);
            else g.dial.body=clamp(g.dial.body+(key==ShapeUp?5:-5),0,100);
            say(L"身形变化幅度  "+to_wstring(g.dial.body)+L"%");break;
        case Timing:
            g.dial.profile=(g.dial.profile+1)%3;
            say(g.dial.profile==0?L"轻快 · 缩短形变窗口":g.dial.profile==1?L"自然 · 顺着法阵舒展":L"舒缓 · 提前开始，缓缓落定");break;
        case Focus:
            if(m.marked==2&&m.lo==1.20&&m.hi==4.73){m.lo=0;m.hi=12;m.marked=0;say(L"已恢复全段");sound();break;}
            m.lo=1.20;m.hi=4.73;m.repeat=true;m.running=true;m.marked=2;seek(m.lo,false);say(L"循环形变段 · 再按 F 恢复全段");break;
        case ReturnNow:
            m.lo=0;m.hi=12;m.marked=0;m.running=true;seek(7.8,false);break;
        case Flash:g.amount=g.amount==1.f?.47f:1.f;break;
        case Wings:g.parts^=2;if(audio.bus)audio.bus=0;sound();break;
        case Outline:g.regalia.actual=!g.regalia.actual;g.regalia.delayProfile=0;say(g.regalia.actual?L"已切换到 NIF 模型回读":L"已切换到演示版法阵");break;
        case AudioMix:audio.bus=0;audio.game=!audio.game;audio.quiet=false;sound();
            say(audio.game?L"游戏用单声道片段 · 60 帧触发模拟":L"立体声成片");break;
        case Arrival:g.regalia.actual=true;g.regalia.delayProfile=(g.regalia.delayProfile+1)%3;
            say(!g.regalia.delayProfile?L"按时挂接":g.regalia.delayProfile==1?L"模拟 3.25 秒挂接 · 观察光纹交接":L"模拟 4.45 秒挂接 · 已过拍的衣物直接显色");break;
        case Info:m.help=!m.help;break;
        case Hide:m.tools=!m.tools;break;
        case Snap:snapshot();break;
        case Full:full();break;
        case Quit:if(win)DestroyWindow(win);break;
        }
    }
    void key(int k){
        if(k=='I'){command(InPoint);return;}
        if(k=='O'){command(OutPoint);return;}
        if(k=='P'){command(ResetRange);return;}
        if(k=='G'){command(Outline);return;}
        if(k=='A'){command(AudioMix);return;}
        if(k=='D'){command(ResetHeight);return;}
        if(k=='6'){command(Angle);return;}
        if(k==VK_UP||k==VK_DOWN){command(k==VK_UP?Taller:Lower);return;}
        if(k==VK_OEM_4||k==VK_OEM_6){command(k==VK_OEM_4?ShapeDown:ShapeUp);return;}
        if(k=='T'){command(Timing);return;}
        if(k=='X'){command(Breakdown);return;}
        if(k=='E'){command(Expansion);return;}
        if(k=='J'){command(ReturnNow);return;}
        if(k=='F'){command(Focus);return;}
        if(k=='0'){command(Normal);return;}
        if(k>='1'&&k<='5'){command(Director+k-'1');return;}
        if(k==VK_ESCAPE){if(m.help)m.help=false;else if(m.stems)m.stems=false;else if(shown)full();else if(!m.tools)m.tools=true;else command(Quit);return;}
        for(auto [vk,act]:initializer_list<pair<int,Command>>{
            {VK_LEFT,Prev},{VK_RIGHT,Next},{VK_SPACE,Toggle},{'R',Restart},{'S',Slow},{'M',Mute},{'B',BodyType},{'V',Three},{'W',Wings},{'H',Hide},{'C',Compare},{'L',Flash},{VK_F11,Full},{VK_F12,Snap},{VK_F1,Info}}){
            if(k==vk){command(act,(GetKeyState(VK_SHIFT)&0x8000)!=0);break;}
        }
    }
    void scrub(float x){seek(12.*sat((x/hud.scale-hud.tx0)/max(hud.tx1-hud.tx0,1.f)));}
    void mouse(UINT msg,WPARAM wp,LPARAM lp){
        int x=GET_X_LPARAM(lp),y=GET_Y_LPARAM(lp);hud.mx=float(x);hud.my=float(y);
        if(msg==WM_LBUTTONDBLCLK){if(hud.hit(float(x),float(y))==0)command(Director);return;}
        if(msg==WM_LBUTTONDOWN||msg==WM_RBUTTONDOWN){
            int k=hud.hit(float(x),float(y));
            if(k==Scrub){drag=2;scrub(float(x));}
            else if(k){command(k);return;}
            else if(m.help||m.stems){m.help=m.stems=false;return;}
            else{pan=msg==WM_RBUTTONDOWN;drag=1;}
            old={x,y};SetCapture(win);
        }else if(msg==WM_MOUSEMOVE){
            if(drag==1){
                command(Orbit);
                if(pan)lab.cam.pan=clamp(lab.cam.pan+float(y-old.y)*.16f/lab.cam.zoom,-72.f,79.f);
                else lab.cam.turn((x-old.x)*.31f,(y-old.y)*.209f);
            }
            if(drag==2)scrub(float(x));
            old={x,y};
        }else if(msg==WM_MOUSEWHEEL){
            POINT pt{x,y};ScreenToClient(win,&pt);
            int target=hud.hit(float(pt.x),float(pt.y));
            if(target==ResetHeight||target==Lower||target==Taller){command(GET_WHEEL_DELTA_WPARAM(wp)>0?Taller:Lower);return;}
            if(target==ShapeRange){command(GET_WHEEL_DELTA_WPARAM(wp)>0?ShapeUp:ShapeDown);return;}
            command(Orbit);lab.cam.zoom=clamp(lab.cam.zoom*expf(float(GET_WHEEL_DELTA_WPARAM(wp))*.000876f),.56f,3.72f);
        }else {drag=0;if(GetCapture()==win)ReleaseCapture();}
    }
    static LRESULT CALLBACK proc(HWND h,UINT u,WPARAM w,LPARAM l){
        if(u==WM_NCCREATE){SetWindowLongPtrW(h,GWLP_USERDATA,(LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);}
        auto self=reinterpret_cast<Player*>(GetWindowLongPtrW(h,GWLP_USERDATA));
        if(!self)return DefWindowProcW(h,u,w,l);
        try{
            switch(u){
            case WM_ERASEBKGND:return 1;
            case WM_DESTROY:PostQuitMessage(0);return 0;
            case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize={850,544};return 0;
            case WM_KEYDOWN:if(!(l&(1<<30))||w==VK_LEFT||w==VK_RIGHT||w==VK_UP||w==VK_DOWN||w==VK_OEM_4||w==VK_OEM_6)self->key(int(w));return 0;
            case WM_SIZE:if(self->lab.gpu&&w!=SIZE_MINIMIZED)self->lab.gpu->resize(LOWORD(l),HIWORD(l));return 0;
            case WM_ENTERSIZEMOVE:self->sizing=true;self->m.audio.halt();return 0;
            case WM_EXITSIZEMOVE:self->sizing=false;self->sound();return 0;
            case WM_ACTIVATEAPP:if(!w&&self->lab.gpu){self->m.running=false;self->m.audio.halt();}return 0;
            case WM_MOUSEMOVE:case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_RBUTTONDOWN:case WM_RBUTTONUP:case WM_LBUTTONDBLCLK:case WM_MOUSEWHEEL:
                if(self->lab.gpu)self->mouse(u,w,l);return 0;
            case WM_CAPTURECHANGED:self->drag=0;return 0;
            }
        }catch(const exception& ex){MessageBoxA(h,ex.what(),"Helena Studio",MB_OK|MB_ICONERROR);PostQuitMessage(1);return 0;}
        return DefWindowProcW(h,u,w,l);
    }
    int run(bool probe=false){
        auto inst=GetModuleHandleW(nullptr);
        WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.style=CS_DBLCLKS;wc.hInstance=inst;
        wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hIcon=LoadIconW(inst,MAKEINTRESOURCEW(1));wc.lpszClassName=L"HelenaRitual";
        RegisterClassW(&wc);
        RECT space;SystemParametersInfoW(SPI_GETWORKAREA,0,&space,0);
        int w=min(int((space.right-space.left)*.89f),int((space.bottom-space.top)*1.43f)),h=w*10/16;
        win=CreateWindowW(wc.lpszClassName,L"绯夜加冕   /   PSQ 0.5  ·  身形与身高预演    —    本地演示台",WS_OVERLAPPEDWINDOW,
            (space.right+space.left-w)/2,(space.bottom+space.top-h)/2,w,h,nullptr,nullptr,inst,this);
        require(win!=nullptr,"Creating viewer");
        RECT rect;GetClientRect(win,&rect);
        lab.open(win,rect.right,rect.bottom);
        if(probe){
            // Use the real window, swap chain and pointer path, without displaying
            // the window, touching other processes or opening any audio output.
            auto& g=*lab.gpu;
            m.running=false;m.cursor=2.68;draw();g.present();
            require(g.swap&&m.layout==2,"Initial swap chain");
            auto pointer=[&](int key,bool wheel){
                for(auto& a:hud.keys) if(a.key==key){
                    auto r=a.r;
                    POINT pt{LONG(hud.scale*(r.left+r.right)/2),LONG(hud.scale*(r.top+r.bottom)/2)};
                    if(wheel)ClientToScreen(win,&pt);
                    mouse(wheel?WM_MOUSEWHEEL:WM_LBUTTONDOWN,wheel?MAKEWPARAM(0,WHEEL_DELTA):0,MAKELPARAM(pt.x,pt.y));
                    return;
                }
                require(false,"Missing pointer target");
            };
            pointer(Breakdown,false);pointer(ResetHeight,true);key(VK_OEM_4);
            draw();g.present();
            require(m.layout==3&&g.dial.target==109&&g.dial.body==95,"Pointer and height wheel");
            pointer(ShapeRange,true);
            require(g.dial.body==100,"Body wheel");
            SetWindowPos(win,nullptr,0,0,1040,652,SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER);
            draw();g.present();
            GetClientRect(win,&rect);
            require(g.w==rect.right&&g.h==rect.bottom,"Resize display");
            DestroyWindow(win);
            return 0;
        }
        m.audio.load();
        if(!m.audio.open()){m.audio.quiet=true;say(L"未发现音频输出，静音预览");}
        draw();
        ShowWindow(win,SW_SHOWNORMAL);UpdateWindow(win);sound();
        MSG msg{};
        while(1){
            while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
                if(msg.message==WM_QUIT)return int(msg.wParam);
                TranslateMessage(&msg);DispatchMessageW(&msg);
            }
            if(IsIconic(win)){WaitMessage();tick=Clock::now();continue;}
            auto now=Clock::now();double dt=chrono::duration<double>(now-tick).count();tick=now;
            advance(dt);draw();lab.gpu->present();
            if(!m.running)MsgWaitForMultipleObjects(0,nullptr,FALSE,40,QS_ALLINPUT);
        }
    }
};
