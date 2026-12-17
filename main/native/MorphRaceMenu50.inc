// Included at file scope, inside the PSQAppearance implementation namespace.
// Query only the documented v4/v5 prefix shared with BCNG API4. No addresses,
// detours, private transform vtables or external DLL linkage.
namespace morphRace50 {
using Ref=RE::TESObjectREFR;
struct Plugin {
    virtual ~Plugin()=default;
    virtual std::uint32_t GetVersion()=0;
    virtual void Revert()=0;
};
struct ExchangeMap {
    virtual Plugin* QueryInterface(const char*)=0;
    virtual bool AddInterface(const char*,Plugin*)=0;
    virtual Plugin* RemoveInterface(const char*)=0;
};
struct Body:Plugin{
    struct Keys {virtual void Visit(const char*,float)=0;};
    struct Values {virtual void Visit(Ref*,const char*,const char*,float)=0;};
    struct Names {virtual void Visit(Ref*,const char*)=0;};
    virtual void SetMorph(Ref*,const char*,const char*,float)=0;
    virtual float GetMorph(Ref*,const char*,const char*)=0;
    virtual void ClearMorph(Ref*,const char*,const char*)=0;
    virtual float GetBodyMorphs(Ref*,const char*)=0;
    virtual void ClearBodyMorphNames(Ref*,const char*)=0;
    virtual void VisitMorphs(Ref*,Names&)=0;
    virtual void VisitKeys(Ref*,const char*,Keys&)=0;
    virtual void VisitMorphValues(Ref*,Values&)=0;
    virtual void ClearMorphs(Ref*)=0;
    virtual void ApplyVertexDiff(Ref*,RE::NiAVObject*,bool)=0;
    virtual void ApplyBodyMorphs(Ref*,bool)=0;
    virtual void UpdateModelWeight(Ref*,bool)=0;
    // Reserved only. The size parameter of this slot changed within v4.
    virtual void ReservedCacheLimit()=0;
    virtual bool HasMorphs(Ref*)=0;
    virtual std::uint32_t EvaluateBodyMorphs(Ref*)=0;
    virtual bool HasBodyMorph(Ref*,const char*,const char*)=0;
    virtual bool HasBodyMorphName(Ref*,const char*)=0;
    virtual bool HasBodyMorphKey(Ref*,const char*)=0;
    virtual void ClearBodyMorphKeys(Ref*,const char*)=0;
};
struct Capture final:Body::Values {
    psq::morph50::Snapshot snapshot;
    void Visit(Ref*,const char* name,const char* key,float value) override {
        snapshot.accept(name,key,value);
    }
};
static Body* api{};
static void connect(){
    if(api)return;
    const auto* messaging=SKSE::GetMessagingInterface();
    struct Exchange { ExchangeMap* map{}; } message;
    constexpr std::uint32_t exchange=0x9E3779B9;
    unsigned version=0;
    if(messaging && messaging->Dispatch(exchange,&message,sizeof(message),"skee")&&message.map){
        appearance22::inkNative::connect(message.map->QueryInterface("Override"));
        auto* requested=message.map->QueryInterface("BodyMorph");
        if(requested)version=requested->GetVersion();
        if(version==4||version==5)api=static_cast<Body*>(requested);
    }
    SKSE::log::info("[PSQ-MORPH] v0.5 build=B04 bodyMorph={} bridge={} synchronous={} persistentKeys=0",
        version,external33::BodyCandidate(nullptr),api!=nullptr);
}
}
