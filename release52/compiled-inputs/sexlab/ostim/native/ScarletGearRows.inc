namespace gear50 {
constexpr std::array headName{"头冠","耳饰","面纱","眼罩"};
constexpr std::array partAt{-1,0,2,-1,1,3,-1,4,-1};
bool ready(int family){return family==0 && weilong::ready();}
// Append one entry per complete main-part preset. A sparse Papyrus list
// contains indices into its own StorageUtil mapping, not native Form choices.
// Mark those entries -1 so they keep using the original OnMenuAccept callback.
void appendBundles(Dialog& d,int part,bool usingSet){
    if(part<0 || part>=5 || d.options.empty())return;
    if(d.sources.empty())d.sources.resize(d.options.size(),-1);
    if(d.sources.size()!=d.options.size())return;
    const int picked=usingSet?wlSelection(part):-1;
    if(usingSet)d.start=part==3 && weilong::legacyCrown()?0:-1;
    for(int i=0;i<int(wlBundles[part].size());++i){
        std::array<int,15> scratch{};
        if(!scarlet::mainBundle(part,i,scratch))continue;
        if(picked==i)d.start=double(d.options.size());
        d.options.push_back(wlLabel(part,i));
        d.sources.push_back(weilong::menuBase+i);
    }
}
void mergeMain(const Row& row,Dialog& d){
    if(row.key.size()!=14 || !row.key.starts_with("TransformPart") || row.key.back()<'0' || row.key.back()>'4')return;
    auto* actor=RE::PlayerCharacter::GetSingleton();
    if(!actor || !actor->GetRace() || !ready(IsUBEActor(nullptr,actor)))return;
    const auto race=actor->GetRace()->GetFormID();
    if(d.outfitRace && d.outfitRace!=race)return;
    const int part=row.key.back()-'0';
    snapshot50::Job j;j.actor=actor;j.quest=weilong::form<RE::TESQuest>(0xd62);
    if(!j.quest)return;
    j.q=GameplayQuest(j.quest);if(!j.q)return;
    d.outfitRace=race;
    appendBundles(d,part,runtime34::PartSelected(j,part) && runtime34::PartSource(j,part)==101);
}
void rows(std::vector<Row>& items){
    auto* a=RE::PlayerCharacter::GetSingleton();
    snapshot50::Job j;
    j.quest=weilong::form<RE::TESQuest>(0xd62);
    if(!j.quest || !a || !a->GetRace())return;
    j.q=GameplayQuest(j.quest);
    if(!j.q)return;
    j.actor=a;
    const int family=IsUBEActor(nullptr,a);
    if(family<0)return;
    const auto race=a->GetRace()->GetFormID();
    auto add=[&](int group,std::string key,std::string label,std::string value,bool off=false){
        items.push_back({std::move(key),"menu",std::move(label),std::move(value),off?1:0,group,race});
    };
    const bool wl=ready(family);
    std::erase_if(items,[](auto& r){return r.key=="WLCrown"||r.key=="GearUndo50"||r.key.starts_with("SG:");});
    for(int g=0;g<5;++g){
        auto recent=scarlet::history(g);
        if((wl || g==3) && recent.before.usable() && recent.available(menu40::currentSet(j,g)))
            items.push_back({"GearUndo50","read","","",1,g,race});
    }
    if(!weilong::form<RE::TESGlobal>(0xcc30))return;
    const auto current=scarlet::current(menu40::SavedLegacyCrown(j));
    int count=int(std::count_if(current.piece.begin(),current.piece.end(),[](int v){return v!=0;}));
    if(wl){
        int c=scarlet::preset(current);
        add(3,"SG:p3","头饰组合",c?wlBundles[3][weilong::crownBundles[c-1]].name:count?psq::paneltext::Format("自选 · {} 件",count):"选择预设");
    }
    int available=0;
    for(int i=0;i<4;++i){
        const auto list=scarlet::headItems(i,family==1);
        if(list.size()<=1&&!current.piece[i])continue;
        ++available;
        const auto v=current.piece[i];
        add(3,"SG:h"+std::to_string(i),headName[i],v&&!scarlet::source(v)?"需要对应服装包":scarlet::label(v),list.size()==1&&!v);
    }
    if(available||count)add(3,"SG:x3","清空头饰","›",count==0);
    if(count)for(auto& r:items)if(r.key=="TransformPart3")
        r.member=std::format(" · +{}",count);
}
bool dialog(const Row& row, Dialog& d){
    const int group=row.slot;
    auto* a=RE::PlayerCharacter::GetSingleton();
    if(group!=3 || !a || !a->GetRace() || a->GetRace()->GetFormID()!=row.owner)return false;
    const auto family=IsUBEActor(nullptr,a);
    if(family<0)return false;
    d.outfitRace=row.owner;
    snapshot50::Job j;j.quest=weilong::form<RE::TESQuest>(0xd62);
    if(!j.quest)return false;
    j.q=GameplayQuest(j.quest);j.actor=a;if(!j.q)return false;
    auto add=[&](int code,std::string label,bool picked){
        if(picked)d.start=double(d.options.size());
        d.options.push_back(std::move(label));d.sources.push_back(code);
    };
    const auto head=scarlet::current(menu40::SavedLegacyCrown(j));
    if(row.key=="SG:p3" && ready(family)){
        d.start=-1;
        const int selected=scarlet::preset(head);
        for(int i=0;i<int(weilong::crownBundles.size());++i){
            const auto& pack=wlBundles[3][weilong::crownBundles[i]];
            if(std::all_of(pack.pieces.begin(),pack.pieces.end(),[](int v){return scarlet::source(v)!=nullptr;}))
                add(weilong::crownBase+i+1,pack.name,i+1==selected);
        }
    }else if(row.key.starts_with("SG:h") && row.key.size()==5){
        int c=row.key.back()-'0';if(c<0||c>=4)return false;
        d.start=-1;
        auto options=scarlet::headItems(c,family==1);
        for(int i=0;i<int(options.size());++i)add(scarlet::headCode(c,i),scarlet::label(options[i]),head.piece[c]==options[i]);
    }else if(row.key=="SG:x3"){
        d.start=-1;add(scarlet::clearBase+3,"确认清空头饰，保留恶魔角",false);
    }
    return !d.options.empty();
}
}
