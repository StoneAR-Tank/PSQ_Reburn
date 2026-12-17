        constexpr std::array tabs{"$PSQPanel_Overview","$PSQPanel_Transform","$PSQPanel_Drain","$PSQPanel_Thralls","$PSQPanel_Other"};
        constexpr std::array ids{90,91,93,94,95};
        const auto prefs=scarlet::get();
        constexpr panel46::Grid nav{282,818,8,5};
        if(!purchaseChoice && !soulDialog){
            ops.push_back({"option",1120,20,39,40,Settings::menuMute,"","","audio"+std::to_string(prefs.audio && prefs.volume>0)});
            ops.push_back({"option",1160,20,39,40,Settings::fitScreen,"","","fit"});
        }
        for(int n=0;n<int(tabs.size());++n)ops.push_back({"tab",nav.x(n),20,nav.width(n),43,ids[n],tabs[n],n==transform?"active":""});
std::vector<std::string> roles;
bool pendingPurchase=false,recordsReady=true;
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
