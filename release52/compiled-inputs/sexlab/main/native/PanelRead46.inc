using Tag=RE::StaticFunctionTag;
std::vector<String> FloatKeys(Tag*) {
    std::vector<String> out;
    for(auto suffix:{"Health","Magicka","Stamina","Total"})out.emplace_back(std::string("PSQ_Growth_Attribute_")+suffix);
    for(auto key:keys)out.emplace_back(std::string("PSQ_Growth_Skill_")+key);
    out.emplace_back("PSQ_Growth_Skill_Total");
    return out;
}
std::vector<String> IntKeys(Tag*) {
    return {"PSQ_Growth_StrongBody_Magicka","PSQ_Growth_StrongBody_CarryWeight","PSQ_Growth_StrongBody_PerkPoints","PSQ_Growth_RacialTraits","PSQ_Growth_StrongBody_Health","PSQ_Growth_StrongBody_Stamina"};
}
void Unlocks(panel46::Report& r,runtime34::Job& j) {
    int next=r.rank+1;auto& list=r.unlocks;
    if(!r.rank){list.emplace_back("尚未成为魅魔");return;}
    if(r.rank==10){list.emplace_back("已达到最高等级");return;}
    constexpr std::array ability{"魅魔吸取生命","魅魔吸取体力","魅魔远程吸取","肉棒","附棒","眷属化","赤裸","束缚","欲望","欲毒","面板属性强化","学习","召唤商人","法转","自慰"};
    for(int i=0;i<15;++i)if(i!=11 && psq::rules::UnlockRank(i)==next)list.emplace_back(ability[i]);
    if(next==3) {
        const char* name=nullptr;
        try{if(auto* spell=j.prop<RE::SpellItem>("SuccubusStorageSpell"))name=spell->GetName();}
        catch(const std::exception& e){SKSE::log::debug("PSQ panel unlock: {}",e.what());}
        list.emplace_back(name && *name ? name : "魅魔储藏空间");
    }
    if(next==4){list.emplace_back("能量感知");if(j.integer("RacialTraitDrainMode")==1)list.emplace_back("种族特性夺取");}
    if(next>=5)
        list.emplace_back(std::string("属性吸取 · ")+(next>=8?"三项各 ":"最高一项 ")+std::to_string(psq::rules::DrainAmount(next))+" 点");
    if(list.empty())list.emplace_back("本级没有新增能力");
}
int Publish(RE::TESQuest* owner,panel46::Report report,bool early=false) {
    auto* queue=RE::UIMessageQueue::GetSingleton();auto* ui=RE::UI::GetSingleton();
    if(!owner||!queue||!ui||!ui->menuMap.contains(String(menuName)))return false;
    std::scoped_lock guard(mutex);
    if(current)return early?-1:current->ticket;
    static bool movieAvailable=false;
    if(!movieAvailable)movieAvailable=RE::BSScaleformManager::FileExists("Interface/PSQGrowthOverview.swf");
    if(!movieAvailable)return false;
    current=std::make_shared<Snapshot>();
    sequence=sequence==INT_MAX?1:sequence+1;
    current->cast=castTime.exchange(0);current->ready=ticks();
    current->ticket=sequence;current->owner=owner->GetFormID();current->report=std::move(report);
    if(early){
        current->recordsReady=false;
        current->recordsAvailable=lastGrowth && lastGrowthOwner==current->owner;
        if(current->recordsAvailable)lastGrowth->apply(current->report);
    }
    queue->AddMessage(menuName,RE::UI_MESSAGE_TYPE::kShow,nullptr);
    return current->ticket;
}
bool Inspect(RE::TESQuest* owner,panel46::Report& r) {
    if(!owner)return false;
    runtime34::Job j;j.quest=owner;j.q=GameplayQuest(owner);
    if(!j.q)return false;
    try{
        r.rank=runtime34::Succubus(j)?std::clamp(runtime34::Rank(j),0,10):0;
        r.canStrengthen=r.rank>=psq::rules::UnlockRank(10);
        r.xp=runtime34::Global(j,"SuccubusEXP")*100.f;
        r.threshold=r.rank?runtime34::NextXP(nullptr,j.prop<RE::TESGlobal>("SuccubusRank")):0.f;
        r.energy=runtime34::Global(j,"SuccubusEnergy");r.capacity=j.field("MaxEnergy").GetFloat();
        r.daily=j.field("EnergyConsumption").GetFloat();r.cooldown=runtime34::RankShout(j)*100.f;
        r.cost=float(runtime34::RankMagic(j));r.walk=runtime34::RankSpeed(j,false);r.transformed=runtime34::RankSpeed(j,true);
        r.members=psq::rules::ThrallCapacity(r.rank);
        r.next.reset();
        if(r.rank>0 && r.rank<10 && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy")){
            const int next=r.rank+1;
            r.next=panel46::Report::Projection{
                j.flag("EnableRankShoutCooldownBonus")?psq::rules::ShoutReduction(next)*100.f:0.f,
                float(psq::rules::MagicReduction(next,j.flag("IsHenshined"))),
                psq::rules::RankSpeed(next,false),psq::rules::RankSpeed(next,true),psq::rules::ThrallCapacity(next)};
        }
        r.unlocks.clear();
        Unlocks(r,j);
    }catch(const std::exception& e){SKSE::log::warn("PSQ panel: {}",e.what());return false;}
    return true;
}
int BeginReport(Tag*,RE::TESQuest* owner){
    panel46::Report r;
    return Inspect(owner,r)?Publish(owner,std::move(r),true):0;
}
void FinishReport(Tag*,int ticket,std::vector<float> values,std::vector<int> counts,int acquired){
    if(ticket<=0 || values.size()!=23 || (counts.size()!=4 && counts.size()!=6))return;
    StoredGrowth records;
    std::copy_n(values.begin(),4,records.attributes.begin());
    std::copy_n(values.begin()+4,18,records.skills.begin());
    records.skillTotal=values.back();
    std::copy_n(counts.begin(),3,records.records.begin());
    if(counts.size()==6){records.records[3]=counts[4];records.records[4]=counts[5];}
    records.acquired=(std::max)(0,acquired);
    std::scoped_lock lock(mutex);
    if(!current || current->ticket!=ticket || current->recordsReady)return;
    records.apply(current->report);
    current->recordsAvailable=current->recordsReady=true;
    current->purchaseChanged=true;
    lastGrowth=records;lastGrowthOwner=current->owner;
    SKSE::log::info("[PSQ-PERF] panel.records ticket={} readyAfterRequestMs={:.2f}",ticket,(ticks()-current->ready)/1000.);
}
bool Open(Tag*,RE::TESQuest* owner,std::vector<float> values,std::vector<int> counts,int acquired) {
    if(values.size()!=23||(counts.size()!=4 && counts.size()!=6))return false;
    panel46::Report r;if(!Inspect(owner,r))return false;
    std::copy_n(values.begin(),4,r.attributes.begin());std::copy_n(values.begin()+4,18,r.skills.begin());r.skillTotal=values.back();
    std::copy_n(counts.begin(),3,r.records.begin());
    if(counts.size()==6){r.records[3]=counts[4];r.records[4]=counts[5];}
    r.acquired=(std::max)(0,acquired);
    return Publish(owner,std::move(r));
}
// Serialized calls from the previous API can still finish on the original signature.
bool Show(Tag*,RE::TESQuest* owner,int rank,std::vector<float> values,int acquired) {
    if(values.size()!=25)return false;
    panel46::Report r;if(!Inspect(owner,r))return false;
    std::copy_n(values.begin()+4,3,r.attributes.begin());std::copy_n(values.begin()+7,18,r.skills.begin());
    for(int i=0;i<3;++i)r.attributes[3]+=r.attributes[i];
    for(float v:r.skills)r.skillTotal+=v;
    r.acquired=acquired;
    return Publish(owner,std::move(r));
}
String ActiveCatalog(Tag*) {
    return external33::PluginLoaded(nullptr,"Mannaz - Integrated Races of Skyrim.esp")?"PSQ/RacialTraitsMannaz":"PSQ/RacialTraitsVanilla";
}
bool Catalog(Tag*,int ticket,bool historical,std::vector<RE::TESForm*> acquired,std::vector<String> owners,std::vector<int> primary,
             std::vector<int> grants,std::vector<String> names,std::vector<String> races) {
    if(names.empty())return historical;
    if(names.size()!=primary.size()||names.size()!=owners.size()||names.size()!=races.size())return false;
    auto* player=RE::PlayerCharacter::GetSingleton();if(!player)return false;
    std::vector<RE::SpellItem*> seen;
    {std::scoped_lock lock(mutex);if(!current||current->ticket!=ticket||current->delivered)return false;seen=current->seen;}
    auto result=RacialCollectionRows(nullptr,player,player->GetRace(),owners,primary,grants,acquired,seen,historical,int(owners.size()));
    if(result.empty()||result[0]!=-1||result.size()%2!=1)return false;
    std::scoped_lock lock(mutex);if(!current||current->ticket!=ticket||current->delivered)return false;
    auto* handler=RE::TESDataHandler::GetSingleton();
    for(size_t i=1;i+1<result.size();i+=2){
        int n=result[i];current->traits.push_back({names[n].c_str(),races[n].c_str(),result[i+1]});
        current->seen.push_back(handler->LookupForm<RE::SpellItem>(primary[n],owners[n].c_str()));
    }
    return true;
}
void EndCatalog(Tag*,int ticket,bool success) {
    std::scoped_lock lock(mutex);
    if(current&&current->ticket==ticket&&!current->delivered){current->delivered=true;current->failed=!success;}
}
