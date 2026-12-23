// Synchronous only. A new private Papyrus invocation owns all locals and all
// latent/provider calls. Native decisions never keep a frame pointer on return.
namespace gameplay44 {
using Frame=RE::BSScript::StackFrame;
using Value=RE::BSScript::Variable;
struct ResumeInVM {};
struct Context {
    const Frame& frame;
    const unsigned page;
    int pc;
    bool pure;
    unsigned backwards{};
    // Validate a local's linker index once per synchronous invocation. Never
    // reuse a slot, page or object from an earlier call or a saved game.
    std::array<Value*,128> slots{};
    bool validLocal(int index,const char* name) const {
        if(static_cast<unsigned>(index)>=frame.owningFunction->GetStackFrameSize())return false;
        RE::BSFixedString actual;
        return frame.owningFunction->GetVarNameForStackIndex(index,actual) && actual==RE::BSFixedString(name);
    }
    Value& local(int index,const char* name) {
        if(static_cast<unsigned>(index)<slots.size() && slots[index])return *slots[index];
        if(!validLocal(index,name))throw ResumeInVM{};
        auto& value=frame.GetStackFrameVariable(index,page);
        if(static_cast<unsigned>(index)<slots.size())slots[index]=&value;
        return value;
    }
    Value& field(const char* name) const {
        if(!frame.self.IsObject())throw ResumeInVM{};
        auto obj=frame.self.GetObject();
        auto* v=obj?obj->GetVariable(name):nullptr;
        if(!v)throw ResumeInVM{};
        return *v;
    }
};
int I(const Value& v){if(!v.IsInt())throw ResumeInVM{};return v.GetSInt();}
bool B(const Value& v){if(!v.IsBool())throw ResumeInVM{};return v.GetBool();}
float F(const Value& v){if(!v.IsFloat())throw ResumeInVM{};return v.GetFloat();}
RE::BSFixedString S(const Value& v){if(!v.IsString())throw ResumeInVM{};return RE::BSFixedString(v.GetString());}
RE::BSFixedString Join(RE::BSFixedString a,RE::BSFixedString b){
    return RE::BSFixedString(std::string(a.c_str())+b.c_str());
}
template<class T>T* Object(const Value& v){
    if(!v.IsObject() || !v.GetObject())throw ResumeInVM{};
    auto* ref=v.Unpack<T*>();if(!ref)throw ResumeInVM{};
    return ref;
}
RE::TESForm* Form(const Value& v){
    if(v.IsNoneObject() || (v.IsObject() && !v.GetObject()))return nullptr;
    return Object<RE::TESForm>(v);
}
ScriptObject QuestScript(const Value& v){
    auto obj=v.IsObject()?v.GetObject():nullptr;
    if(!obj || !obj->GetTypeInfo() || RE::BSFixedString(obj->GetTypeInfo()->GetName())!=RE::BSFixedString("playersuccubusquestscript"))
        throw ResumeInVM{};
    return obj;
}
Value& QuestProperty(const Value& receiver,const char* name,const char* backing){
    auto obj=QuestScript(receiver);
    auto* value=obj->GetVariable(backing);
    if(!value || obj->GetProperty(name)!=value)throw ResumeInVM{};
    return *value;
}
void CopyObject(Value& dest,const Value& src){
    if(!dest.IsObject() || dest.GetType()!=src.GetType())throw ResumeInVM{};
    dest=src;
}
bool Owner(const Value& receiver,int owner,bool busy){
    appearance22::Job j;
    j.q=QuestScript(receiver);
    j.quest=Object<RE::TESQuest>(receiver);
    return runtime34::OwnerCurrent(j,owner,busy);
}
RE::TESObjectARMO* Armor(const Value& v){
    auto* form=Form(v);auto* armor=form?form->As<RE::TESObjectARMO>():nullptr;
    if(!armor)throw ResumeInVM{};
    return armor;
}
int ArmorRead(RE::Actor* actor,const Value& item,bool worn){
    const auto state=ReadArmorState(nullptr,actor,Armor(item));
    if(state.size()!=2)throw ResumeInVM{};
    return state[worn?1:0];
}
void Wear(RE::Actor* actor,const Value& item,bool equip){
    auto* armor=Armor(item);
    const auto state=ReadArmorState(nullptr,actor,armor);
    auto* manager=RE::ActorEquipManager::GetSingleton();
    // The native path handles a single unambiguous instance. Multiple copies
    // and absent items use the old engine call before any mutation.
    if(!manager || state.size()!=2 || state[0]!=1)throw ResumeInVM{};
    RE::ExtraDataList* instance=nullptr;
    if(auto* changes=actor->GetInventoryChanges(true);changes && changes->entryList){
        for(auto* entry:*changes->entryList){
            if(!entry || entry->object!=armor || !entry->extraLists)continue;
            for(auto* list:*entry->extraLists){
                if(!list)continue;
                if(instance || list->GetCount()!=1)throw ResumeInVM{};
                instance=list;
            }
        }
    }
    if(state[1] && !instance)throw ResumeInVM{};
    if(equip)manager->EquipObject(actor,armor,instance,1,nullptr,false,false,false,true);
    else manager->UnequipObject(actor,armor,instance,1,nullptr,false,false,false,true);
}
auto Array(const Value& v){
    if(!v.IsArray() || !v.GetArray())throw ResumeInVM{};
    return v.GetArray();
}
Value& Element(const Value& v,int index){
    auto arr=Array(v);
    if(static_cast<unsigned>(index)>=arr->size())throw ResumeInVM{};
    return (*arr)[index];
}
float ActorValue(RE::Actor* actor,RE::BSFixedString name,bool base){
    auto id=RE::ActorValueList::LookupActorValueByName(name.c_str());
    if(id==RE::ActorValue::kNone)throw ResumeInVM{};
    auto* av=actor->AsActorValueOwner();
    return base?av->GetBaseActorValue(id):av->GetActorValue(id);
}
void write(Value& v,int x){if(!v.IsInt())throw ResumeInVM{};v.SetSInt(x);}
void write(Value& v,float x){if(!v.IsFloat())throw ResumeInVM{};v.SetFloat(x);}
void write(Value& v,bool x){if(!v.IsBool())throw ResumeInVM{};v.SetBool(x);}
void write(Value& v,RE::BSFixedString x){if(!v.IsString())throw ResumeInVM{};v.SetString(x);}
#include "PolicyBodies44.inc"
template<bool Pure>
int Advance(RE::StaticFunctionTag*,int id,int pc,int signature){
    if(pc<0 || pc>65535)return -1;
    if(static_cast<unsigned>(id)>=std::size(methods))return -1-pc;
    const auto& m=methods[id];
    if(signature!=m.signature)return -1-pc;
    const auto* frame=transformCaller::activeFrame ? transformCaller::activeFrame->previousFrame : nullptr;
    // Alternate providers, removed effects or differently linked scripts can
    // always continue at their original instruction, including after a load.
    static std::array<std::atomic<unsigned>,std::size(methods)> trace{};
    const auto report=[&](unsigned bit,int at){
        if(!(trace[id].fetch_or(bit,std::memory_order_relaxed)&bit))
            SKSE::log::info("[PSQ-PERF] gameplay.route44 script={} method={} route={} pc={}",m.script,m.helper,bit==1?"native":bit==2?"frame-fallback":"operand-fallback",at);
    };
    if(!frame || !frame->owningFunction || frame->owningFunction->GetIsNative() ||
       frame->owningFunction->GetName()!=RE::BSFixedString(m.helper) ||
       frame->owningFunction->GetObjectTypeName()!=RE::BSFixedString(m.script)){
        report(2,pc);return -1-pc;
    }
    Context c{*frame,frame->GetPageForFrame(),pc,Pure};
    try{auto next=m.run(c,pc);report(1,pc);return next;}
    catch(const ResumeInVM&){report(4,c.pc);return -1-c.pc;}
    catch(const std::exception& e){
        SKSE::log::warn("PSQ gameplay {} resumed in VM at {}: {}",m.helper,c.pc,e.what());
        return -1-c.pc;
    }
}
void Register(RE::BSScript::IVirtualMachine* vm){
    vm->BindNativeMethod(new transformCaller::Native<0,decltype(Advance<false>)>("Advance","PSQGameplay44",Advance<false>));
    vm->BindNativeMethod(new transformCaller::Native<0,decltype(Advance<true>)>("AdvancePure","PSQGameplay44",Advance<true>));
    vm->SetCallableFromTasklets("PSQGameplay44","AdvancePure",true);
}
}
