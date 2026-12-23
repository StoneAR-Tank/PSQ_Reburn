#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include "atelier/core/CueSheet.h"
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "../../vendor/pugixml.hpp"

// PSQ 0.5 • draw-only interpolation. The Body Change receipt and the
// NiOverride ledger remain the only durable owners. No TESForm, handle,
// VM variable, save field or clock from a prior transformation lives here.
namespace psq::morph50 {
using namespace std::literals;

struct Window {
    float begin, end;
    float at(float seconds) const {
        if (!(seconds > begin)) return 0.f;
        if (seconds >= end) return 1.f;
        const float x = (seconds - begin) / (end - begin);
        const float u = x < .5f ? x : 1.f-x;
        const float v = u*u*u*(10.f+u*(-15.f+6.f*u));
        return x < .5f ? v : 1.f-v;
    }
};
struct Timing { Window shape, height; };
// Same authored seconds as the normal-speed studio clock. Local time
// starts at successful PlayIdle; the studio preroll is never imported.
constexpr Timing fromSheet(psq::ritual::Span s){return {{s.start,s.end},{s.start,s.end}};}
constexpr Timing enter=fromSheet(psq::ritual::sheet::transition);
constexpr Timing leave=fromSheet(psq::ritual::sheet::revert);
constexpr Timing timing(bool reverse) { return reverse ? leave : enter; }

constexpr float blend(float start, float finish, float t) {
    if(t<=0.f)return start;
    if(t>=1.f)return finish;
    return start+(finish-start)*t;
}
constexpr bool positive(float x) {return x>0.f && x<=(std::numeric_limits<float>::max)();}
constexpr unsigned char lower(unsigned char c) {return c>='A' && c<='Z' ? c+32 : c;}
struct Fold {
    using is_transparent=void;
    bool operator()(std::string_view l,std::string_view r) const {
        const auto n=(std::min)(l.size(),r.size());
        for (std::size_t i=0;i<n;++i) if (lower(l[i])!=lower(r[i])) return lower(l[i])<lower(r[i]);
        return l.size()<r.size();
    }
};
inline bool equal(std::string_view a,std::string_view b){return !Fold{}(a,b)&&!Fold{}(b,a);}
using Values=std::map<std::string,float,Fold>;
inline constexpr char providerKey[]="BodyChangeNGTemporary:PSQ Reburn";
inline constexpr char marker[]="BCNGTemporaryPreset:PSQ";
// Never stored across a frame. No existing controller owns this name.
inline constexpr char renderKey[]="PSQ Reburn:0.5:DrawSample";
inline constexpr char resetName[]="PSQ Reburn:0.5:ResetSample";
inline constexpr char probeName[]="PSQ Reburn:0.5:CheckMode";

// A non-empty BODYTRI string is not evidence that a garment can follow the
// body. Accept only mesh-relative paths, including the two common prefixes.
inline std::optional<std::string> triPath(std::string_view raw){
    if(raw.size()<5 || raw.size()>4096 || raw.find_first_of(":*?\"<>|")!=raw.npos ||
       !equal(raw.substr(raw.size()-4),".tri"))return {};
    std::string path(raw);
    for(auto& c:path){
        if(static_cast<unsigned char>(c)<32)return {};
        if(c=='\\')c='/';
    }
    std::string_view tail(path);
    if(equal(tail.substr(0,5),"data/")){
        tail.remove_prefix(5);
        if(!equal(tail.substr(0,7),"meshes/"))return {};
    }
    if(equal(tail.substr(0,7),"meshes/"))tail.remove_prefix(7);
    if(tail.size()<5)return {};
    for(auto rest=tail;!rest.empty();){
        const auto slash=rest.find('/');
        const auto item=rest.substr(0,slash);
        if(item.empty()||item.back()=='.'||item.back()==' '||equal(item,".tri"))return {};
        if(slash==rest.npos)break;
        rest.remove_prefix(slash+1);
    }
    return std::string("Data/meshes/").append(tail);
}

inline std::optional<float> authoredValue(std::string_view s){
    while(!s.empty()&&static_cast<unsigned char>(s.front())<=32)s.remove_prefix(1);
    while(!s.empty()&&static_cast<unsigned char>(s.back())<=32)s.remove_suffix(1);
    if(!s.empty()&&s.front()=='+'){
        s.remove_prefix(1);
        if(!s.empty()&&s.front()=='-')return {};
    }
    if(s.empty())return {};
    float value{};
    auto parsed=std::from_chars(s.data(),s.data()+s.size(),value);
    if(parsed.ec!=std::errc{}||parsed.ptr!=s.data()+s.size()||!std::isfinite(value))return {};
    return value/100.f;
}

// Read just the source file named by BCNG API4's persistent ID. Validate
// the path separately even for IDs already accepted by the save's catalog.
struct Selection {
    std::string file,name;
    static std::optional<Selection> parse(std::string_view id) {
        const auto sep=id.find('\x1f');
        if(sep==id.npos || !sep || sep+1==id.size() || id.size()>4096 ||
           id.find('\x1f',sep+1)!=id.npos || id.find('\0')!=id.npos) return {};
        std::string file(id.substr(0,sep));
        std::ranges::replace(file,'\\','/');
        if(file.front()=='/'||file.find_first_of(":*?\"<>|")!=file.npos ||
           file.size()<5 || !equal(std::string_view(file).substr(file.size()-4),".xml"))return {};
        for(std::size_t start=0;start<file.size();){
            auto stop=file.find('/',start);
            auto part=std::string_view(file).substr(start,stop-start);
            if(part.empty()||part=="."||part==".."||part.back()==' '||part.back()=='.')return {};
            if(stop==file.npos)break;
            start=stop+1;
        }
        return Selection{std::move(file),std::string(id.substr(sep+1))};
    }
};
inline bool inverted(std::string_view body,std::string_view slider) {
    // Body Change NG 1.3.8's UNP conversion. CBBE, 3BA and UBE use
    // authored values, including values outside the 0..100 UI interval.
    if(body.find("unp")==body.npos&&body.find("coco")==body.npos)return false;
    constexpr std::array names{"Breasts"sv,"BreastsSmall"sv,"NippleDistance"sv,"NippleSize"sv,
        "ButtCrack"sv,"Butt"sv,"ButtSmall"sv,"Legs"sv,"Arms"sv,"ShoulderWidth"sv};
    return std::ranges::find(names,slider)!=names.end();
}
inline std::optional<Values> readPreset(const std::filesystem::path& root,
    const Selection& selection,float weightPct,bool ube,Values* providerFinal=nullptr) {
    if(providerFinal)providerFinal->clear();
    if(!std::isfinite(weightPct) || weightPct<0 || weightPct>100)return {};
    const auto path=root/std::filesystem::path(std::u8string(
        reinterpret_cast<const char8_t*>(selection.file.data()),selection.file.size()));
    std::ifstream in(path,std::ios::binary|std::ios::ate);
    if(!in)return {};
    const auto size=in.tellg();
    if(size<=0||size>8*1024*1024)return {};
    std::vector<char> bytes(static_cast<std::size_t>(size));
    in.seekg(0);
    if(!in.read(bytes.data(),size))return {};
    pugi::xml_document doc;
    if(!doc.load_buffer_inplace(bytes.data(),bytes.size(),pugi::parse_default,pugi::encoding_auto))return {};
    for(auto node:doc.child("SliderPresets").children("Preset")){
        if(selection.name!=node.attribute("name").as_string())continue;
        std::string project=node.attribute("set").as_string();
        for(auto& b:project)b=static_cast<char>(lower(static_cast<unsigned char>(b)));
        // Authoring defaults and API4 handoff are distinct. Never infer presence from a float.
        struct Ends {std::array<std::optional<float>,2> authored{},provider{};};
        std::map<std::string,Ends,Fold> sliders;
        for(auto s:node.children()){
            if(!equal(s.name(),"SetSlider"))continue;
            std::string name=s.attribute("name").as_string();
            if(name.empty())continue;
            if(name.size()>512 || equal(std::string_view(name).substr(0,6),"PSQ50_") ||
                equal(name,marker) || equal(name,probeName) || equal(name,resetName))return {};
            const bool big=equal(s.attribute("size").as_string(),"big");
            const auto parsed=authoredValue(s.attribute("value").as_string());
            if(!parsed)return {};
            float v=*parsed;
            if(inverted(project,name))v=1.f-v;
            auto& pair=sliders[name];
            auto& endpoint=pair.authored[big?1:0];
            if(!endpoint.has_value())endpoint=v;
            // BCNG 1.3.8 AddSlider keeps the first nonzero endpoint, even for inverted sliders.
            auto& final=pair.provider[big?1:0];
            if(!final && v!=0.f)final=v;
        }
        if(sliders.empty()&&!ube)return {};
        Values values;
        // TESNPC weight 1 means 1%, not the upper endpoint.
        for(const auto& [name,ends]:sliders){
            const float missing=inverted(project,name)?1.f:0.f;
            const float low=ends.authored[0].value_or(missing),high=ends.authored[1].value_or(missing);
            float v=low+(high-low)*(weightPct/100.f);
            if(!std::isfinite(v))return {};
            values.emplace(name,v);
            if(providerFinal){
                const float a=ends.provider[0].value_or(0.f),b=ends.provider[1].value_or(0.f);
                const float end=a+(b-a)*(weightPct/100.f);
                if(!std::isfinite(end))return {};
                if(end!=v)providerFinal->emplace(name,end);
            }
        }
        return values;
    }
    return {};
}

// Game-thread, last successful selection only. Never cache a missing or malformed file.
inline std::optional<Values> cachedPreset(const std::filesystem::path& root,const Selection& s,float weight,bool ube,Values* providerFinal=nullptr){
    if(providerFinal)providerFinal->clear();
    auto path=root/std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(s.file.data()),s.file.size()));
    std::error_code ec;
    auto stamp=std::filesystem::last_write_time(path,ec);
    struct Record{std::filesystem::path path;std::string name;decltype(stamp) modified;std::uintmax_t size;float weight;bool ube;Values value,finals;};
    static thread_local std::optional<Record> cache;
    if(ec){cache.reset();return {};}
    const auto size=std::filesystem::file_size(path,ec);
    if(ec||!size||size>8*1024*1024){cache.reset();return {};}
    if(cache && cache->path==path && cache->name==s.name && cache->modified==stamp && cache->size==size &&
       cache->weight==weight && cache->ube==ube){
        if(providerFinal)*providerFinal=cache->finals;
        return cache->value;
    }
    cache.reset();
    Values finals;
    auto v=readPreset(root,s,weight,ube,&finals);
    if(v&&providerFinal)*providerFinal=finals;
    if(v && std::filesystem::last_write_time(path,ec)==stamp && !ec &&
       std::filesystem::file_size(path,ec)==size && !ec)
        cache=Record{path,s.name,stamp,size,weight,ube,*v,std::move(finals)};
    return v;
}
// BCNG API4 TemporaryBodyPreset::NormalBaseKey preserves these additive keys.
// Subtracting them as base layers produces a snap at provider handoff.
constexpr bool preservedLayer501(std::string_view name){
    return name=="RaceMenuMorphsBHUNP.esp" || name=="RaceMenuMorphsUUNP.esp" ||
        name=="OBodyNG" || name=="SLIF";
}
constexpr bool baseLayer(std::string_view name) {
    if(preservedLayer501(name))return false;
    constexpr std::array layers{"BodyChangeNG"sv,"BodyChangerNG"sv,
        "BodyChangeNGEditorBaseline"sv,"BodyChangeNGEditorOffset"sv,"OBody"sv,"OClothe"sv,
        "RaceMenuMorphsCBBE.esp"sv,"RaceMenuMorphsHIMBO.esp"sv,"UBE_RaceMenuMorphs.esp"sv};
    return std::ranges::find(layers,name)!=layers.end();
}
struct Snapshot {
    Values normal, temporary;
    bool preview{}, invalid{}, owned{};
    void accept(const char* slider,const char* key,float v){
        if(!slider||!*slider||!key)return;
        const std::string_view source(key);
        if(source=="BodyChangeNGPreview" || source=="BodyChangerNGPreview" || source==renderKey)
            preview=true;
        if(source==providerKey){
            owned=true;
            if(equal(slider,marker))return;
            if(!std::isfinite(v))invalid=true;
            temporary[slider]+=v;
        }else if(baseLayer(source)){
            if(!std::isfinite(v))invalid=true;
            normal[slider]+=v;
        }
    }
};
inline bool royalModel(const char* path){
    if(!path)return false;
    constexpr std::string_view stem="armor/aokili/shatteredroyalarmor/cuirass";
    auto value=std::string_view(path);
    auto matches=[](std::string_view v,std::string_view key){
        if(v.size()<key.size())return false;
        for(std::size_t n=0;n<key.size();++n)
            if((v[n]=='\\'?'/' : lower(v[n]))!=key[n])return false;
        return true;
    };
    if(matches(value,"meshes/"))value.remove_prefix(7);
    if(!matches(value,stem))return false;
    value.remove_prefix(stem.size());
    return equal(value,"_0.nif") || equal(value,"_1.nif");
}
inline unsigned royalPart(const char* name,unsigned vertices,unsigned triangles){
    if(!name)return 0;
    struct Def{std::string_view name;unsigned vertices,triangles;};
    constexpr Def expected[]={{"3BA1",17346,33576},{"Chains_32",2427,2808},
        {"Cuirass_32",12540,19354},{"Sleeves_32",3321,6400},{"Cuirass_Col",63,72}};
    for(unsigned i=0;i<std::size(expected);++i){
        const auto& d=expected[i];
        if(d.name==name&&vertices==d.vertices&&triangles==d.triangles)return 1u<<i;
    }
    return 0;
}
struct Channel {
    std::string name, baked;
    float delta;
    float bend{};
    float at(float t)const{return delta*t + bend*t*(1.f-t)*(1.f-t);}
};
struct Plan {
    std::vector<Channel> channels;
    float amplitude{};
    bool prepare(const Snapshot& from,const Values& desired,bool reverse,const Values& providerFinal={}){
        channels.clear();amplitude=0;
        if(from.invalid||from.preview||(reverse&&!from.owned))return false;
        Values delta;
        if(!reverse){
            delta=desired;
            for(const auto& [name,v]:from.normal)delta[name]-=v;
        }
        // Temporary is already a difference relative to the underlying
        // player. Undo the actual live difference on exit, never a guessed
        // preset, cached height, or a zeroed copy of every other mod.
        for(const auto& [name,v]:from.temporary)delta[name]-=v;
        for(const auto& [name,authored]:delta){
            float v=authored,bend=0;
            if(!reverse && !providerFinal.empty()){
                if(auto it=providerFinal.find(name);it!=providerFinal.end()){
                    v=it->second;
                    if(auto a=from.normal.find(name);a!=from.normal.end())v-=a->second;
                    if(auto a=from.temporary.find(name);a!=from.temporary.end())v-=a->second;
                    // Cubic Hermite, bounded initial slope. End at the exact provider value.
                    if(v!=0.f)bend=v*(std::clamp(authored/v,0.f,3.f)-1.f);
                }
            }
            if(!std::isfinite(authored)||!std::isfinite(v)||!std::isfinite(bend)){
                channels.clear();amplitude=0;return false;
            }
            if(v==0.f)continue;
            if(equal(std::string_view(name).substr(0,6),"PSQ50_")){channels.clear();amplitude=0;return false;}
            channels.push_back({name,"PSQ50_"+name,v,bend});
            amplitude=(std::max)(amplitude,std::abs(v));
        }
        return !channels.empty();
    }
};

// A measured render budget controls sampling, never the actor's clock or the
// endpoint. A new biped/armor is evaluated immediately at the current fraction.
struct Cadence {
    float previous=-1.f, written=-1.f;
    double cost{},peak{},total{};
    unsigned samples{},rebound{};
    bool due(float t,float time,bool attached,float amplitude)const{
        if(t<=0)return false;
        if(attached || (t==1.f&&previous!=1.f))return true;
        if(t<=previous || (t-(std::max)(0.f,previous))*amplitude<.00035f)return false;
        const double interval=std::clamp(cost*.003,1./90.,1./20.);
        return written<0 || time-written>=interval-.0003;
    }
    // Keep the center of the motion at full cadence. Only coalesce a tiny
    // change on the two slow tails when synchronous SKEE was expensive.
    // Compare every curved channel, not just maxDelta times phase. A new
    // attachment, a baked refit, or an endpoint must be submitted immediately.
    unsigned merged{};
    bool draw(const Plan& plan,float t,float time,bool attached,bool baked){
        if(!due(t,time,attached,plan.amplitude))return false;
        if(attached||baked||previous<=0.f||cost<8.||t>=1.f||
           (t>=.10f&&t<=.90f)||time-written>=.12f)return true;
        constexpr float limit=.003f;
        for(const auto& c:plan.channels){
            const float d=std::abs(c.at(t)-c.at(previous));
            if(!(d<limit))return true;
        }
        ++merged;
        return false;
    }
    void record(float t,float time,double ms,bool attached) {
        written=time;previous=t;
        cost=samples?.75*cost+.25*ms:ms;
        peak=(std::max)(peak,ms);total+=ms;++samples;
        if(attached)++rebound;
    }
};

// Temporary adjustment is visible to synchronous ApplyBodyMorphs only.
// No held compensation key, including if a reader or writer throws.
template<class API, class Actor> struct Scope {
    API& api;
    Actor* actor;
    void clear(){if(actor){api.ClearBodyMorphKeys(actor,renderKey);actor=nullptr;}}
    ~Scope()noexcept{try{clear();}catch(...){}}
};
template<class API, class Actor>
bool additive(API& api,Actor* actor,const char** diagnostic=nullptr){
    // SKEE can serialize an empty MRDT name after clearing its keys. An
    // occupied name (even an explicit zero) and an empty shell are distinct.
    if(api.HasBodyMorphKey(actor,renderKey)){
        if(diagnostic)*diagnostic="draw-key-in-use";
        return false;
    }
    const bool reuse=api.HasBodyMorphName(actor,probeName);
    if(reuse){
        struct Occupancy final : API::Keys {
            bool any{};
            void Visit(const char*,float) override {any=true;}
        } keys;
        api.VisitKeys(actor,probeName,keys);
        if(keys.any){
            if(diagnostic)*diagnostic="probe-in-use";
            return false;
        }
    }
    Scope<API,Actor> clear{api,actor};
    struct Probe {
        API& a;Actor* p;
        void clear(){
            if(!p)return;
            // Never erase a provider's entire name block.
            a.ClearMorph(p,probeName,probeName);
            a.ClearMorph(p,probeName,renderKey);
            p=nullptr;
        }
        ~Probe()noexcept{try{clear();}catch(...){}}
    } restore{api,actor};
    api.SetMorph(actor,probeName,probeName,.75f);
    api.SetMorph(actor,probeName,renderKey,.25f);
    const bool sum=std::abs(api.GetBodyMorphs(actor,probeName)-1.f)<.00001f;
    restore.clear();clear.clear();
    if(diagnostic)*diagnostic=sum?(reuse?"reused-empty":"clean"):"non-additive";
    return sum;
}
template<class API, class Actor>
void sample(API& api, Actor* actor, const Plan& plan, float t, bool baked=false,bool reverse=false){
    Scope<API,Actor> clear{api,actor};
    // Baked outfit starts in its human shape at both weight endpoints.
    // Use only its difference, with no second copy of the human preset.
    for(const auto& row:plan.channels){
        const float applied=row.at(t);
        api.SetMorph(actor,row.name.c_str(),renderKey,applied);
        if(baked)api.SetMorph(actor,row.baked.c_str(),renderKey,reverse?row.delta*(t-1.f):applied);
    }
    api.ApplyBodyMorphs(actor,false);
    clear.clear();
}
}
