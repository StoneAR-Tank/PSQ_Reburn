void plate(GPU& g,const Mixer& m){
        if(!m.layout)return;
        t=g.overlay.Get();factory=g.text.Get();
        scale=float(g.w)/1536.f;
        w=float(g.w)/scale;h=float(g.h)/scale;
        t->BeginDraw();t->SetTransform(D2D1::Matrix3x2F::Scale(scale,scale));
        brush.Reset();hr(t->CreateSolidColorBrush(paper,&brush));
        gradient(0,109,.76f);gradient(h,h-102,.91f);
        const int count=m.panes();
        const float span=w/count;
        for(int j=0;j<count;j++){
            const auto d=g.dial.pane(m.layout,j);
            const bool jump=d.step;
            auto ink=jump?ash:rose;
            auto p=d.at(g.clock,jump);
            float x=j*span;
            if(j)line(x,17,x,h-18,opacity(gold,.33f),.84f);
            auto name=m.layout==3?Mixer::splitNames[j]:count==3?Mixer::views[j+1]:jump?L"瞬切示意":L"自然渐变";
            if(m.proof()&&m.layout!=6){
                bool active=count==1||j==1;
                float a=x+38.f,b=x+span-38.f;
                wstring title=active?L"连续渐变":j==0?(d.yarin7?L"Yarin 7":L"Yarin 8"):L"BONOBODY";
                wostringstream pct;pct<<fixed<<setprecision(1)<<100*p.shape<<L"%";
                dot(a+2,40,3.65f,active?rose:ash);
                write(title,a+18,40,238,24.f,paper,1);
                write(active?pct.str():j==0?L"起始身形":L"目标身形",b-126,40,126,active?22.f:16.f,active?rose:ash,0,2,active?2:0);
                if(active){
                    write(m.cursor<6?L"Yarin   →   BONOBODY":L"BONOBODY   →   Yarin",a,h-57,b-a,16,gold,0,1);
                    float k=mix(a,b,p.shape);
                    line(a,h-30,b,h-30,opacity(paper,.28f),2.f);
                    if(k>a)line(a,h-30,k,h-30,rose,2.4f);
                    dot(k,h-30,3.55f,rose);
                }else if(j==0){
                    write(d.yarin7?L"Yarin7 no v2":L"Yarin 8 no v2 Muscle",a,h-56,b-a,17,gold,0,1);
                    write(L"体重 "+to_wstring(d.weight)+L"%     ·     身高 100%",a,h-29,b-a,14,ash,0,1);
                }else{
                    write(L"BONOBODY SE ver.3",a,h-56,b-a,17,gold,0,1);
                    write(d.trace?L"中栏粉色虚线为 Yarin 原始轮廓":L"同姿势   ·   同身高   ·   同体重",a,h-29,b-a,14,ash,0,1);
                }
                continue;
            }
            float xo=x+35;
            float top=42;
            dot(xo,top,3.45f,ink);
            write(name,xo+17,top,143,23.f,paper,1);
            static const wchar_t* const tags[]={L"01   /   SHAPE",L"02   /   HEIGHT",L"03   /   BOTH"};
            write(m.layout==3?tags[j]:count==3?L"PSQ   /   0.5":jump?L"01   /   STEP":L"02   /   BLEND",x+span-202,top,166,14.3f,ink,0,2,1);
            float width=span-80;
            if(count==2){
                width=span-116;
                float s=x+58;
                float group=width*.5f-17;
                for(int i=0;i<2;i++){
                    float a=s+i*(group+34);
                    float f=i?(g.dial.target==100?1.f:(p.height-1.f)*100/(g.dial.target-100)):p.shape;
                    wostringstream value;
                    value<<fixed<<setprecision(1)<<(i?p.height:p.shape)*100<<L"%";
                    write(i?L"身高比例":L"身形进度",a,h-55,154,16,paper,0);
                    write(value.str(),a+group-96,h-55,96,19,ink,0,2,2);
                    line(a,h-32,a+group,h-32,opacity(paper,.21f),2.1f);
                    const float k=a+group*sat(f);
                    if(k>a)line(a,h-32,k,h-32,ink,2.6f);
                    dot(k,h-32,3.8f,ink);
                }
            }else{
                wostringstream value;
                value<<L"身形  "<<int(roundf(p.shape*100))<<L"%    /    身高  "<<fixed<<setprecision(1)<<p.height*100<<L"%";
                write(value.str(),x+17,h-35,span-34,17,gold,0,1);
            }
        }
        t->SetTransform(D2D1::Matrix3x2F::Identity());
        hr(t->EndDraw(),"Movie titles");brush.Reset();
    }
