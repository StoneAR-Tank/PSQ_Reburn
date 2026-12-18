struct Menu final : RE::IMenu {
    using Clock=std::chrono::steady_clock;
    std::shared_ptr<Snapshot> data;
    panel46::State state;
    bool shown{},closing{};int transform=0;
    Settings settings;std::vector<int> controls;
    Clock::time_point started{},lastHover{};
    int animationFrame=-1;
    Clock::time_point tabOpened{};
    bool timingTab{};
    Menu() {
        depthPriority=8;inputContext=Context::kMenuMode;
        menuFlags.set(Flag::kPausesGame,Flag::kUsesCursor,Flag::kUsesMenuContext,Flag::kModal,Flag::kDisablePauseMenu,Flag::kUpdateUsesCursor);
        {std::scoped_lock guard(mutex);data=current;}
        if(auto* m=RE::BSScaleformManager::GetSingleton())m->LoadMovie(this,uiMovie,menuName,RE::GFxMovieView::ScaleModeType::kExactFit,1.f);
    }
    ~Menu() override {
        settings.leave();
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
    int purchaseChoice=0;
    void Paint() {
        auto paintStarted=Clock::now();
        auto ops=transform?std::vector<panel46::Op>{{"header",0,0,1280,86,-1,"魅魔面板",""}}:panel46::layout(data->report,state);
        if(!transform && state.page==panel46::Page::home){
            std::scoped_lock lock(mutex);
            if(!data->purchaseMessage.empty())ops.push_back({"small",554,620,324,29,-1,data->purchaseMessage,""});
        }
        if(transform){
            settings.paint(ops);settings.dirty=false;
            ops.push_back({"option",1084,20,144,43,92,"关闭","×"});
        }
        constexpr std::array tabs{"成长概览","变身设置","吸取设置","眷属信息","其他设置"};
        constexpr std::array ids{90,91,93,94,95};
        for(int n=0;n<int(tabs.size());++n)ops.push_back({"tab",309+n*152,21,145,43,ids[n],tabs[n],n==transform?"active":""});
        if(purchaseChoice)panel46::purchaseDialog(ops,data->report,purchaseChoice);
        controls.clear();
        for(const auto& o:ops)if(o.id>=0&&(!purchaseChoice||o.id==73||o.id==74)&&(o.kind=="upgradeIcon"||o.kind=="tab"||o.kind=="option"||o.kind=="range"||o.kind=="button"))controls.push_back(o.id);
        int& focus=transform?settings.focus:state.focus;
        if(std::find(controls.begin(),controls.end(),focus)==controls.end())focus=controls.front();
        RE::GViewport viewport;
        uiMovie->GetViewport(&viewport);
        Value args[4];args[3]=Value(viewport.width>0 && viewport.height>0 ?
            static_cast<double>(viewport.width)/viewport.height : 1280.0/720.0);
        uiMovie->CreateArray(&args[0]);args[1]=Value(focus);args[2]=Value(transform?4:int(state.page));
        for(const auto& o:ops){
            for(const Value& v:{Value(o.kind.c_str()),Value(o.x),Value(o.y),Value(o.w),Value(o.h),Value(o.id),Value(o.a.c_str()),Value(o.b.c_str())})args[0].PushBack(v);
        }
        shown=uiMovie->Invoke("_root.present",nullptr,args,4);
        if(!shown){closing=true;Close();SKSE::log::error("PSQ panel renderer missing");return;}
        if(timingTab && transform && !settings.pending){
            auto now=Clock::now();
            SKSE::log::info("[PSQ-PERF] panel51 tab={} result={} rows={} clickToPaintMs={:.1f} paintMs={:.1f}",
                transform,settings.lastDrawFailed?"error":"ready",settings.rows.size(),
                std::chrono::duration<double,std::milli>(now-tabOpened).count(),
                std::chrono::duration<double,std::milli>(now-paintStarted).count());
            timingTab=false;
        }
        animationFrame=-1;
    }
    void Focus() {
        Value idx(transform?settings.focus:state.focus);uiMovie->Invoke("_root.setFocus",nullptr,&idx,1);
    }
    void Animate() {
        if(transform||state.page!=panel46::Page::home)return;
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
        auto page=state.page;auto group=state.group;auto sheet=state.sheet;
        int wasTransform=transform;int previousChoice=purchaseChoice;
        int focus=transform?settings.focus:state.focus;
        if(transform)settings.poll();
        if(transform&&settings.closeAfterWrite&&!settings.writing){closing=true;Close();return;}
        int click=Mouse("_root.clicked"),hover=Mouse("_root.hovered");
        auto known=[&](int id){return std::find(controls.begin(),controls.end(),id)!=controls.end();};
        auto pointer=[&](int id){(transform?settings.focus:state.focus)=id;};
        if(known(hover)&&hover!=focus){pointer(hover);if(click<0)Sound(panel46::Sound::focus);}
        auto activate=[&](int id,bool mouse){
            if(!known(id))return;
            if(purchaseChoice){
                if(id!=73 && id!=74)return;
                const int choice=purchaseChoice;
                purchaseChoice=0;state.focus=panel46::offers[choice-1].button;
                if(id==73)StartPurchase59(data,choice);
                Sound(id==73?panel46::Sound::accept:panel46::Sound::back);return;
            }
            if(id==90||id==91||id==93||id==94||id==95){
                int next=id==90?0:id==91?1:id==93?2:id==94?3:4;
                if(next==transform&&(!next&&state.page==panel46::Page::home))return;
                if(next&&next==transform)return;
                if(transform && settings.pending && !transform47::IsDrawing(settings.pending))return;
                tabOpened=Clock::now();
                timingTab=next!=0;
                if(transform)settings.leave();
                transform=next;
                if(next)settings.enter(next);else{state.page=panel46::Page::home;state.focus=90;started=Clock::now();}
                Sound(panel46::Sound::accept);return;
            }
            if(!transform && state.page==panel46::Page::home && panel46::choiceForButton(id)!=0){
                {std::scoped_lock lock(mutex);if(data->purchase)return;}
                purchaseChoice=panel46::choiceForButton(id);state.focus=74;Sound(panel46::Sound::accept);return;
            }
            if(!transform){Sound(state.choose(id));return;}
            if(id==92){if(settings.writing)settings.closeAfterWrite=true;else state.close=true;Sound(panel46::Sound::back);return;}
            double ratio=-1;
            if(mouse&&id>=40&&id<=48&&(id-40)%3==1){Value v;if(uiMovie->GetVariable(&v,"_root.ratio")&&v.IsNumber())ratio=std::clamp(v.GetNumber(),0.,1.);}
            Sound(settings.choose(id,ratio));
        };
        if(click>=0)activate(click,true);
        std::vector<std::string> input;
        {std::scoped_lock guard(mutex);input.swap(actions);}
        for(auto& key:input){
            if(previousChoice!=purchaseChoice||state.close||wasTransform!=transform||state.page!=page||(transform&&settings.dirty))break;
            int currentFocus=transform?settings.focus:state.focus;
            if(key=="back"){
                if(purchaseChoice){activate(74,false);}
                else if(transform&&settings.writing){settings.closeAfterWrite=true;}
                else if(transform&&settings.screen!=Settings::Screen::rows&&!settings.pending)Sound(settings.choose(29));
                else if(transform){state.close=true;Sound(panel46::Sound::back);}
                else Sound(state.back());
            }else if(key=="help"){if(transform)settings.help(currentFocus);}
            else if(key=="ok")activate(currentFocus,false);
            else if(!transform&&state.page==panel46::Page::traits&&(key=="left"||key=="right"))Sound(state.key(key));
            else if(transform&&!settings.pending&&currentFocus>=40&&currentFocus<=48&&(key=="left"||key=="right")){
                settings.adjust((currentFocus-40)/3,key=="left"?-1:1);Sound(panel46::Sound::focus);
            }else {
                auto it=std::find(controls.begin(),controls.end(),currentFocus);
                int n=int(controls.size()),i=int(it-controls.begin());pointer(controls[(i+n+(key=="up"||key=="left"?-1:1))%n]);Sound(panel46::Sound::focus);
            }
        }
        if(state.close){closing=true;Close();return;}
        bool refresh=previousChoice!=purchaseChoice||wasTransform!=transform||(transform&&settings.dirty)||page!=state.page||group!=state.group||sheet!=state.sheet;
        if(page!=state.page && state.page==panel46::Page::home)started=Clock::now();
        if(!transform&&state.page==panel46::Page::traits){
            bool request=false;
            {std::scoped_lock guard(mutex);
             if(!data->requested){data->requested=true;request=true;}
             if(data->delivered&&!state.ready){state.traits=data->traits;state.failed=data->failed;state.ready=true;refresh=true;}}
            if(request&&!RequestTraits(data->owner,data->ticket))EndCatalog(nullptr,data->ticket,false);
        }
        {std::scoped_lock lock(mutex);if(data->purchaseChanged){data->purchaseChanged=false;refresh=true;}}
        if(refresh)Paint();else if(focus!=(transform?settings.focus:state.focus))Focus();
        if(!closing)Animate();
    }
};
