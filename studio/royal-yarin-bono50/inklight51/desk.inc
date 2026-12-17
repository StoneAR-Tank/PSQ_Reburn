    // Uses the same DWrite cache and primitives as Courtyard. Rects are stored in logical pixels.
    int hit(float x,float y)const{
        for(auto it=keys.rbegin();it!=keys.rend();it++)if(inside(it->r,x/scale,y/scale))return it->key;
        return 0;
    }
    void seal(float x,float y){
        for(int i=0;i<8;i++){
            auto p=[&](float a,float r){return V{x+r*cosf(a+pi*i/4),y+r*sinf(a+pi*i/4),0};};
            auto a=p(-.33f,7),b=p(0,15),c=p(.33f,7),d=p(0,4);
            line(a.x,a.y,b.x,b.y,rose,1.16f);line(c.x,c.y,b.x,b.y,gold,1.16f);
            line(d.x,d.y,b.x,b.y,opacity(rose,.59f));
        }
        dot(x,y,2.68f,paper);
    }
    void cell(float x,float y,float dx,int code,const wstring& value,bool active=false,float dy=29.f){
        Rect rect=D2D1::RectF(x,y,x+dx,y+dy);keys.push_back({rect,code});
        const bool hover=inside(rect,mx/scale,my/scale);
        box(x,y,dx,dy,active?Ink(0x912e54u,.93f):hover?Ink(0x553449u,.97f):Ink(0x160f21u,.75f),5);
        box(x,y,dx,dy,active?Ink(0xffafc9u,.86f):hover?Ink(0xe9b7b3u,.79f):Ink(0xc9b8d6u,.28f),5,true);
        write(value,x,y+dy*.48f,dx,13.2f,active?paper:Ink(0xffebefu),active?1:0,1);
    }
    void guide(Mixer& m){
        float dx=510,dy=438,x=(w-dx)/2,y=(h-dy)/2;
        box(x,y,dx,dy,Ink(0x140f20u,.985f),10);box(x,y,dx,dy,opacity(gold,.42f),10,true);
        seal(x+31,y+32);write(L"预演操作",x+55,y+32,246,19,paper,1);
        cell(x+dx-74,y+18,57,Info,L"关闭");
        const wstring lines[][2]={
            {L"空格   /   R   /   S",L"暂停   /   重头播放   /   切换速度"},
            {L"←   →     Shift + ←   →",L"逐帧   /   跳到上一个或下一个动作"},
            {L"1   2   3   4   5   6",L"运镜、正侧面、后视、俯视、斜侧"},
            {L"鼠标左拖   /   右拖",L"环绕   /   调整画面高度"},
            {L"Tab    /    E    /    Q",L"定姿与变身切换、切换 Yarin、单幅对照"},
            {L"定姿   ↑ ↓   /   [  ]   /   Z",L"共用体重、渐变比例、切换姿势"},
            {L"变身   ↑ ↓   /   [  ]   /   D",L"目标身高、身形幅度、等高演示"},
            {L"I   /   O   /   P",L"设起点   /   设终点循环   /   清除"},
            {L"V   /   B   /   C   /   X",L"三视角、瞬切、对照、分项"},
            {L"F   /   J   /   T",L"定姿中点或形变循环、复原、切换节奏"},
            {L"滚轮   /   0   /   M",L"缩放或调参数、重置当前模式、静音"},
            {L"G   /   W   /   L",L"定姿轮廓线或法阵、翅膀开关、低闪光"},
            {L"H   /   F11   /   F12",L"隐藏工具   /   全屏   /   保存当前帧"}};
        int i=0;
        for(auto& s:lines){float cy=y+77+26.f*i++;write(s[0],x+22,cy,173,13.1f,gold);write(s[1],x+202,cy,296,13.2f,paper);}
    }
    void draw(GPU& g,Mixer& m){
        t=g.overlay.Get();factory=g.text.Get();keys.clear();if(!m.tools)return;
        scale=min(float(g.w)/1140.f,float(g.h)/637.f);scale=min(scale,2.9f);
        w=float(g.w)/scale;h=float(g.h)/scale;
        t->BeginDraw();t->SetTransform(D2D1::Matrix3x2F::Scale(scale,scale));
        brush.Reset();hr(t->CreateSolidColorBrush(paper,&brush));
        gradient(0,110,.78f);gradient(h,h-139,.95f);
        const bool proof=m.proof();
        seal(35,33);write(proof?L"身形对照":L"绯夜加冕",63,26,115,20,paper,1);
        write(L"P S Q    /    B O N O B O D Y",64,46,165,9.0f,gold,0,0,1);
        float cx=w-22-8*68;
        float x0=cx-352;
        auto& dial=g.dial;
        if(proof){
            cell(x0,18,26,WeightDown,L"−");
            cell(x0+30,18,94,WeightSet,L"体重 "+to_wstring(dial.weight)+L"%",dial.weight!=100);
            cell(x0+128,18,26,WeightUp,L"+");
            cell(x0+161,18,91,Trace,m.layout!=4?L"轮廓对照":L"初始轮廓",dial.trace&&m.layout==4);
        }else{
        cell(x0,18,26,Lower,L"−");
        cell(x0+30,18,94,ResetHeight,L"身高 "+to_wstring(dial.target)+L"%",dial.target!=100);
        cell(x0+128,18,26,Taller,L"+");
        cell(x0+161,18,91,ShapeRange,L"幅度 "+to_wstring(dial.body)+L"%",dial.body!=100);
        }
        cell(x0+259,18,74,Timing,dial.profile==1?L"自然":dial.profile==2?L"舒缓":L"轻快",dial.profile!=1);
        for(int j=0;j<5;j++)cell(cx+60*j,18,54,Director+j,Mixer::views[j],m.view==j&&m.layout!=1&&m.layout!=6);
        cell(cx+300,18,54,Angle,L"斜侧",m.view==6&&m.layout!=1);
        cell(cx+360,18,58,Three,L"三视角",m.layout==1||m.layout==6);
        cell(cx+424,18,54,Compare,L"对照",m.layout==2);
        cell(cx+484,18,54,Breakdown,L"分项",m.layout==3);
        int n=m.panes();
        for(int j=0;j<n;j++){
            const auto d=dial.pane(m.layout,j);
            auto p=d.at(g.clock,d.step);
            float x=(j+.5f)*w/n;
            wstring label=m.layout==3?Mixer::splitNames[j]:n==3?Mixer::views[j+1]:d.step?L"瞬切示意":L"自然渐变";
            wostringstream record;
            if(proof){
                if(m.layout==6)record<<Mixer::views[j+1]<<L"    /    渐变  "<<fixed<<setprecision(1)<<p.shape*100<<L"%";
                else if(n==3&&j==0)record<<(dial.yarin7?L"Yarin7 no v2":L"Yarin 8 no v2 Muscle");
                else if(n==3&&j==2)record<<L"BONOBODY SE ver.3";
                else record<<L"实时渐变  "<<fixed<<setprecision(1)<<p.shape*100<<L"%    ·    身高一致";
            }else record<<label<<L"    /    身形 "<<int(roundf(100*p.shape))<<L"%    ·    身高 "<<fixed<<setprecision(1)<<p.height*100<<L"%";
            box(x-125,58,250,23,opacity(dusk,.77f),7);
            write(record.str(),x-124,69,248,12.35f,paper,0,1);
            if(j)line(j*w/n,64,j*w/n,h-106,opacity(gold,.25f));
        }
        float y=h-49;
        cell(19,y,78,Toggle,m.running?L"暂停":L"播放",true);
        cell(103,y,50,Restart,L"重播");cell(159,y,40,Prev,L"‹");cell(205,y,40,Next,L"›");
        cell(251,y,61,Slow,m.speed==1.f?L"1.0 ×":m.speed==.5f?L"0.5 ×":L"0.25 ×",m.speed!=1);
        cell(318,y,56,Loop,L"循环",m.repeat);
        cell(380,y,62,Expansion,g.dial.yarin7?L"Yarin 7":L"Yarin 8",g.dial.yarin7);
        cell(448,y,63,Focus,proof?L"50%":L"形变段",m.marked==2&&m.lo==1.20&&m.hi==4.73);
        cell(517,y,67,Reference,proof?L"完整变身":L"定姿对照",true);
        if(proof){
            cell(590,y,59,Single,m.layout==4?L"单幅":L"三栏",n==1);
            cell(w-484,y,63,SwapPose,dial.pose>5.8f?L"垂臂":L"展臂",dial.pose>5.8f);
        }else{
        cell(590,y,59,ReturnNow,L"解除");
        cell(w-484,y,63,Mute,m.audio.quiet?L"已静音":L"声音",!m.audio.quiet);
        }
        cell(w-415,y,70,SetRange,!m.marked?L"设起点":m.marked==1?L"设终点":L"清除段",m.marked!=0);
        cell(w-339,y,67,Normal,L"重置");
        if(proof){
            cell(w-266,y,57,ToLeft,L"0%");cell(w-203,y,57,ToRight,L"100%");
        }else{cell(w-266,y,57,Less,L"音量 −");cell(w-203,y,57,More,L"音量 +");}
        cell(w-140,y,52,Hide,L"隐藏");cell(w-82,y,61,Info,L"操作");
        tx0=20;tx1=w-21;float ty=h-69;
        auto xat=[&](float ti){return mix(tx0,tx1,(ti+.6f)/12.f);};
        float x=mix(tx0,tx1,float(m.cursor)/12);
        line(tx0,ty,tx1,ty,opacity(paper,.32f),2.6f);
        line(tx0,ty,x,ty,rose,2.8f);
        auto cue=[&](float beat){float b=xat(beat);line(b,ty-3.7f,b,ty+3.7f,gold,1.15f);};
        if(proof){for(float beat:Mixer::refStops)cue(beat);}
        else for(float beat:Mixer::beats)cue(beat);
        if(m.marked){
            float l=xat(float(m.lo-.6)),r=xat(float(m.hi-.6));
            if(m.marked==2){line(l,ty,r,ty,gold,2.8f);line(r,ty-8,r,ty+8,paper,2.f);}
            line(l,ty-8,l,ty+8,paper,2.f);
            wostringstream mark;mark<<fixed<<setprecision(3)<<m.lo;
            if(m.marked==2)mark<<L"  –  "<<m.hi;else mark<<L"  …";
            write(mark.str(),proof?227.f:345.f,ty-23,proof?149.f:213.f,13.5f,gold,0,0,2);
        }
        dot(x,ty,5,rose);dot(x,ty,2.65f,paper);
        keys.push_back({D2D1::RectF(tx0-7,ty-11,tx1+7,ty+11),Scrub});
        wostringstream stamp;stamp<<fixed<<setprecision(3)<<m.cursor<<L" s    /    "<<setfill(L'0')<<setw(3)<<max(0,min(719,int(round(m.cursor*60))))<<L" f";
        write(m.section(),20,ty-24,88,16.5f,paper,1);
        if(proof){
            wostringstream tm;tm<<fixed<<setprecision(2)<<m.cursor<<L" s";
            write(tm.str(),105,ty-23,115,14,rose,0,0,2);
            mix0=w*.364f;mix1=w*.636f;
            const float yy=ty-24;
            float a=dial.pane(5,0).at(g.clock,false).shape;
            float k=mix(mix0,mix1,a);
            line(mix0,yy,mix1,yy,opacity(paper,.39f),2.5f);
            if(a>0.f)line(mix0,yy,k,yy,rose,3.f);
            for(int j=0;j<5;j++){float b=mix(mix0,mix1,.25f*j);line(b,yy-4,b,yy+4,gold,1);}
            dot(k,yy,6.f,rose);dot(k,yy,2.9f,paper);
            keys.push_back({D2D1::RectF(mix0-11,yy-10,mix1+11,yy+10),MixTrack});
            write(m.fade>0?m.notice:L"拖动粉色滑条调整身形   ·   Tab 切换变身",mix1+21,ty-23,w-mix1-42,12.6f,paper,0,2);
        }else{
        write(stamp.str(),103,ty-23,246,14,rose,0,0,2);
        write(m.fade>0?m.notice:L"滚轮调身高或幅度     ← → 逐帧     H 隐藏工具",w-560,ty-23,536,13.4f,paper,0,2);
        }
        if(m.stems){
            float px=w-414,py=y-295;
            box(px-7,py-7,160,297,Ink(0x160f20u,.96f),7);
            for(int j=0;j<9;j++)cell(px,py+j*32.f,146,100+j,j?Mixer::names[j]:L"全部声部",m.audio.bus==j,27);
        }
        if(m.help)guide(m);
        t->SetTransform(D2D1::Matrix3x2F::Identity());
        hr(t->EndDraw(),"Studio overlay");brush.Reset();
    }
