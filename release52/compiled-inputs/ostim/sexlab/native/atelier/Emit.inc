art52::Coronation52 crown;
    bool cast(AV* root,float t,unsigned mask,const rc::Director& d,const rc::Targets& poses,
              rc::Frame& nodes,unsigned& drawn){
        if(!armed||!root||t<0||unusable&(1ull<<Budget::cloth))return false;
        if(auto* cam=RE::PlayerCamera::GetSingleton();cam&&cam->cameraRoot){
            auto eye=root->world.Invert()*cam->cameraRoot->world.translate;
            crown.camera.face({eye.x,eye.y,eye.z-space.floor-78*space.fit});
        }
        art52::Coronation52::Cues c{};
        c.reverse=d.reverse;c.t=t;c.low=gentle;
        c.height=d.wave.level(t,d.reverse);
        c.aim=mask&~d.expired;
        c.receipt=d.lit|d.spell|d.mounted;
        for(unsigned k=0;k<6;++k){
            c.hit[k]=d.has(k)||(d.guided&rc::nth(k))?(std::max)(d.contact[k],rc::strike[k]):rc::strike[k];
            c.shatter[k]=d.shatter[k];
            for(int j=0;j<2;++j){
                auto p=poses[k][j];c.ends[k][j]={p.x,p.y,p.z};
            }
        }
        crown.run(c,space,scratch);
        bool success=true;
        for(unsigned j=0;j<2;++j){
            auto& s=j?crown.motes:crown.seal;
            int i=Budget::cloth+j;
            if(s.indices.empty())pages[i].hide();
            else if(write(i,s,nullptr,gentle?1.28f:2.05f)){++fx;}
            else{pages[i].hide();if(!j)success=false;}
        }
        if(!success)return false;
        drawn|=crown.drawn;
        // Keep a separate floor etching throughout the descent, as in the
        // approved treatment. The six old moving layers never double it.
        for(unsigned i=0;i<6;++i)nodes[i]={};
        float a=d.reverse?art52::window(0,.42f,1.97f,2.50f,t):art52::window(-.22f,1.2f,5.76f,6.20f,t);
        a*=gentle?.32f:.60f;
        nodes[0].place({0,0,.49f},1.10f,a,-.23f*t);
        nodes[1].place({0,0,.77f},1.09f,.66f*a,.43f*t);
        if(!d.reverse){
            for(unsigned i=19;i<103;++i){
                const unsigned k=(i-19)/14,which=(i-19)%7;
                if(which>=3&&t>rc::score52::strip.end)nodes[i]={};
                if(which<3&&t>=rc::strike[k]-.22f&&t<rc::strike[k]+.20f)nodes[i]={};
            }
        }
        return true;
    }
