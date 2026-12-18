namespace runtime34 {
using Job = appearance22::Job;
using Tag = RE::StaticFunctionTag;
using String = RE::BSFixedString;
using Quest = RE::TESQuest;
using Spell = RE::SpellItem;

// The VM still owns the saved variables. Retrieve the bound script once per call.
template<auto Function> struct Bind;
template<class R, class... Args, R(*Function)(Job&,Args...)>
struct Bind<Function> {
    static R Call(Tag*,Quest* quest,Args... args) {
        Job j;
        j.quest=quest;
        j.q=GameplayQuest(quest);
        if (j.q) {
            try { return Function(j,args...); }
            catch (const std::exception& e) { SKSE::log::warn("PSQ API 34 quest field: {}",e.what()); }
        }
        return R{};
    }
};
float Global(Job& j,const char* name) {
    auto* g=j.prop<RE::TESGlobal>(name);
    return g ? g->value : 0.f;
}
int Rank(Job& j) { return int(Global(j,"SuccubusRank")); }
bool Succubus(Job& j) { return int(Global(j,"PlayerIsSuccubus"))==1; }
int ContinuousRank(Job& j) {return std::clamp(Rank(j),1,10);}
bool StorageUnlocked(Job& j) {return Succubus(j) && Rank(j)>=3;}
float RankScale(Job& j) {return psq::rules::SatiationScale(Rank(j));}
float AutoDigestion(Job& j) {return DigestionRate(nullptr,Rank(j),j.field("CumInflationIncrement").GetFloat());}
float RankSpeed(Job& j,bool active) {
    return j.flag("EnableRankSpeedBonus") && Succubus(j) ? psq::rules::RankSpeed(Rank(j),active) : 0.f;
}
float TotalSpeed(Job& j) {return RankSpeed(j,j.flag("IsHenshined"));}
float RankShout(Job& j) {
    return j.flag("EnableRankShoutCooldownBonus") && Succubus(j) ? psq::rules::ShoutReduction(Rank(j)) : 0.f;
}
int RankMagic(Job& j) {
    return j.flag("EnableRankMagicCostReduction") && !j.flag("UninstallPrepared") &&
        !j.flag("UninstallCleanupBusy") && Succubus(j) ? psq::rules::MagicReduction(Rank(j),j.flag("IsHenshined")) : 0;
}
float EnergyRatio(Job& j) {
    float cap=j.field("MaxEnergy").GetFloat();
    return cap<=0.f ? 0.f : std::clamp(Global(j,"SuccubusEnergy")/cap,0.f,1.f);
}
int StoredMode(Job& j,const char* name,bool repair) {
    auto& field=j.field(name);
    int mode=field.GetSInt();
    if (mode>=0 && mode<=2) return mode;
    if (repair) field.SetSInt(1);
    return 1;
}
int DigestionMode(Job& j) {return StoredMode(j,"DigestionMode",false);}
int ContinuousMode(Job& j) {auto& mode=j.field("ContinuousAbilityMode"); mode.SetSInt(1); return 1;}
int AbilityMode(Job& j) {auto& mode=j.field("AbilityManagementMode"); if(mode.GetSInt()!=1) mode.SetSInt(1); return 1;}
int SatietyMode(Job& j) {return 1;}
int BuffMode(Job& j) {
    auto& mode=j.field("HenshinBuffMode");
    auto& buff=j.field("HenshinBuff");
    auto& armor=j.field("HenshinArmorRate");
    int value=mode.GetSInt();
    if (value<0 || value>2) {value=buff.GetBool()?2:0;mode.SetSInt(value);}
    buff.SetBool(value!=0);
    armor.SetBool(value!=0);
    return value;
}
float ArmorPerRank(Job& j) {
    int mode=BuffMode(j);
    return mode==1 ? 50.f : mode==2 ? j.field("SuccubusArmorMagnitude").GetFloat() : 0.f;
}
int GlowMode(Job& j) {
    auto& setting=j.field("TattooGlowMode");
    int mode=setting.GetSInt();
    if (mode>=0 && mode<=2) return mode;
    auto& custom=j.field("EnableCustomTattooGlow");
    auto& preserve=j.field("PreserveTattooGlowColor");
    mode=0;
    if (custom.GetBool()) mode=preserve.GetBool()?1:2;
    else if (j.flag("EnableBodyPaintGlowTintChangeSatiation") || j.flag("EnableBodyPaintGlowAlphaChangeSatiation")) {
        j.field("CustomTattooGlowColor").SetSInt(j.integer("BPGTintColorStart"));
        mode=2;
    }
    setting.SetSInt(mode);
    custom.SetBool(mode!=0);
    preserve.SetBool(mode==1);
    return mode;
}
bool OwnerCurrent(Job& j,int owner,bool busy) {
    if (owner!=j.integer("AppearanceOperationId") || (busy && !j.flag("AppearanceEditBusy"))) return false;
    auto* actor=j.prop<RE::Actor>("PlayerRef");
    auto* race=j.prop<RE::TESRace>("PlayerAppearanceRace");
    return !actor || !race || actor->GetRace()==race;
}
bool GearCurrent(Job& j,int owner,bool busy,int epoch) {
    return epoch==j.integer("PSQLoadEpoch") && OwnerCurrent(j,owner,busy);
}
bool PoolCurrent(Job& j,int epoch,int owner) {
    return j.flag("StatPoolEditBusy") && epoch==j.integer("StatPoolEditEpoch") &&
        (owner<0 || owner==j.integer("AppearanceOperationId"));
}
bool RefillCurrent(Job& j,int owner,bool busy) {
    auto* player=j.prop<RE::Actor>("PlayerRef");
    return player && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy") &&
        GearCurrent(j,owner,busy,j.integer("TransformEntryLoadEpoch")) && j.flag("IsHenshined") &&
        j.integer("AppearanceTransformDirection")==1 && j.flag("AppearanceSnapshotReady") &&
        !player->IsDead() && player->GetActorValue(RE::ActorValue::kHealth)>0.f;
}
bool SceneCurrent(Job& j,int tid,int serial,int epoch) {
    return tid>=0 && epoch==j.integer("PSQSexSceneEpoch") && serial==j.integer("FastModeSceneSerial") &&
        tid==j.integer("PPlusThreadID") && !j.flag("PPlusSceneClosed");
}
bool RacialUICurrent(Job& j,int load,int sync) {
    return load==j.integer("PSQLoadEpoch") && sync==j.integer("RacialUISyncEpoch");
}
Spell* DrainSpell(Job& j,int family,int rank) {
    if (family<0 || family>=3) return nullptr;
    auto field=std::format("{}{:02}",abilityFamilies34[family],std::clamp(rank,1,8));
    return j.prop<Spell>(field.c_str());
}
Spell* Ability(Job& j,int index) {
    if (index<0 || index>=15) return nullptr;
    return index<3 ? DrainSpell(j,index,Rank(j)) : j.prop<Spell>(otherAbilities34[index-3]);
}
bool AbilityEnabled(Job& j,int index) {
    if (index>=0 && index<3) return j.flag(abilitySwitches34[index]);
    auto* player=j.prop<RE::Actor>("PlayerRef");
    auto* spell=Ability(j,index);
    return player && spell && player->HasSpell(spell);
}
bool CaptureAbilities(Job& j) {
    if (!Succubus(j)) return true;
    auto& field=j.field("ManualManagedAbilities");
    auto& initialized=j.field("ManagedAbilitiesInitialized");
    std::array<bool,15> bits{};
    for(int i=0;i<15;++i) bits[i]=AbilityEnabled(j,i);
    // Keep existing array identity for active Papyrus stacks that hold the same array.
    auto a=outfitPlanner28::ArrayField(j.q,"ManualManagedAbilities");
    if (!a || a->size()!=bits.size()) {
        RE::BSScript::Variable packed;
        packed.Pack(std::vector<bool>(bits.size(),false));
        if (!packed.IsArray() || !packed.GetArray() || packed.GetArray()->size()!=bits.size()) return false;
        field=std::move(packed);
        a=field.GetArray();
    }
    for(size_t i=0;i<bits.size();++i) (*a)[i].SetBool(bits[i]);
    initialized.SetBool(true);
    return true;
}
#include "Ability34.inc"
#include "Flight34.inc"
#include "Providers34.inc"
#include "Catalog34.inc"
#include "Menu34.inc"
#include "Recovery34.inc"
#include "OutfitModels34.inc"
#include "Register34.inc"
} 

