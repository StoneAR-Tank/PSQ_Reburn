// Inside appearance22. Keep no SKEE pointers to variants or meshes between calls.
namespace inkNative {
using namespace psq::ink_abi;
using V1=IOverrideInterfaceV1;
using V2=IOverrideInterfaceV2;
using Raw=LegacyOverrideVariant;
static V1* legacy{};
static V2* modern{};
void connect(void* raw){
    auto* base=static_cast<IPluginInterface*>(raw);
    if(!base)return;
    auto version=base->GetVersion();
    if(version==1 && REL::Module::get().version()==REL::Version(1,5,97,0))legacy=static_cast<V1*>(base);
    if(version==2)modern=static_cast<V2*>(base);
    SKSE::log::info("[PSQ-TATTOO] Override v{} native={}",version,legacy||modern);
}
struct Data : V2::GetVariant,V2::SetVariant {
    Type kind=Type::None;
    int color{};float amount{};std::string path;
    Type GetType() override{return kind;}
    int Int() override{return color;}
    float Float() override{return amount;}
    const char* String() override{return path.c_str();}
    void Int(int i) override{kind=Type::Int;color=i;}
    void Float(float f) override{kind=Type::Float;amount=f;}
    void String(const char* p) override{if(p){kind=Type::String;path=p;}}
    void Bool(bool) override{}
    void TextureSet(const RE::BGSTextureSet*) override{}
    bool matches(const Data& x) const{
        if(kind!=x.kind)return false;
        if(kind==Type::String)return psq::tattoo::sameTexture(path,x.path);
        if(kind==Type::Int)return color==x.color;
        return kind==Type::Float && std::abs(amount-x.amount)<0.00001f;
    }
};
struct Entry {
    float energy{};
    bool female{};
    std::string node;
    std::array<Data,5> before{},expected{};
    std::array<bool,5> present{};
    Entry(bool f,std::string n):female(f),node(std::move(n)){
        before[0].String(psq::tattoo::configuredBlank().c_str());
        before[1].Int(-1);before[2].Float(0);before[3].Int(0);before[4].Float(0);
    }
};
static std::mutex mutex;
static std::map<std::string,Entry> leases;
struct Access {
    RE::PlayerCharacter* actor;
    const Entry& e;
    RE::BSFixedString name;
    bool hasSet(){
        if(legacy)return legacy->GetNodeOverride(actor,e.female,name,6,255)!=nullptr;
        return modern->HasNodeOverride(actor,e.female,name.c_str(),6,255);
    }
    Data read(unsigned i,bool live=false){
        auto [k,x,_]=attributes[i];auto index=static_cast<uint8_t>(x);
        Data d;
        if(legacy){
            Raw temp;temp.key=k;temp.index=static_cast<int8_t>(x);
            if(live)legacy->GetNodeProperty(actor,false,name,&temp);
            auto* r=live?&temp:legacy->GetNodeOverride(actor,e.female,name,k,index);
            if(!r)return d;
            if(r->type==Raw::kTypeString && r->string)d.String(r->string->c_str());
            if(r->type==Raw::kTypeInt)d.Int(r->data.i);
            if(r->type==Raw::kTypeFloat)d.Float(r->data.f);
        }else if(!(live?modern->GetNodeProperty(actor,false,name.c_str(),k,index,d):
                         modern->GetNodeOverride(actor,e.female,name.c_str(),k,index,d)))return {};
        return d;
    }
    void restore(unsigned i){
        auto [k,x,t]=attributes[i];auto index=static_cast<uint8_t>(x);
        Data d=e.before[i];
        if(legacy){
            Raw v=t==Kind::texture?Raw::String(k,index,d.path):
                t==Kind::color?Raw::Int(k,index,d.color):Raw::Float(k,index,d.amount);
            legacy->SetNodeProperty(actor,name,&v,true);
            bool persist=e.present[i];
            if(persist && !i){
                // V1 must intern strings in RaceMenu before serialization.
                Raw intern;intern.key=k;intern.index=0;
                legacy->GetNodeProperty(actor,false,name,&intern);
                persist=intern.type==Raw::kTypeString && intern.string &&
                   psq::tattoo::sameTexture(intern.string->c_str(),d.path);
                if(persist)v=std::move(intern);
            }
            if(persist)legacy->AddNodeOverride(actor,e.female,name,v);
            else legacy->RemoveNodeOverride(actor,e.female,name,k,index);
        }else{
            if(e.present[i])modern->AddNodeOverride(actor,e.female,name.c_str(),k,index,d);
            else modern->RemoveNodeOverride(actor,e.female,name.c_str(),k,index);
            modern->SetNodeProperty(actor,false,name.c_str(),k,index,d,true);
        }
    }
};
template<class A> bool detach(A& a,const Entry& e){
    if(a.hasSet() || !psq::tattoo::availableTexture(e.before[0].path,psq::tattoo::configuredBlank()))return false;
    auto live=a.read(0,true);
    if(!live.matches(e.expected[0]) && !(live.kind==Data::Type::String &&
        psq::tattoo::availableTexture(live.path,psq::tattoo::configuredBlank())))return false;
    for(unsigned i=0;i<5;++i)if(!a.read(i).matches(e.expected[i]))return false;
    for(unsigned i=5;i--;){
        if(!a.read(0).matches(e.expected[0]))return false;
        a.restore(i);
    }
    return !a.read(0).matches(e.expected[0]);
}
void suspend(){
    std::map<std::string,Entry> owned;
    {std::scoped_lock g(mutex);owned.swap(leases);}
    auto* p=RE::PlayerCharacter::GetSingleton();
    auto* base=p?p->GetActorBase():nullptr;
    unsigned removed=0;
    if((modern||legacy)&&base)for(auto& [_,e]:owned){
        if((static_cast<int>(base->GetSex())==1)!=e.female)continue;
        Access a{p,e,RE::BSFixedString(e.node)};
        removed+=detach(a,e);
    }
    SKSE::log::info("[PSQ-TATTOO] RaceMenu native released={} receipts={}",removed,owned.size());
}
}
