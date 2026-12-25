float sole54=1.f;
    unsigned submitted54{},fallback54{},sent54{};
    art52::Coronation52 crown;
    bool cast(AV* root,float t,unsigned mask,const rc::Director& d,const rc::Targets& poses,
              rc::Frame& nodes,unsigned& drawn){
        if(!armed||!root||t<0)return false;
        if(unusable&(1ull<<Budget::cloth)){
            ++fallback54;
            if(!(unusable&(1ull<<(Budget::cloth+1))))pages[Budget::cloth+1].hide();
            return false;
        }
        if(auto* cam=RE::PlayerCamera::GetSingleton();cam&&cam->cameraRoot){
            auto eye=root->world.Invert()*cam->cameraRoot->world.translate;
            crown.camera.face({eye.x,eye.y,eye.z-space.floor-78*space.fit});
        }
        art52::Coronation52::Cues c{};
        c.reverse=d.reverse;c.t=t;c.low=gentle;
        c.height=d.wave.level(t,d.reverse);
        c.sole=sole54;
        if(!d.reverse)c.height=art52::mix(c.height,1.f,art52::ease(3.93f,4.2f,t));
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
            if(unusable&(1ull<<i))continue;
            if(s.indices.empty())pages[i].hide();
            else if(write(i,s,nullptr,gentle?1.28f:2.05f)){++fx;}
            else{pages[i].hide();if(!j)success=false;}
        }
        if(!success){++fallback54;return false;}
        ++submitted54;
        sent54|=crown.drawn;
        drawn|=crown.drawn;
        // Replaced only after the live seal upload succeeded. On failure
        // the original stock NIF layers still provide the complete fallback.
        for(unsigned i=0;i<19;++i)nodes[i]={};
        nodes[104]={};
        if(!d.reverse){
            for(unsigned i=19;i<103;++i){
                const unsigned k=(i-19)/14,which=(i-19)%7;
                if(which>=3&&t>rc::score52::strip.end)nodes[i]={};
                if(which<3&&t>=rc::strike[k]-.22f&&t<rc::strike[k]+.20f)nodes[i]={};
            }
        }
        return true;
    }
