int CommitNonlethal048(Tag*,RE::TESQuest* quest,std::vector<RE::Actor*> people,std::vector<float> health,
                        std::vector<float> stamina,int first,int stop,int tid,int epoch,int generation,RE::TESFaction* faction){
    if(!quest||tid<0||first<0||stop<first||static_cast<size_t>(stop)>people.size()||
       health.size()!=people.size()||stamina.size()!=people.size())return first;
    auto* vm=RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* policy=vm?vm->GetObjectHandlePolicy():nullptr;
    RE::BSTSmartPointer<RE::BSScript::Object> obj;
    if(!policy||!vm->FindBoundObject(policy->GetHandleForObject(quest->GetFormType(),quest),"PlayerSuccubusQuestScript",obj)||!obj)return first;
    auto matches=[&](const char* name,int expected){
        auto* f=obj->GetVariable(name);
        RE::BSScript::Variable value;
        return f && vm->GetVariableValue(obj,static_cast<uint32_t>(f-obj->variables),value) && value.IsInt() && value.GetSInt()==expected;
    };
    for(int i=first;i<stop;++i){
        if(!matches("PPlusThreadID",tid)||!matches("PSQSexSceneEpoch",epoch)||!matches("FastModeCallbackGeneration",generation))return i;
        auto* actor=people[i];
        if(actor && !actor->IsDeleted() && faction)actor->RemoveFromFaction(faction);
        if(!MemberState(nullptr,actor)||actor==RE::PlayerCharacter::GetSingleton())continue;
        auto* av=actor->AsActorValueOwner();
        if(!av)continue;
        struct Values {
            RE::ActorValueOwner* av;
            float health() {return av->GetActorValue(RE::ActorValue::kHealth);}
            void damageHealth(float amount){av->DamageActorValue(RE::ActorValue::kHealth,amount);}
            void damageStamina(float amount){av->DamageActorValue(RE::ActorValue::kStamina,amount);}
        } values{av};
        psq::end_settlement::nonlethal(values,health[i],stamina[i]);
    }
    return stop;
}
