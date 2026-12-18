// These are selected settings. Enumerating compatible choices belongs to the
// corresponding button's open/commit handlers, never the tab's draw path.
namespace transform51 {
using Job=snapshot50::Job;
using Armor=RE::TESObjectARMO;
using Clock=std::chrono::steady_clock;

String savedText(Job& j,const char* key) {
    auto& v=j.field(key);
    return v.IsString()?String(v.GetString()):String{};
}

String body(Job& j) {
    if(!j.flag("HenshinBody"))return String("$PSQ_BodyNoChange");
    auto name=savedText(j,"TransformPresetName");
    if(!name.empty())return name;
    auto id=savedText(j,"BCNGSelectedPresetId");
    if(!id.empty())return id;
    if(j.integer("TransformPresetCatalogVersion")<1) {
        constexpr std::array old{"GT+++","性感骚鸡CBBE 3BA身形","MouseBell V2","Demonic Body"};
        int i=j.integer("SuccubusBodySelection");
        if(i>=1 && i<=int(old.size()))return String(old[i-1]);
    }
    return String("$PSQ_BCNGPresetMissing");
}

String eyes(Job& j,String localized) {
    int index=j.integer("SuccubusEyeMaterialSelection");
    if(!j.flag("HenshinEyes")||index<1)return String("$PSQ_EyeNoChange");
    if(!localized.empty())return localized;
    auto names=outfitPlanner28::ArrayField(j.q,"TransformEyeNames");
    if(names && unsigned(index)<=names->size() && (*names)[index-1].IsString())
        return String((*names)[index-1].GetString());
    return String(std::format("眼睛材质 {}",index));
}

String wings(Job& j,RE::TESDataHandler& data,String awu) {
    if(!j.flag("HenshinWings"))return String("$PSQ_WingsSwitchOff");
    if(j.integer("AWUWingID")>0)return awu.empty()?String("$PSQ_WingsSwitchOff"):awu;
    auto* item=j.prop<Armor>("PSQSuccubusWings");
    if(!item)return String("$PSQ_WingsSwitchOff");
    auto slot=outfitPlanner28::Identify(data,item);
    if(slot.part==5 && slot.selection>=1 && slot.selection<=8)
        return String(std::format("$PSQ_OutfitWing{}",slot.selection));
    auto* name=item->GetName();
    return String(name && *name?name:"$PSQ_OutfitUnavailable");
}

String outfit(Job& j,RE::TESDataHandler& data,const RE::BSTSmartPointer<RE::BSScript::Array>& sources,int part) {
    if(!runtime34::PartSelected(j,part))return String("$PSQ_PartSwitchOff");
    int source=0;
    auto* item=j.prop<Armor>(outfitPlanner28::pieceFields[part]);
    const bool hasSource=sources && sources->size()==5 && (*sources)[part].IsInt();
    if(hasSource)
        source=(*sources)[part].GetSInt();
    else if(item) { // A legacy save may still have only the actual selected armor.
        auto slot=outfitPlanner28::Identify(data,item);
        if(slot.part==part)source=slot.selection;
        if(!source && item->GetName() && *item->GetName())return String(item->GetName());
    }
    if(part==3 && !outfitPlanner28::ResolveHornSource(j.q,source) && item && item->GetName() && *item->GetName())
        return String(item->GetName());
    if(!source && hasSource)return String("$PSQ_PartSwitchOff");
    if(!source)source=j.integer("SuccubusOutfitSelection");
    if(outfitPlanner28::MissingPart42(source,part))return String("$PSQ_PartSwitchOff");
    if(part==3 && source>8 && source!=100 && !j.flag("OptionalHornCatalogReady") && item && item->GetName() && *item->GetName())
        return String(item->GetName());
    return catalog38::PartName(nullptr,j.quest,part,source);
}

String hair(Job& j) {
    constexpr std::array names{"BDOR Sharvis","BDOR Rosally","BDOR Paramella","BDOR Tumerlin A"};
    const int choice=j.integer("SuccubusHairSelection");
    if(choice<1||choice>int(names.size()))return String("$PSQ_TransformHairOff");
    const char* name=names[choice-1];
    if(ResolveHairChoice(nullptr,choice))return String(name);
    return String(std::format("{}（缺少BDOR插件或对应发型）",name));
}

bool Transform(Tag*,int id,RE::TESQuest* quest,String skin,bool skinAPI,bool hide,String awu,String eyeLabel) {
    const auto start=Clock::now();
    Job j;
    if(!snapshot50::job(j,quest,id))return false;
    auto requested=start;
    edit(id,[&](Result& r){requested=r.drawRequested;});
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data)return false;
    try{
        std::array<String,10> labels;
        labels[0]=body(j);labels[1]=skin;labels[2]=eyes(j,eyeLabel);labels[3]=wings(j,*data,awu);
        auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
        for(int part=0;part<5;++part)labels[4+part]=outfit(j,*data,sources,part);
        labels[9]=hair(j);
        const int continuous=runtime34::StoredMode(j,"ContinuousAbilityMode",false);
        int buff=j.integer("HenshinBuffMode");
        if(buff<0||buff>2)buff=j.flag("HenshinBuff")?2:0;
        const std::array<int,6> modes{skinAPI,IsReady(nullptr),hide,
            continuous==1||(continuous==2 && j.flag("EnableSuccubusSpellBooster")),continuous!=2,buff};
        const int rank=runtime34::Rank(j);
        constexpr std::array keys{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"};
        std::array<float,6> amounts{};
        for(size_t i=0;i<keys.size();++i)
            amounts[i]=buff==1?float(std::clamp(rank,1,10)*10):buff==2?(std::max)(0.f,j.field(keys[i]).GetFloat()):0.f;
        amounts[4]=buff==1?50.f:buff==2?j.field("SuccubusArmorMagnitude").GetFloat():0.f;
        amounts[5]=float(std::clamp(rank,0,10))*(std::max)(0.f,amounts[4]);
        snapshot50::Page p;
#include "PanelTransformRows50.inc"
        bool published=p.publish(id);
        if(published)SKSE::log::info("[PSQ-PERF] panel51 ticket={} tab=1 route=saved-settings dispatchAndProviderMs={:.2f} nativeRowsMs={:.2f}",
            id,std::chrono::duration<double,std::milli>(start-requested).count(),
            std::chrono::duration<double,std::milli>(Clock::now()-start).count());
        return published;
    }catch(const std::exception& e){
        SKSE::log::warn("PSQ panel51 transformation read fallback ticket={} cause={}",id,e.what());
        return false;
    }
}
}
