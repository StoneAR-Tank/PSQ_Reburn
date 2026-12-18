struct Menu final : RE::IMenu {
    using Clock=std::chrono::steady_clock;
    std::shared_ptr<Snapshot> data;
    panel46::State state;
    bool shown{},closing{};
    Clock::time_point started{},lastHover{};
    int animationFrame=-1;
    Menu() {
        depthPriority=8;inputContext=Context::kMenuMode;
        menuFlags.set(Flag::kPausesGame,Flag::kUsesCursor,Flag::kUsesMenuContext,Flag::kModal,Flag::kDisablePauseMenu,Flag::kUpdateUsesCursor);
        {std::scoped_lock guard(mutex);data=current;}
        if(auto* m=RE::BSScaleformManager::GetSingleton())m->LoadMovie(this,uiMovie,menuName,RE::GFxMovieView::ScaleModeType::kShowAll,1.f);
    }
    ~Menu() override {
        std::scoped_lock guard(mutex);if(current==data){current.reset();actions.clear();}
    }
    void Sound(panel46::Sound event) {
        using S=panel46::Sound;
        if(event==S::silent)return;
        if(event==S::focus){auto now=Clock::now();if(now-lastHover<std::chrono::milliseconds(75))return;lastHover=now;}
        // Sound descriptor FormIDs in Skyrim.esm, including its menu-volume category.
        RE::FormID id=event==S::focus?0x3C759:event==S::back?0x3C752:event==S::flip?0x3C753:0x3C751;
        SKSE::GetTaskInterface()->AddTask([id]{if(auto* audio=RE::BSAudioManager::GetSingleton())audio->Play(id);});
    }
    void Paint() {
        auto ops=panel46::layout(data->report,state);
        Value args[3];uiMovie->CreateArray(&args[0]);args[1]=Value(state.focus);args[2]=Value(int(state.page));
        for(const auto& o:ops){
            for(const Value& v:{Value(o.kind.c_str()),Value(o.x),Value(o.y),Value(o.w),Value(o.h),Value(o.id),Value(o.a.c_str()),Value(o.b.c_str())})args[0].PushBack(v);
        }
        shown=uiMovie->Invoke("_root.present",nullptr,args,3);
        if(!shown){closing=true;Close();SKSE::log::error("PSQ panel renderer missing");return;}
        animationFrame=-1;
    }
    void Focus() {
        Value idx(state.focus);uiMovie->Invoke("_root.setFocus",nullptr,&idx,1);
    }
    void Animate() {
        if(state.page!=panel46::Page::home)return;
        float elapsed=std::chrono::duration<float>(Clock::now()-started).count();
        int frame=int(elapsed*30.f);
        if(frame==animationFrame)return;
        animationFrame=frame;
        float t=panel46::ease(elapsed/.65f);
        const auto& r=data->report;
        Value values[4]{t*(r.rank==10?1.f:r.rank?panel46::fraction(r.xp,r.threshold):0.f),t*panel46::fraction(r.energy,r.capacity),
            std::fmod(elapsed/3.6f,1.f),std::fmod(elapsed/4.4f+.35f,1.f)};
        uiMovie->Invoke("_root.setMeters",nullptr,values,4);
    }
    int Mouse(const char* path) {
        Value v;
        if(!uiMovie->GetVariable(&v,path)||!v.IsNumber()||v.GetNumber()<0)return -1;
        uiMovie->SetVariable(path,Value(-1));return int(v.GetNumber());
    }
    void AdvanceMovie(float delta,std::uint32_t time) override {
        if(closing)return;
        {std::scoped_lock guard(mutex);if(!data||data!=current||!uiMovie)closing=true;}
        if(closing){Close();return;}
        RE::IMenu::AdvanceMovie(delta,time);
        if(!shown){started=Clock::now();Paint();if(!shown)return;Sound(panel46::Sound::accept);}
        auto page=state.page;auto group=state.group;auto sheet=state.sheet;auto focus=state.focus;
        int click=Mouse("_root.clicked"),hover=Mouse("_root.hovered");
        if(hover>=0&&hover<state.buttons()&&hover!=state.focus){state.focus=hover;if(click<0)Sound(panel46::Sound::focus);}
        if(click>=0)Sound(state.choose(click));
        std::vector<std::string> input;
        {std::scoped_lock guard(mutex);input.swap(actions);}
        for(auto& key:input)if(!state.close)Sound(state.key(key));
        if(state.close){closing=true;Close();return;}
        bool refresh=page!=state.page||group!=state.group||sheet!=state.sheet;
        if(page!=state.page && state.page==panel46::Page::home)started=Clock::now();
        if(state.page==panel46::Page::traits){
            bool request=false;
            {std::scoped_lock guard(mutex);
             if(!data->requested){data->requested=true;request=true;}
             if(data->delivered&&!state.ready){state.traits=data->traits;state.failed=data->failed;state.ready=true;refresh=true;}}
            if(request&&!RequestTraits(data->owner,data->ticket))EndCatalog(nullptr,data->ticket,false);
        }
        if(refresh)Paint();else if(focus!=state.focus)Focus();
        if(!closing)Animate();
    }
};
