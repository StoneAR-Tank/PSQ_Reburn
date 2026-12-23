    static constexpr int claimBottle=230, autoBottle=231, divertBottle=232;
    static constexpr int potionGroupFirst=234, recipeFirst=237;
    static constexpr int potionLess=245, potionMore=246, potionAll=247, potionCraft=248;
    int potionGroup{}, potionChoice{}, potionAmount=1;
    mutable int potionMax{};
    unsigned potionRevision{},potionReceipt{};
    int recipeIndex() const { return potionGroup * potion42::tiers + potionChoice; }

    void paintDrain(std::vector<Op>& out) const {
        auto add=[&](std::string kind,int x,int y,int w,int h,std::string a={},std::string b={},int id=-1){
            out.push_back({std::move(kind),x,y,w,h,id,std::move(a),std::move(b)});
        };
        const auto state=potion42::Read();
        const auto stored=potion42::balance();
        const int count=potion42::bottles(stored);
        const auto remaining=potion42::remainder(stored);
        const bool interactive=state.enabled && !pending;
        Canvas c{out};c.leather(27,473);c.panel(512,740);
        c.header(58,122,232,"精液药剂提取");
        c.draw("small",294,129,194,29,state.script?psq::paneltext::Format("当前吸取效率  {:.2f} ×",state.efficiency):"当前吸取效率  —");
        c.divider(57,153,415);
        add("potionArt",160,179,314,311,"cauldron",
            std::format("{:.4f}|{}|{:.2f}|{}",double(remaining)/potion42::perBottle,count,state.enabled?state.efficiency:0.f,potionReceipt));
        add("potionMeter",63,219,68,202,std::to_string(double(remaining)/potion42::perBottle));
        add("centerSmall",48,179,100,30,"× "+std::to_string(count));
        add("centerSmall",45,444,101,24,panel46::number(float(remaining)/100.f)+" / 50");
        c.divider(58,473,410);
        auto* smallPotion=weilong::form<RE::AlchemyItem>(0xe1b);
        c.draw("potionArt",59,496,22,23,"bottle");
        c.draw("small",91,496,354,24,psq::paneltext::Format("背包小瓶   {}",potion42::count(state.player,smallPotion)));
        const bool claimable=interactive && smallPotion && !state.autoMode && count;
        add(claimable?"potionButton":"potionDisabled",59,531,411,39,"领取精液药剂",count?"×"+std::to_string(count):"",claimable?claimBottle:-1);
        c.switchAt(autoBottle,58,577,174,"自动获取",state.autoMode,interactive);
        c.switchAt(divertBottle,248,577,222,"吸取时累计原料",state.manualMode && !state.autoMode,interactive && !state.autoMode);
        add("small",58,619,415,26,state.autoMode?(potion42::automatic(true,state.percent,state.threshold)?"自动获取已开启":"等待能量超过自动获取阈值"):
            state.manualMode?"每满 50 点可领取一瓶，余量结转":"能量优先用于恢复，仅累计溢出部分");
        for(int i=0;i<int(drainSections.size());++i){
            constexpr std::array icon{"growth","souls","feed","alchemy"};
            add("tab",539+i*174,119,166,37,drainSections[i],i==category?"active":"",i);
            add("potionArt",549+i*174,128,17,17,icon[i]);
        }
        const auto items=filtered();
        auto drawItem=[&](int index,int x,int y,int width,int h=33,std::string name={}){
            if(index<0 || index>=int(items.size()))return;
            const auto& item=*items[index];
            if(item.key=="Header")c.divider(x,y,width,item.label);
            else c.edit(rowId(index),x,y,width,h,item,name);
        };
        if(category==0){
            auto at=[&](std::string_view key,int x,int y,int w,std::string name={}){
                for(int i=0;i<int(items.size());++i)if(items[i]->key==key)drawItem(i,x,y,w,34,name);
            };
            at("AllowKill",540,173,320,"允许吸取时死亡");
            at("ProtectLovedFromDrainKill",896,173,330,"保护爱人与眷属");
            at("PSQPartnerRoles042",540,215,686,"异性恋模式");
            at("DrainValueMultipliers",540,260,686,"吸取倍率");
            c.divider(540,299,686);
            at("SkillDrainMode",540,334,333);
            at("AttributeDrainMode",893,334,333);
            at("RacialTraitDrainMode",540,391,686,"种族特性夺取");
            at("AllowDrainFromFemale",540,437,327,"允许吸取女性");
            at("AllowDrainFromBeast",893,437,333,"允许吸取野兽");
            at("AllowDrainFromUndead",540,476,327,"允许吸取亡灵");
            at("FastMode",893,476,333,"快速模式");
            at("AutoExtractSemenPotionThreshold",540,534,327,"自动获取能量阈值");
            at("FastModeTime",893,534,333,"快速模式时长");
            if(items.empty() && pending)add("small",550,176,640,30,"正在读取当前存档…");
        }else if(category!=3){
            int step=(std::min)(48,416/(std::max)(1,int(items.size())));
            for(int i=0;i<int(items.size());++i)drawItem(i,540,177+i*step,685,step-3);
        }else{
            for(int i=0;i<int(items.size());++i)drawItem(i,558,165+i*34,650);
            constexpr std::array labels{"魅魔汁液","魅魔毒液","浓缩装瓶"};
            constexpr std::array icons{"juice","venom","bottle"};
            for(int i=0;i<int(labels.size());++i){
                add("tab",568+i*216,238,207,32,labels[i],i==potionGroup?"active":"",potionGroupFirst+i);
                add("potionArt",578+i*216,245,18,18,icons[i]);
            }
            const int choices=potionGroup==2?2:potion42::tiers;
            for(int i=0;i<choices;++i){
                auto spec=potion42::recipe(potionGroup*potion42::tiers+i);
                auto* output=weilong::form<RE::AlchemyItem>(spec.output);
                add("option",568+(i%4)*162,280+(i/4)*36,154,30,
                    potionGroup==2 && output && output->GetName() && *output->GetName()?output->GetName():psq::paneltext::Format("{} 级",i+1),"",recipeFirst+i);
                if(i==potionChoice)out.back().role="selected";
            }
            const auto info=potion42::RecipeInfo(state.player,recipeIndex());
            potionMax=info.max;
            if(info.input && info.output){
                const int n=std::clamp(potionAmount,1,(std::max)(1,potionMax));
                const auto name=[](auto* form){const auto* label=form->GetName();return label && *label?label:"—";};
                add("row",568,371,641,36,name(info.input),psq::paneltext::Format("×{}    持有 {}",int64_t(info.cost)*n,info.owned));
                add("row",568,414,641,36,name(info.output),std::format("×{}",n));
                auto control=[&](int id,int x,int w,std::string label,bool allowed){
                    add(allowed?"potionButton":"potionDisabled",x,480,w,35,std::move(label),{},allowed?id:-1);
                };
                control(potionLess,568,66,"−",n>1);
                add("centerSmall",646,482,101,31,potionMax?std::to_string(n):"0");
                control(potionMore,760,66,"+",n<potionMax);
                control(potionAll,840,135,"最大数量",potionMax>0);
                control(potionCraft,989,220,"合成",interactive && potionMax>0);
                if(!potionMax)add("small",569,532,640,24,"材料不足");
            }else add("small",569,405,640,28,psq::localization::Display("缺少配方物品，无法合成","Missing recipe item. Cannot craft.","必要なアイテムがないため合成できません","缺少配方物品，無法合成","재료나 제조 결과물이 없어 합성할 수 없습니다"));
        }
        if(!notice.empty() && !pending)add("small",549,613,663,29,psq::paneltext::Resolve(notice));
        else tray(c,539,685,false,false);
    }
    std::optional<Sound> choosePotion(int id) {
        if(tab!=2 || screen!=Screen::rows || id<claimBottle || id>potionCraft)return {};
        if(pending || deferDraw)return Sound::silent;
        if(id==claimBottle || id==autoBottle || id==divertBottle){
            selected={id==claimBottle?"AlchemyClaim":id==autoBottle?"AutoExtractSemenPotion":"ExtractSemenPotion","text","","",0};
            request(Task::commit);
        }else if(category!=3)return Sound::silent;
        else if(id>=potionGroupFirst && id<potionGroupFirst+3){
            potionGroup=id-potionGroupFirst;potionChoice=0;potionAmount=1;
        }else if(id>=recipeFirst && id<recipeFirst+(potionGroup==2?2:potion42::tiers)){
            potionChoice=id-recipeFirst;potionAmount=1;
        }else if(id>=potionLess && id<=potionAll){
            const int n=std::clamp(potionAmount,1,(std::max)(1,potionMax));
            if(id==potionAll)potionAmount=(std::max)(1,potionMax);
            else if(id==potionMore)potionAmount=n<potionMax?n+1:n;
            else potionAmount=(std::max)(1,n-1);
        }else if(id==potionCraft && potionMax>0){
            selected={"AlchemyCraft","text","","",0,recipeIndex()};
            request(Task::commit,std::clamp(potionAmount,1,potionMax));
        }else return Sound::silent;
        return Sound::accept;
    }
