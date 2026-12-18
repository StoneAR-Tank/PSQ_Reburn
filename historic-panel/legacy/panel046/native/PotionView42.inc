    static constexpr int claimBottle=230, autoBottle=231, divertBottle=232;
    static constexpr int potionGroupFirst=234, recipeFirst=237;
    static constexpr int potionLess=245, potionMore=246, potionAll=247, potionCraft=248;
    int potionGroup{}, potionChoice{}, potionAmount=1;
    mutable int potionMax{};
    unsigned potionRevision{};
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
        add("transformStage",52,104,485,536);
        add("transformSide",549,104,679,536);
        add("head",74,119,440,34,"精液药剂提取");
        add("potionArt",164,174,339,333,"cauldron");
        add("potionMeter",83,215,61,254,std::to_string(double(remaining)/potion42::perBottle));
        add("centerSmall",72,183,83,30,"×"+std::to_string(count));
        add("centerSmall",68,478,100,24,panel46::number(float(remaining)/100.f)+" / 50");
        add(interactive && !state.autoMode && count?"potionButton":"potionDisabled",74,520,442,35,"领取精液药剂",count?"×"+std::to_string(count):"",interactive && !state.autoMode && count?claimBottle:-1);
        add(interactive?"potionButton":"potionDisabled",74,562,213,35,"自动获取",state.autoMode?"开启":"关闭",interactive?autoBottle:-1);
        add(interactive && !state.autoMode?"potionButton":"potionDisabled",296,562,220,35,"吸取时累计原料",state.manualMode && !state.autoMode?"开启":"关闭",interactive && !state.autoMode?divertBottle:-1);
        add("small",76,605,436,23,state.autoMode?(potion42::automatic(true,state.percent,state.threshold)?"自动获取已开启":"等待能量超过自动获取阈值"):
            state.manualMode?"每满 50 点可领取一瓶，余量结转":"能量优先用于恢复，仅累计溢出部分");
        for(int i=0;i<int(drainSections.size());++i){
            constexpr std::array icon{"growth","souls","feed","alchemy"};
            add("tab",566+i*160,119,154,37,drainSections[i],i==category?"active":"",i);
            add("potionArt",574+i*160,128,17,17,icon[i]);
        }
        const auto items=filtered();
        auto row=[&](int index,int y){
            const auto& item=*items[index];
            const bool off=(item.flags&1)||item.kind=="read";
            if(item.key=="Header")add("head",568,y,641,30,item.label);
            else {
                add(rowKind(item,off),568,y,641,30,item.label,item.value,off?-1:rowId(index));
                out.back().key=item.key;
            }
        };
        if(category!=3){
            for(int i=0;i<int(items.size());++i)row(i,166+i*34);
            if(items.empty() && pending)add("small",570,177,638,30,"正在读取当前存档…");
        }else{
            for(int i=0;i<int(items.size());++i)row(i,163+i*34);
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
                    potionGroup==2 && output?output->GetName():std::format("{} 级",i+1),"",recipeFirst+i);
                if(i==potionChoice)out.back().role="selected";
            }
            const auto info=potion42::RecipeInfo(state.player,recipeIndex());
            potionMax=info.max;
            if(info.input && info.output){
                const int n=std::clamp(potionAmount,1,(std::max)(1,potionMax));
                add("row",568,371,641,36,info.input->GetName(),std::format("×{}    持有 {}",int64_t(info.cost)*n,info.owned));
                add("row",568,414,641,36,info.output->GetName(),std::format("×{}",n));
                auto control=[&](int id,int x,int w,std::string label,bool allowed){
                    add(allowed?"potionButton":"potionDisabled",x,480,w,35,std::move(label),{},allowed?id:-1);
                };
                control(potionLess,568,66,"−",n>1);
                add("centerSmall",646,482,101,31,potionMax?std::to_string(n):"0");
                control(potionMore,760,66,"+",n<potionMax);
                control(potionAll,840,135,"最大数量",potionMax>0);
                control(potionCraft,989,220,"合成",interactive && potionMax>0);
                if(!potionMax)add("small",569,532,640,24,"材料不足");
            }
        }
        if(!notice.empty() && !pending)add("small",569,604,635,26,cut(notice,0,38));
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
