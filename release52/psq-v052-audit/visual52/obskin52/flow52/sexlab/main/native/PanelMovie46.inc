#include "PanelSouls37.inc"
struct Menu final : RE::IMenu {
    bool logPerf18(){
        auto* quest=data?RE::TESForm::LookupByID<RE::TESQuest>(data->owner):nullptr;
        if(auto q=quest?GameplayQuest(quest):nullptr){
            auto* flag=AutoField(q,"EnableEquipmentDiagnostics");
            return flag&&flag->IsBool()&&flag->GetBool();
        }
        return false;
    }
    using Clock=std::chrono::steady_clock;
    std::shared_ptr<Snapshot> data;
    panel46::State state;
    bool shown{},closing{},clickQueue{};int transform=0,queuedTab=-1;
    Settings settings;std::vector<int> controls;
    Value movieRows,movieRoles;
    int paintedPage=-1;
    double paintedAspect=0;
    std::vector<std::string> previousRoles;
    std::vector<panel46::Op> previousRows;
    struct Target { int id; double x,y; std::string key; };
    std::vector<Target> targets;
    int nearest(int id,int dx,int dy) const {
        auto from=std::find_if(targets.begin(),targets.end(),[&](auto t){return t.id==id;});
        if(from==targets.end())return targets.empty()?-1:targets.front().id;
        double best=1e20; int next=id;
        for(auto t:targets){
            const double x=t.x-from->x, y=t.y-from->y;
            const double forward=x*dx+y*dy, across=std::abs(x*dy-y*dx);
            if(forward<=1)continue;
            const double score=forward+across*3+across*across/forward;
            if(score<best){best=score;next=t.id;}
        }
        return next;
    }
    Clock::time_point started{},lastHover{};
    int animationFrame=-1;
    Clock::time_point tabOpened{};
    bool timingTab{};long long firstPaint{};
    long long movieStarted{}, movieLoaded{};
    const char* movieSource = "cold";
    Clock::time_point clickStarted{};
    std::string measuredKey;int measuredButton=-1;
    bool measuredPurchase=false;
    Menu() {
        depthPriority=8;inputContext=Context::kMenuMode;
        menuFlags.set(Flag::kPausesGame,Flag::kUsesCursor,Flag::kUsesMenuContext,Flag::kModal,Flag::kDisablePauseMenu,Flag::kUpdateUsesCursor);
        RE::GPtr<RE::GFxMovieDef> previous;
        {
            std::scoped_lock guard(mutex);
            data = current;
            previous = panelMovieDefinition;
        }
        movieStarted = ticks();
        if (auto* manager = RE::BSScaleformManager::GetSingleton())
            manager->LoadMovie(this,uiMovie,menuName,RE::GFxMovieView::ScaleModeType::kExactFit,1.f);
        movieLoaded = ticks();
        if (auto* definition = uiMovie ? uiMovie->GetMovieDef() : nullptr)
            movieSource = previous ? (previous.get() == definition ? "reused" : "reloaded") : "cold";
    }
    ~Menu() override {
        modalInput=false;panelKeys::capture=-1;settings.leave();
        std::scoped_lock guard(mutex);if(current==data){current.reset();actions.clear();}
    }
    Clock::time_point lastFlip{};
    void Sound(panel46::Sound event,bool audition=false) {
        using S=panel46::Sound;
        auto preferences=scarlet::get();
        if(!preferences.audio || !preferences.volume || (!audition && !preferences.hover && event==S::focus))return;
        if(event==S::silent || ((state.close || settings.closeAfterWrite) && event!=S::closePanel))return;
        const auto now=Clock::now();
        if(!audition && event==S::focus){
            if(now-lastHover<std::chrono::milliseconds(95))return;
            lastHover=now;
        }else{
            if(!audition && event==S::flip && now-lastFlip<std::chrono::milliseconds(100))return;
            if(event==S::flip)lastFlip=now;
            lastHover=now;
        }
        // Only PSQ records. Keep the game's menu bus and avoid retaining any UI pointers.
        const RE::FormID cue=event==S::openPanel?0x800:event==S::focus?0x801:
            event==S::accept?0x802:event==S::back?0x803:event==S::flip?0x804:
            event==S::switchTab?0x805:0x806;
        psqAudio::play(cue,preferences.volume*.01f,!audition&&(event==S::focus||event==S::flip||event==S::accept));
    }
    void Accent(RE::FormID cue){psqAudio::accent(cue);}
    int purchaseChoice=0;
    bool soulDialog=false;int soulCount=0,soulLimit=0;
    bool spellPage=false;
    spellpanel::Tree spellTree;
    spellpanel::Nodes spellNodes;
    std::string spellMessage;
    panel46::Report visibleReport;
    void Paint() {
        auto paintStarted=Clock::now();
        std::string message;bool learning=false,recordsReady=true,recordsAvailable=true;
        if(!transform){
            std::scoped_lock guard(mutex);
            visibleReport=data->report;
            message=data->purchaseMessage;
            learning=data->learning;recordsReady=data->recordsReady;recordsAvailable=data->recordsAvailable;
        }
        auto ops=transform?std::vector<panel46::Op>{{"header",0,0,1280,86,-1,"$PSQPanel_Title",""}}:
            spellPage?spellpanel::layout(spellTree,spellNodes,learning,spellMessage):panel46::layout(visibleReport,state);
        if(!transform && !spellPage && state.page==panel46::Page::home){
            spellpanel::entry(ops);
            constexpr int center=panel46::growthCardCenter+panel46::growthIconSpacing;
            ops.push_back({"upgradeIcon",center-30,164,60,60,souls37::open,"3",""});
            ops.push_back({"centerSmall",center-55,228,110,26,-1,souls37::title(),""});
            if(!message.empty())ops.push_back({"small",554,620,324,29,-1,message,""});
        }
        if(!transform && !spellPage && state.page==panel46::Page::home && !recordsReady){
            if(!recordsAvailable){
                std::erase_if(ops,[](const auto& op){
                    return op.x>=470 && op.y>=100 && op.kind!="head";
                });
            }
            ops.push_back({"small",recordsAvailable?866:474,recordsAvailable?638:169,348,20,-1,"$PSQPanel_GrowthReading",""});
        }
        if(transform){
            settings.paint(ops,&visibleReport);settings.dirty=false;
            ops.push_back({"option",1084,20,144,43,92,"$PSQPanel_Close","×","close"});
        }
        constexpr std::array tabs{"$PSQPanel_Overview","$PSQPanel_Transform","$PSQPanel_Drain","$PSQPanel_Thralls","$PSQPanel_Other"};
        constexpr std::array ids{90,91,93,94,95};
        const auto prefs=scarlet::get();
        constexpr panel46::Grid nav{282,818,8,5};
        if(!purchaseChoice && !soulDialog){
            ops.push_back({"option",1120,20,39,40,Settings::menuMute,"","","audio"+std::to_string(prefs.audio && prefs.volume>0)});
            ops.push_back({"option",1160,20,39,40,Settings::fitScreen,"","","fit"});
        }
        uiMovie->SetVariable("_root.sgMotion",Value(prefs.effects));
        uiMovie->SetVariable("_root.sgTips",Value(prefs.tips));
        uiMovie->SetVariable("_root.sgGlint",Value(prefs.glints));
        uiMovie->SetVariable("_root.sgWheelMode",Value(prefs.wheel));
        uiMovie->SetVariable("_root.sgWheelNative",Value(true));
        for(int n=0;n<int(tabs.size());++n)ops.push_back({"tab",nav.x(n),20,nav.width(n),43,ids[n],tabs[n],n==transform?"active":""});
        if(purchaseChoice)panel46::purchaseDialog(ops,visibleReport,purchaseChoice);
        if(soulDialog)souls37::dialog(ops,soulCount,soulLimit,visibleReport);
        std::vector<std::string> roles;
        roles.reserve(ops.size()+2);
        const bool pendingPurchase = [&]{
            std::scoped_lock guard(mutex);
            return data->purchase!=0;
        }();
        for(auto& op:ops){
            if(transform && settings.typing() && op.id>=0 && op.id<Settings::cancelEntry && op.id!=92)op.id=-1;
            if(op.role=="close"){op.x=1203;op.y=20;op.w=43;op.h=40;op.a.clear();op.b.clear();}
            const bool settingsAction=transform && op.kind!="tab" && op.id!=92 && op.id!=209 && op.id!=Settings::menuMute && op.id!=Settings::fitScreen &&
                !(transform==4 && (settings.category==3 || settings.category==1) && op.id>=130 && op.id<130+panelKeys::count);
            if(panel46::controlKind(op.kind) && op.id>=0 &&
               ((settingsAction && !settings.accepts(op.id)) || (purchaseChoice && op.id!=73 && op.id!=74) ||
                ((pendingPurchase || !recordsReady) && op.kind=="upgradeIcon"))){
                if(op.kind=="upgradeIcon" && op.id==souls37::open)op.a="6";
                op.id=-1;
            }
            if(op.kind=="tab" && op.b=="active"){op.role=op.role.empty()?"selectedTab":op.role+"On";op.b.clear();}
            if(op.kind=="toggleOn" || op.kind=="toggleOff"){
                if(op.role.empty())op.role=op.kind;else op.role+=op.kind=="toggleOn"?"On":"Off";
                op.b=op.kind=="toggleOn"?"$PSQPanel_On":"$PSQPanel_Off";
                op.kind="option";
            }
            op.a=psq::paneltext::Resolve(op.a);
            op.b=psq::paneltext::Resolve(op.b);
            roles.push_back(op.role+"|"+op.key);
        }
        roles.push_back(psq::paneltext::Resolve("$PSQPanel_KeyHint"));
        roles.push_back(psq::paneltext::Resolve("$PSQPanel_PadHint"));
        const bool rolesChanged=roles!=previousRoles;
        if(!movieRoles.IsArray())uiMovie->CreateArray(&movieRoles);
        if(roles.size()!=previousRoles.size())movieRoles.SetArraySize(roles.size());
        for(size_t i=0;i<roles.size();++i)
            if(i>=previousRoles.size() || previousRoles[i]!=roles[i])
                movieRoles.SetElement(i,Value(roles[i].c_str()));
        previousRoles=std::move(roles);
        modalInput=transform && settings.typing();
        auto oldTargets=std::move(targets); targets.clear(); controls.clear();
        for(const auto& o:ops){
            if(o.id<0 || !panel46::controlKind(o.kind))continue;
            controls.push_back(o.id);
            targets.push_back({o.id,o.x+o.w*.5,o.y+o.h*.5,o.key});
        }
        int& focus=transform?settings.focus:state.focus;
        auto prior=std::find_if(oldTargets.begin(),oldTargets.end(),[&](const auto& t){return t.id==focus;});
        if(prior!=oldTargets.end() && !prior->key.empty()){
            auto same=std::find_if(targets.begin(),targets.end(),[&](const auto& t){return t.key==prior->key;});
            if(same!=targets.end())focus=same->id;
        }
        if(std::find(controls.begin(),controls.end(),focus)==controls.end()){
            focus=controls.empty()?-1:controls.front();
            if(prior!=oldTargets.end()){
                double best=1e20;
                for(auto t:targets){double d=std::hypot(prior->x-t.x,prior->y-t.y);if(d<best){best=d;focus=t.id;}}
            }
        }
        RE::GViewport viewport;
        uiMovie->GetViewport(&viewport);
        Value args[5];args[3]=Value(viewport.width>0 && viewport.height>0 ?
            static_cast<double>(viewport.width)/viewport.height : 1280.0/720.0);
        if(!movieRows.IsArray())uiMovie->CreateArray(&movieRows);
        unsigned fields=0;size_t changedField=0;
        auto write=[&](size_t index,const auto& field){
            ++fields;changedField=index;
            if constexpr(std::is_same_v<std::decay_t<decltype(field)>,std::string>)
                return movieRows.SetElement(index,Value(field.c_str()));
            else return movieRows.SetElement(index,Value(field));
        };
        if((ops.size()!=previousRows.size() && !movieRows.SetArraySize(ops.size()*8)) ||
           !panel46::WriteRowChanges(previousRows,ops,write)){
            uiMovie->CreateArray(&movieRows);
            for(const auto& o:ops)for(const Value& v:{Value(o.kind.c_str()),Value(o.x),Value(o.y),Value(o.w),Value(o.h),Value(o.id),Value(o.a.c_str()),Value(o.b.c_str())})movieRows.PushBack(v);
            fields=ops.size()*8;
        }
        previousRows=std::move(ops);
        args[0]=movieRows;args[1]=Value(focus);args[2]=Value(transform==1?6:soulDialog||transform?4:spellPage?5:int(state.page));
        auto presentStart=Clock::now();
        args[4]=movieRoles;
        const int page=static_cast<int>(args[2].GetNumber());
        const double aspect=args[3].GetNumber();
        const bool sameView=shown && paintedPage==page && paintedAspect==aspect && !rolesChanged;
        const char* route="present";
        bool patched=false;
        if(sameView && fields==1 && changedField%8==7){
            const auto row=changedField/8;
            Value patch[]{Value(double(row)),Value(previousRows[row].b.c_str())}, result;
            patched=uiMovie->Invoke("_root.uxPatchValue",&result,patch,2) && result.IsBool() && result.GetBool();
        }
        if(sameView && (fields==0 || patched)){
            route=patched?"value":"focus";
            Focus();
        }else{
            shown=uiMovie->Invoke("_root.present",nullptr,args,5);
        }
        paintedPage=page;paintedAspect=aspect;
        const auto presented=Clock::now();
        if(!transform)settings.dirty=false;
        if(!shown){closing=true;Close();SKSE::log::error("PSQ panel renderer missing");return;}
        auto metric=[&](const char* path){
            Value value;
            return uiMovie->GetVariable(&value,path)&&value.IsNumber()?panel46::inputInt(value.GetNumber()):-1;
        };
        const double invokeMs=std::chrono::duration<double,std::milli>(presented-presentStart).count();
        const bool presentedAll=std::string_view(route)=="present";
        const int built=presentedAll?metric("_root.cellsBuilt"):0, reused=presentedAll?metric("_root.cellsKept"):int(previousRows.size());
        if(logPerf18())SKSE::log::info("[PSQ-PERF] panel.render tab={} route={} presentMs={:.2f} built={} reused={} fields={}/{}",
            transform,route,invokeMs,built,reused,fields,previousRows.size()*8);

        const bool tabResult=timingTab && transform && !settings.pending && !settings.deferDraw;
        const int presentMs=presentedAll?metric("_root.presentMs"):0;
        if(tabResult || presentMs>=0){
            const auto now=Clock::now();
            const char* view=transform && settings.screen==Settings::Screen::help ? "help" :
                transform==2 ? "drain" : transform==3 ? "roster" : transform==4 ? "settings" :
                !transform && !spellPage && state.page==panel46::Page::home && !soulDialog && !purchaseChoice ?
                "growth" : "other";
            const double clickToPaintMs=tabResult ?
                std::chrono::duration<double,std::milli>(now-tabOpened).count() : -1.;
            SKSE::log::info("[PSQ-PERF] panel51 tab={} result={} rows={} clickToPaintMs={:.1f} paintMs={:.1f} view={} viewport={}x{} presentMs={} movieClips={} invokeMs={:.2f} built={} reused={}",
                transform,tabResult?(settings.lastDrawFailed?"error":"ready"):"paint",settings.rows.size(),clickToPaintMs,
                std::chrono::duration<double,std::milli>(now-paintStarted).count(),
                view,viewport.width,viewport.height,presentMs,presentedAll?metric("_root.presentClips"):0,invokeMs,built,reused);
            if(tabResult)timingTab=false;
        }
        animationFrame=-1;
    }
    void Focus() {
        Value idx(transform?settings.focus:state.focus);uiMovie->Invoke("_root.setFocus",nullptr,&idx,1);
    }
    int Mouse(const char* path) {
        Value v;
        if(!uiMovie->GetVariable(&v,path)||!v.IsNumber()||v.GetNumber()<0)return -1;
        uiMovie->SetVariable(path,Value(-1));return panel46::inputInt(v.GetNumber());
    }
    void AdvanceMovie(float delta,std::uint32_t time) override {
        if(closing)return;
        {std::scoped_lock guard(mutex);if(!data||data!=current||!uiMovie)closing=true;}
        if(closing){Close();return;}
        RE::IMenu::AdvanceMovie(delta,time);
        if(!shown){
            started=Clock::now();
            const auto paintStart = ticks();
            Paint();
            if(!shown)return;
            clickQueue=uiMovie->IsAvailable("_root.uxNextClick");
            if(clickQueue)uiMovie->SetVariable("_root.uxUseClickQueue",Value(true));
            firstPaint=ticks();
            if (auto* definition = uiMovie->GetMovieDef()) {
                RE::GPtr<RE::GFxMovieDef> retiredDefinition;
                std::scoped_lock guard(mutex);
                if (data == current && panelMovieDefinition.get() != definition) {
                    retiredDefinition = std::move(panelMovieDefinition);
                    panelMovieDefinition.reset(definition);
                }
            }
            SKSE::log::info("[PSQ-PERF] panel.movie ticket={} definition={} queueMs={:.2f} loadMs={:.2f} firstFrameMs={:.2f} drawMs={:.2f}",
                data->ticket,movieSource,(movieStarted-data->ready)/1000.,(movieLoaded-movieStarted)/1000.,
                (paintStart-movieLoaded)/1000.,(firstPaint-paintStart)/1000.);
            Sound(panel46::Sound::openPanel);
        }
        auto page=state.page;auto group=state.group;auto sheet=state.sheet;
        int wasTransform=transform;int previousChoice=purchaseChoice;bool previousSouls=soulDialog;int previousCount=soulCount;
        const bool previousSpellPage=spellPage;
        const int previousSpell=spellTree.selected;
        int focus=transform?settings.focus:state.focus;
        if(transform){
            const auto previousReceipt=settings.potionReceipt;
            settings.poll();
            if(settings.potionReceipt!=previousReceipt)Accent(0x808);
            if(transform==1)settings.updateVisibleSummaries();
            if(!settings.pending && !settings.writing && settings.queuedNavigation>=0)
                Sound(settings.choose(std::exchange(settings.queuedNavigation,-1)));
        }
        if(transform&&settings.closeAfterWrite&&!settings.writing){Sound(panel46::Sound::closePanel);closing=true;Close();return;}
        if(firstPaint){
            auto now=ticks();auto c=data->cast;
            SKSE::log::info("[PSQ-PERF] panel.home ticket={} castToDataMs={:.2f} dataToPaintMs={:.2f} castToPaintMs={:.2f} paintToInputMs={:.2f}",data->ticket,c && c<=data->ready?(data->ready-c)/1000.:-1.,(firstPaint-data->ready)/1000.,c && c<=firstPaint?(firstPaint-c)/1000.:-1.,(now-firstPaint)/1000.);
            firstPaint=0;
        }
        int press=Mouse("_root.pressID");
        if(press>=0&&logPerf18())SKSE::log::info("[PSQ-PERF] panel.feedback tab={} button={} pressToVisualUpdateMs={}",transform,press,Mouse("_root.feedbackMs"));
        int click=Mouse("_root.clicked"),hover=Mouse("_root.hovered");
        if(click>=0 && clickQueue){
            Value next;
            click=uiMovie->Invoke("_root.uxNextClick",&next,nullptr,0) && next.IsNumber()?panel46::inputInt(next.GetNumber()):-1;
        }
        auto known=[&](int id){return std::find(controls.begin(),controls.end(),id)!=controls.end();};
        auto pointer=[&](int id){(transform?settings.focus:state.focus)=id;};
        auto closeSpells=[&]{
            spellPage=false;state.focus=spellpanel::open;started=Clock::now();
        };
        auto flipSpells=[&](int step){
            spellTree.flip(step);spellMessage.clear();Sound(panel46::Sound::flip);
        };
        if(known(hover)&&click<0)Sound(panel46::Sound::focus);
        bool toolbarDirty=false;
        auto activate=[&](int id,bool mouse){
            if(!known(id))return;
            pointer(id);
            if(transform && settings.typing()){
                if(id==92)id=Settings::cancelEntry;
                if(id<Settings::cancelEntry)return;
                Sound(settings.choose(id));return;
            }
            if(id==Settings::menuMute){
                settings.editPref(id);toolbarDirty=true;Sound(panel46::Sound::accept);return;
            }
            if(id==Settings::fitScreen){
                uiMovie->Invoke("_root.scarletFit",nullptr,nullptr,0);Sound(panel46::Sound::accept);return;
            }
            if(transform==4 && settings.prefPage() && id>=Settings::cueFirst && id<Settings::cueFirst+7){
                using S=panel46::Sound;
                constexpr std::array cues{S::openPanel,S::focus,S::accept,S::back,S::flip,S::switchTab,S::closePanel};
                Sound(cues[id-Settings::cueFirst],true);return;
            }
            if(id==209 && transform==1){
                Value ratio;
                if(mouse && uiMovie->GetVariable(&ratio,"_root.scrollRatio") && ratio.IsNumber() && std::isfinite(ratio.GetNumber())){
                    bool choices=settings.screen==Settings::Screen::choices;
                    int maxOffset=choices?int(settings.dialog.options.size())-settings.choicePageSize():int(settings.filtered().size())-Settings::transformRowsPerSheet;
                    if(maxOffset>0){(choices?settings.choicesPage:settings.sheet)=int(std::round(std::clamp(ratio.GetNumber(),0.,1.)*maxOffset));settings.dirty=true;}
                }
                return;
            }
            panelKeys::capture=-1;
            if(transform==4 && (settings.category==3 || settings.category==1) && id>=130 && id<130+panelKeys::count){
                panelKeys::capture=id-130;settings.notice="请按下新热键，Esc 取消。";settings.dirty=true;Sound(panel46::Sound::accept);return;
            }
            if(soulDialog){
                using namespace souls37;
                if(id==back || id==accept){if(id==accept)commit(data,soulCount);soulDialog=false;state.focus=open;}
                else if(id==less)soulCount=(std::max)(1,soulCount-1);
                else if(id==more && soulCount<soulLimit)++soulCount;
                else if(id==all)soulCount=soulLimit;
                else if(id==quantity && mouse && soulLimit>0){Value ratio;if(uiMovie->GetVariable(&ratio,"_root.ratio") && ratio.IsNumber() && std::isfinite(ratio.GetNumber()))
                    soulCount=1+int(std::round(std::clamp(ratio.GetNumber(),0.,1.)*(soulLimit-1)));}
                Sound(id==back?panel46::Sound::back:panel46::Sound::accept);return;
            }
            if(!transform && state.page==panel46::Page::home && id==souls37::open){
                {std::scoped_lock guard(mutex);if(data->purchase)return;}
                soulLimit=visibleReport.rank?souls37::available():0;soulCount=soulLimit?1:0;
                soulDialog=true;state.focus=souls37::back;Sound(panel46::Sound::accept);return;
            }
            if(purchaseChoice){
                if(id!=73 && id!=74)return;
                const int choice=purchaseChoice;
                purchaseChoice=0;state.focus=panel46::offers[choice-1].button;
                if(id==73)StartPurchase59(data,choice);
                Sound(id==73?panel46::Sound::accept:panel46::Sound::back);return;
            }
            if(id==90||id==91||id==93||id==94||id==95){
                int next=id==90?0:id==91?1:id==93?2:id==94?3:4;
                if(transform && settings.writing){queuedTab=next==transform?-1:id;return;}
                queuedTab=-1;
                if(next==transform&&(!next&&!spellPage&&state.page==panel46::Page::home))return;
                if(next&&next==transform)return;
                tabOpened=Clock::now();
                timingTab=next!=0;
                if(transform){settings.leave();if(!measuredPurchase)measuredButton=-1;}
                if(spellPage)closeSpells();
                transform=next;
                if(next)settings.enter(next);else{state.page=panel46::Page::home;state.focus=90;started=Clock::now();}
                Sound(panel46::Sound::switchTab);return;
            }
            if(!transform && spellPage){
                if(id==92){state.close=true;Sound(panel46::Sound::back);}
                else if(id==spellpanel::back){closeSpells();Sound(panel46::Sound::back);}
                else if(id==spellpanel::previous || id==spellpanel::next)flipSpells(id==spellpanel::previous?-1:1);
                else if(id>=spellpanel::firstSchool && id<spellpanel::firstSchool+int(spellpanel::schoolKeys.size())){
                    const int step=id-spellpanel::firstSchool-spellTree.page;
                    if(step)flipSpells(step);
                }else if(id==spellpanel::learn){
                    if(spellTree.canLearn(spellNodes) && panelSpells::Learn(data,spellTree.selected)){
                        spellMessage.clear();spellTree.update=true;Sound(panel46::Sound::accept);
                    }
                }else if(id>=spellpanel::firstNode && id<spellpanel::firstNode+int(spellNodes.size())){
                    if(spellTree.valid(id-spellpanel::firstNode,spellNodes)){
                        spellMessage.clear();spellTree.select(id-spellpanel::firstNode);Sound(panel46::Sound::focus);
                    }
                }
                return;
            }
            if(!transform && state.page==panel46::Page::home && id==spellpanel::open){
                spellTree={};spellMessage.clear();spellPage=true;Sound(panel46::Sound::accept);return;
            }
            if(!transform && state.page==panel46::Page::home && panel46::choiceForButton(id)!=0){
                {std::scoped_lock lock(mutex);if(data->purchase)return;}
                purchaseChoice=panel46::choiceForButton(id);state.focus=74;Sound(panel46::Sound::accept);return;
            }
            if(!transform && id==92){state.close=true;Sound(panel46::Sound::back);return;}
            if(!transform){Sound(state.choose(id));return;}
            if(id==92){if(settings.writing)settings.closeAfterWrite=true;else state.close=true;Sound(panel46::Sound::back);return;}
            double ratio=-1;
            if(mouse&&((id>=40&&id<=48&&(id-40)%3==1)||id==Settings::soundGain||id==Settings::scaleID||id==Settings::scaleID+1)){
                Value v;
                if(!uiMovie->GetVariable(&v,"_root.ratio") || !v.IsNumber() || !std::isfinite(v.GetNumber()))return;
                ratio=std::clamp(v.GetNumber(),0.,1.);
            }
            int step=0;
            if(mouse && (Settings::rowIndex(id)>=0 || (transform==1 && settings.sourceControl(id)) || id==Settings::panelStep || id==Settings::wheelDevice)){
                Value v;
                if(uiMovie->GetVariable(&v,"_root.sgStep") && v.IsNumber())step=std::clamp(panel46::inputInt(v.GetNumber(),0),-1,1);
            }
            Sound(settings.choose(id,ratio,step));
        };
        if(click>=0){
            auto activated=Clock::now();
            Value age;uiMovie->Invoke("_root.releasedAgo",&age,nullptr,0);
            activate(click,true);
            std::string actionKey=transform?settings.selected.key:"home";
            if(click>=90 && click<=95)actionKey="tab."+std::to_string(transform);
            else if(transform && click>=0 && click<settings.sectionCount())actionKey="category."+std::to_string(settings.category);
            if((settings.pending || settings.deferDraw || (click==73 && previousChoice)) && measuredButton<0){
                measuredKey=actionKey;measuredButton=click;measuredPurchase=click==73 && previousChoice;
                clickStarted=activated-std::chrono::milliseconds(age.IsNumber()?(std::max)(0,panel46::inputInt(age.GetNumber())):0);
            }
            SKSE::log::info("[PSQ-PERF] panel.click button={} tab={} key={} ticket={} dispatchMs={:.2f}",click,transform,actionKey,transform?settings.pending:0,std::chrono::duration<double,std::milli>(Clock::now()-activated).count());
        }
        if(queuedTab>=0 && !settings.writing && !state.close)
            activate(std::exchange(queuedTab,-1),false);
        std::vector<std::string> input;
        {std::scoped_lock guard(mutex);input.swap(actions);}
        {   // v0.5: wheel notches from the movie (onMouseWheel); negative is up.
            Value wheelValue;
            Value wheelSeen;
            if(!movieWheel && uiMovie->GetVariable(&wheelSeen,"_root.sgWheelSeen") && wheelSeen.IsNumber() && wheelSeen.GetNumber()!=0){
                movieWheel=true;
                std::erase_if(input,[](const std::string& key){return key=="wheelUp"||key=="wheelDown";});
            }
            if(uiMovie->GetVariable(&wheelValue,"_root.uxWheel") && wheelValue.IsNumber() && wheelValue.GetNumber()!=0){
                const int notches=std::clamp(panel46::inputInt(wheelValue.GetNumber(),0),-8,8);
                uiMovie->SetVariable("_root.uxWheel",Value(0));
                if(!movieWheel.exchange(true))std::erase_if(input,[](const std::string& k){return k=="wheelUp"||k=="wheelDown";});
                input.insert(input.begin(),std::size_t(std::abs(notches)),std::string(notches<0?"wheelUp":"wheelDown"));
            }
        }
        auto dial=[&](int id,int ticks,bool wheel,bool reset=false){
            if(!known(id))return false;
            if(transform && settings.typing())return false;
            if(transform==1 && !wheel && !reset && settings.sourceControl(id)){
                Sound(settings.choose(id,-1,ticks));return true;
            }
            const auto mods=keyModifiers.load();
            const int amount=panel46::railTicks(ticks,mods,wheel && scarlet::get().reverse);
            if(soulDialog && id==souls37::quantity){
                const int before=soulCount;
                soulCount=panel46::moveQuantity(soulCount,soulLimit,amount,reset);
                if(soulCount!=before)Sound(panel46::Sound::flip);
                return true;
            }
            if(!transform)return false;
            if(settings.scalePage()){
                const bool fine=(mods&12u)!=0,coarse=(mods&3u)!=0;
                if(id!=Settings::scaleID && id!=Settings::scaleID+1)return false;
                if(settings.moveScale(id,ticks,fine,coarse,wheel,reset))Sound(panel46::Sound::flip);
                return true;
            }
            if(panel46::bodyAxis(id)>=0){
                if(settings.screen==Settings::Screen::number || settings.screen==Settings::Screen::color){
                    if(settings.pending)return true;
                    const int channel=panel46::bodyAxis(id);
                    if(reset)settings.resetDial(channel);
                    else settings.adjust(channel,amount);
                    Sound(panel46::Sound::flip);return true;
                }
                if((wheel || reset) && transform==1 && settings.bodyProportionPage()){
                    if(settings.nudgeBody(id,amount,reset))Sound(panel46::Sound::flip);
                    return true;
                }
            }
            if(settings.prefPage() && id==Settings::soundGain){
                const auto delta=panel46::railTicks(ticks,mods,wheel && scarlet::get().reverse)*((mods&15u)?1:5);
                if(settings.editPref(id,reset?1.:(scarlet::get().volume+delta)*.01))Sound(panel46::Sound::flip);
                return true;
            }
            if(settings.prefPage() && (id==Settings::panelStep || id==Settings::wheelDevice)){
                if(settings.editPref(id,-1,ticks,reset))Sound(panel46::Sound::flip);return true;
            }
            return false;
        };
        bool scrolled=false;
        for(auto iter=input.begin();iter!=input.end();++iter){
            auto& key=*iter;
            if(previousSouls!=soulDialog||previousChoice!=purchaseChoice||state.close||wasTransform!=transform||state.page!=page||previousSpellPage!=spellPage||(spellPage&&(spellTree.update||previousSpell!=spellTree.selected))||(transform&&settings.dirty&&!(scrolled&&(key=="wheelUp"||key=="wheelDown")))){
                std::scoped_lock guard(mutex);actions.insert(actions.begin(),iter,input.end());break;
            }
            if(transform && settings.typing()){
                if(key.starts_with("edit") && key.size()==5){settings.entryChar(key[4]);continue;}
                if(key=="cancelInput"||key=="back"){activate(Settings::cancelEntry,false);continue;}
                if(key=="enterInput"){activate(Settings::acceptEntry,false);continue;}
                if(key!="ok"&&key!="left"&&key!="right"&&key!="up"&&key!="down")continue;
            }else if(key.starts_with("edit")||key=="cancelInput"||key=="enterInput")continue;
            if(key=="undo"){
                if(transform && known(Settings::undoID))activate(Settings::undoID,false);
                continue;
            }
            if(key=="homeKey"){
                if(transform||soulDialog)dial(transform?settings.focus:state.focus,0,false,true);
                continue;
            }
            if(key.starts_with("bind")){
                int i=panelKeys::capture.exchange(-1);
                if(i>=0 && transform==4 && (settings.category==3 || settings.category==1)){
                    settings.notice=panelKeys::assign(i,std::stoi(key.substr(4)));settings.dirty=true;Sound(panel46::Sound::accept);
                }
                continue;
            }
            const bool wheel=key=="wheelUp" || key=="wheelDown";
            const bool resetRail=key=="rightReset" || key=="middle";
            if((wheel || resetRail) && (transform || soulDialog)){
                Value target;
                if(uiMovie->Invoke("_root.scarletTarget",&target,nullptr,0) && target.IsNumber() &&
                   std::isfinite(target.GetNumber()) && target.GetNumber()>=0. && target.GetNumber()<=512. &&
                   dial(int(target.GetNumber()),key=="wheelUp"?1:-1,true,resetRail)){
                    scrolled=true;continue;
                }
            }
            if(resetRail)continue;
            if(wheel){
                if(transform==1 && settings.scrollTransformList(key=="wheelUp"?-3:3)){
                    if(!scrolled)Sound(panel46::Sound::flip);
                    scrolled=true;
                }else if(transform>1 && !scrolled && settings.flipPage(key=="wheelUp"?-1:1)){
                    Sound(panel46::Sound::flip);
                    scrolled=true;
                }
                continue;
            }
            if(key=="prevTab"||key=="nextTab"){
                constexpr int tabIds[]{90,91,93,94,95};
                if(!purchaseChoice&&!soulDialog)activate(tabIds[(transform+(key=="prevTab"?4:1))%5],false);
                continue;
            }
            int currentFocus=transform?settings.focus:state.focus;
            if((transform || soulDialog) && (key=="left" || key=="right") && dial(currentFocus,key=="right"?1:-1,false))continue;
            if(transform==1 && settings.editBodyProportion(key,panel46::railTicks(1,keyModifiers.load()))){
                Sound(key=="ok"?panel46::Sound::accept:key=="back"?panel46::Sound::back:panel46::Sound::focus);
                continue;
            }
            if(key=="back"){
                if(soulDialog)activate(souls37::back,false);
                else if(purchaseChoice){activate(74,false);}
                else if(spellPage){closeSpells();Sound(panel46::Sound::back);}
                else if(transform&&settings.writing){settings.closeAfterWrite=true;}
                else if(transform&&settings.screen!=Settings::Screen::rows&&!settings.pending)Sound(settings.choose(29));
                else if(transform==3 && !settings.pending && settings.rosterDetail()){
                    auto rows=settings.filtered();
                    auto back=std::find_if(rows.begin(),rows.end(),[](auto r){return r->key=="ThrallSkillsBack";});
                    if(back!=rows.end())Sound(settings.choose(Settings::rowId(int(back-rows.begin()))));
                }
                else if(transform==3 && !settings.pending && settings.memberSlot>=0)Sound(settings.choose(60));
                else if(transform){state.close=true;Sound(panel46::Sound::back);}
                else Sound(state.back());
            }else if(key=="help"){if(transform)settings.help(currentFocus);}
            else if(key=="ok" && known(currentFocus)){Value id(currentFocus);uiMovie->Invoke("_root.uxPress",nullptr,&id,1);activate(currentFocus,false);}
            else if(spellPage&&(key=="left"||key=="right"))flipSpells(key=="left"?-1:1);
            else if(!transform&&state.page==panel46::Page::traits&&(key=="left"||key=="right"))Sound(state.key(key));
            else if(key=="left"||key=="right"||key=="up"||key=="down"){
                const int dx=(key=="right")-(key=="left"),dy=(key=="down")-(key=="up");
                const int row=Settings::rowIndex(currentFocus);
                if(transform==1&&dy&&row>=0 && ((dy<0 && row==0)||(dy>0 && row==Settings::transformRowsPerSheet-1)) && settings.scrollTransformList(dy)){
                    Sound(panel46::Sound::flip);continue;
                }
                int next=nearest(currentFocus,dx,dy);
                if(next>=0&&next!=currentFocus){
                    pointer(next);
                    if(transform==1 && (Settings::rowIndex(currentFocus)>=0 || Settings::rowIndex(next)>=0))
                        settings.dirty=true;
                    Sound(panel46::Sound::focus);
                }
            }
        }
        if(state.close){Sound(panel46::Sound::closePanel);closing=true;Close();return;}
        
        bool refresh=toolbarDirty||previousSouls!=soulDialog||previousCount!=soulCount||previousChoice!=purchaseChoice||wasTransform!=transform||(transform&&settings.dirty)||page!=state.page||group!=state.group||sheet!=state.sheet||spellPage!=previousSpellPage||(spellPage && previousSpell!=spellTree.selected);
        int learned=0, learnedIndex=-1;
        {
            std::scoped_lock guard(mutex);
            if(data->learningChanged){
                data->learningChanged=false;
                learned=data->learningResult;
                learnedIndex=data->learningIndex;
                spellTree.update=true;
            }
        }
        if(spellTree.update && (spellPage || learned==1)){
            if(learned==1){
                Accent(0x807);
                auto* quest=RE::TESForm::LookupByID<RE::TESQuest>(data->owner);
                if(auto script=quest?GameplayQuest(quest):nullptr){
                    runtime34::Job job;job.q=script;
                    std::scoped_lock guard(mutex);data->report.energy=runtime34::Global(job,"SuccubusEnergy");
                }
                if(!transform)refresh=true;
            }
            if(spellPage){
                spellNodes=panelSpells::Read(data->owner,spellTree.page);
                if(!spellTree.valid(spellTree.selected,spellNodes)){
                    spellTree.resolve(spellNodes);
                    state.focus=spellTree.selected<0?spellpanel::back:spellpanel::firstNode+spellTree.selected;
                }
                if(learned && learnedIndex==spellTree.selected){
                    spellMessage=spellpanel::receipt(learned);
                }
                refresh=true;
            }
            spellTree.update=false;
        }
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
        if(measuredButton>=0 && !settings.pending && !settings.deferDraw){
            bool ready=true;
            if(measuredPurchase){std::scoped_lock lock(mutex);ready=data->purchase==0;}
            if(ready){
                SKSE::log::info("[PSQ-PERF] panel.result button={} tab={} key={} releaseToResultPaintMs={:.1f}",measuredButton,transform,measuredKey,std::chrono::duration<double,std::milli>(Clock::now()-clickStarted).count());
                measuredButton=-1;measuredPurchase=false;
            }
        }

    }
};
