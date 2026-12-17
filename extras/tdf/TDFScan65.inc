namespace psqTdf65 {
using Tag=RE::StaticFunctionTag;
using Actor=RE::Actor;
using Faction=RE::TESFaction;
constexpr const char* plugin="TDF Enhanced Prostitution.esp";
constexpr int nActors=16;
enum Source { pah=1,hsh=2,dom=4,zaz=8,nff=16 };
enum Operation { addSlave=1,removeSlave,addTrainee,removeTrainee,addSlaver,addTrainer,removeSlaver,
    updateName,addHsh,removeHsh,addFollower,removeFollower };
std::vector<Actor*> Collect(Tag*, RE::TESQuest* quest) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data || !quest || quest!=data->LookupForm<RE::TESQuest>(0x99B,plugin)) return {};
    std::vector<Actor*> actors(nActors);
    for(int i=0;i<nActors;++i){
        auto ref=quest->GetAliasedRef(i).get();
        if(ref) actors[i]=ref->As<Actor>();
    }
    return actors;
}
std::vector<int> Decide(Tag*, std::vector<Actor*> actors,std::vector<Faction*> tags,int sources) {
    if(actors.size()!=nActors || tags.size()!=5) return {};
    auto* d=RE::TESDataHandler::GetSingleton();
    if(!d) return {};
    auto find=[&](int id,const char* file){return d->LookupForm<Faction>(id,file);};
    const char* domFile=d->LookupModByName("DiaryOfMine.esp")?"DiaryOfMine.esp":"DiaryOfMine.esm";
    auto* pahA=(sources&pah)?find(0x47DB,"paradise_halls.esm"):nullptr;
    auto* pahB=(sources&pah)?find(0x581B,"paradise_halls.esm"):nullptr;
    auto* home=(sources&hsh)?find(0x8972,"PAH_HomeSweetHome.esp"):nullptr;
    auto* domSlave=(sources&dom)?find(0x56C505,domFile):nullptr;
    auto* domLeader=(sources&dom)?find(0x1E368B,domFile):nullptr;
    auto* domTraining=(sources&dom)?find(0x2523E7,domFile):nullptr;
    auto* domHistory=(sources&dom)?find(0x73413C,domFile):nullptr;
    auto* bondage=(sources&zaz)?find(0x96AE,"ZaZAnimationPack.esm"):nullptr;
    auto* follower=(sources&nff)?find(0x16EB3,"nwsFollowerFramework.esp"):nullptr;
    auto* guard=(sources&nff)?find(0x750ED,"nwsFollowerFramework.esp"):nullptr;
    auto* imported=(sources&nff)?find(0x16EB1,"nwsFollowerFramework.esp"):nullptr;
    std::vector<int> result{1};
    std::unordered_set<RE::FormID> seen;
    for(int i=0;i<nActors;++i){
        auto* a=actors[i];
        if(!a || !seen.insert(a->GetFormID()).second)continue;
        auto member=[&](auto* f){return f && a->IsInFaction(f);};
        auto rank=[&](auto* f){return f?a->GetFactionRank(f,a==RE::PlayerCharacter::GetSingleton()):-1;};
        auto emit=[&](Operation op){result.push_back(i);result.push_back(op);};
        const bool homeMember=member(home);
        bool isSlave=member(pahA)||member(pahB)||homeMember;
        bool isTrainee=false;
        int isSlaver=0;
        if(!isSlave && (domSlave || domLeader || domTraining)){
            const auto slaveRank=rank(domSlave);
            const bool leader=member(domLeader);
            if(member(domSlave) && !leader && slaveRank!=2)isSlave=true;
            else if(leader)isSlaver=1;
            else if(slaveRank==2)isSlaver=2;
            isTrainee=member(domTraining);
        }
        if(!isSlave)isSlave=member(bondage);
        if((pahA || pahB || home || domSlave || bondage) && tags[0] && isSlave!=member(tags[0]))
            emit(isSlave?addSlave:removeSlave);
        bool taggedTrainee=member(tags[1]);
        if(domTraining && tags[1] && isTrainee!=taggedTrainee){
            emit(isTrainee?addTrainee:removeTrainee);taggedTrainee=isTrainee;
        }
        bool taggedSlaver=member(tags[2]);
        if((domSlave || domLeader) && tags[2] && (isSlaver>0)!=taggedSlaver){
            emit(isSlaver==2?addTrainer:isSlaver==1?addSlaver:removeSlaver);
            taggedSlaver=isSlaver>0;
        }
        if((member(domSlave)||member(domTraining)||member(domHistory)||member(domLeader)) && psqTdf66::NameNeedsWrite(a)) emit(updateName);
        bool taggedHome=member(tags[3]);
        if(home && tags[3]){
            if(homeMember && !taggedSlaver && !taggedHome){emit(addHsh);taggedHome=true;}
            else if(!homeMember && taggedSlaver && taggedHome){emit(removeHsh);taggedHome=false;}
        }
        if((follower||guard||imported) && tags[4]){
            const bool isFollower=rank(follower)>=0||rank(guard)>=0||rank(imported)>=0;
            const bool taggedFollower=rank(tags[4])>=0;
            if(isFollower && !taggedFollower){
                emit(addFollower);
                if(taggedHome)emit(removeHsh);
                if(taggedTrainee)emit(removeTrainee);
            }else if(!isFollower && taggedFollower)emit(removeFollower);
        }
    }
    return result;
}
void Bind(RE::BSScript::IVirtualMachine* vm){
    vm->RegisterFunction("Collect","PSQTDFCompat039",Collect);
    vm->RegisterFunction("Decide","PSQTDFCompat039",Decide);
}
}
