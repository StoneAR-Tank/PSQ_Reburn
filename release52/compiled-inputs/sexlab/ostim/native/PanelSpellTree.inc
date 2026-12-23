#include "PanelSpellTree.h"
namespace panelSpells {
using psq::localization::Display;
using spellpanel::Status;
using Skill = RE::PlayerCharacter::PlayerSkills::Data::Skills;
constexpr std::array schoolSkills{Skill::kDestruction, Skill::kIllusion, Skill::kAlteration, Skill::kRestoration};

float SchoolLevel(RE::PlayerCharacter* player, int school){
    auto* skills = player ? player->GetInfoRuntimeData().skills : nullptr;
    if(!skills || !skills->data || school<0 || school>=int(schoolSkills.size()))return std::numeric_limits<float>::quiet_NaN();
    return skills->data->skills[schoolSkills[school]].level;
}
RE::SpellItem* Resolve(runtime34::Job& job,int i){
    if(i<0 || i>=int(std::size(spellpanel::spells)))return nullptr;
    if(i!=spellpanel::roseStorm)return job.prop<RE::SpellItem>(spellpanel::spells[i].property);
    auto* data=RE::TESDataHandler::GetSingleton();
    return data?data->LookupForm<RE::SpellItem>(0xb700,"PSQ PlayerSuccubusQuest.esm"):nullptr;
}

spellpanel::Nodes Read(RE::FormID owner,int school){
    spellpanel::Nodes out{};
    runtime34::Job job;
    job.quest=RE::TESForm::LookupByID<RE::TESQuest>(owner);
    job.q=job.quest?GameplayQuest(job.quest):nullptr;
    auto* player=RE::PlayerCharacter::GetSingleton();
    if(!job.q || !player)return out;
    try{
        const bool enabled=runtime34::Succubus(job) && !job.flag("UninstallPrepared") && !job.flag("UninstallCleanupBusy");
        const int rank=runtime34::Rank(job);
        const float skill=SchoolLevel(player,school);
        const float energy=runtime34::Global(job,"SuccubusEnergy");
        for(int i=0;i<int(out.size());++i){
            const auto& spec=spellpanel::spells[i];
            if(spec.school!=school)continue;
            RE::SpellItem* spell=nullptr;
            try{spell=Resolve(job,i);}
            catch(const std::exception& e){SKSE::log::debug("PSQ spell tree skip {}: {}",spec.property,e.what());continue;}
            if(!spell)continue;
            auto& node=out[i];
            if(const auto* name=spell->GetName())node.name=name;
            for(std::string_view prefix:{"魅魔之术：","魅魔之术:","魅魔之術：","魅魔之術:","魅魔·","Succubus Art: ","サキュバスの術：","서큐버스의 마법: "})
                if(node.name.starts_with(prefix)){node.name.erase(0,prefix.size());break;}
            if(node.name.empty())node.name=spec.property;
            node.rank=rank;node.skill=skill;node.energy=energy;
            node.condition=player->HasSpell(spell)?Status::known:!enabled || !std::isfinite(skill) || !std::isfinite(energy)?Status::unavailable:
                rank<spec.rank?Status::rank:!(skill>=spec.skill)?Status::skill:
                !(energy>=spec.cost)?Status::energy:Status::ready;
        }
    }catch(const std::exception& e){SKSE::log::warn("PSQ spell tree: {}",e.what());}
    return out;
}

void Deliver(const std::shared_ptr<Snapshot>& view,int result){
    std::scoped_lock guard(mutex);
    if(current!=view)return;
    if(view->learningIndex>=0 && view->learningIndex<int(std::size(spellpanel::spells)))
        SKSE::log::info("[PSQ-LEARN] spell={} result={}",spellpanel::spells[view->learningIndex].property,result);
    view->learning=false;
    view->learningChanged=true;
    view->learningResult=result;
}

class Receipt final:public RE::BSScript::IStackCallbackFunctor {
    std::shared_ptr<Snapshot> view;
    RE::BSTSmartPointer<RE::BSScript::Object> object;
public:
    explicit Receipt(const std::shared_ptr<Snapshot>& v):view(v){}
    void SetObject(const RE::BSTSmartPointer<RE::BSScript::Object>& o)override{object=o;}
    void operator()(RE::BSScript::Variable value)override{
        const int result=value.IsInt()?value.GetSInt():-1;
        if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([view=view,result]{Deliver(view,result);});
        else Deliver(view,result);
    }
};

bool Learn(const std::shared_ptr<Snapshot>& view,int index){
    auto* tasks=SKSE::GetTaskInterface();
    if(!view || !tasks || index<0 || index>=int(std::size(spellpanel::spells)))return false;
    {
        std::scoped_lock guard(mutex);
        if(current!=view || view->learning || view->purchase)return false;
        view->learning=true;
        view->learningIndex=index;
        view->learningResult=0;
    }
    tasks->AddTask([view,index]{
        {std::scoped_lock guard(mutex);if(current!=view)return;}
        runtime34::Job job;
        job.quest=RE::TESForm::LookupByID<RE::TESQuest>(view->owner);
        job.q=job.quest?GameplayQuest(job.quest):nullptr;
        auto* vm=transform47::VM::GetSingleton();
        if(vm && job.q)try{
            const auto& spec=spellpanel::spells[index];
            auto* spell=Resolve(job,index);
            if(spell){
                const float skill=SchoolLevel(RE::PlayerCharacter::GetSingleton(),spec.school);
                SKSE::log::info("[PSQ-LEARN] request spell={} school={} base={} required={}",spec.property,spellpanel::schoolKeys[spec.school],skill,spec.skill);
                if(!std::isfinite(skill) || !(skill>=spec.skill)){Deliver(view,-4);return;}
                transform47::Link callback{new Receipt(view)};
                if(vm->DispatchStaticCall("PSQSpellLearning66","Learn",RE::MakeFunctionArguments(
                    std::move(job.quest),std::move(spell),int(spec.rank),float(spec.cost),float(spec.skill),
                    RE::BSFixedString(spellpanel::schoolKeys[spec.school]),job.integer("PSQLoadEpoch")),callback))return;
            }
        }catch(const std::exception& e){SKSE::log::warn("PSQ spell grant: {}",e.what());}
        Deliver(view,-1);
    });
    return true;
}
}
