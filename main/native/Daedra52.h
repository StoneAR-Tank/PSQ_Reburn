#pragma once
// Independent of the game ABI. Values here are also the on-disk schema of
// the optional DSR record in PSQA. No Papyrus variable or DSR FormID is saved.
#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <string>
#include <string_view>
#include <cmath>
namespace psq::seducer {
enum Part : int { face, body, horns, tail, claws, wings, count };
enum Source : std::uint8_t { psq, race, off };
// The transform diagram owns navigation. These rows share the existing save indices.
inline constexpr int sourceSlot(int part,int section){
    if(part==5 && section==3)return face;
    if(section!=0)return -1;
    switch(part){
    case 0:return body;
    case 2:return claws;
    case 5:return horns;
    case 6:return wings;
    case 7:return tail;
    default:return -1;
    }
}
enum class Access { hidden, locked, keepBase, editable };
inline constexpr Access accessFor(int part,bool active,bool safe,bool busy){
    if(!active || part<0 || part>=count)return Access::hidden;
    if(part==body && !safe)return Access::keepBase;
    return busy?Access::locked:Access::editable;
}
struct Settings {
    std::uint32_t profile{};
    std::array<std::uint8_t,count> parts{race,psq,race,race,race,race};
    std::uint8_t reserved{};
    std::uint8_t grants{}; // DSR spell, jump, landing and claw receipts only
    bool valid() const {
        return parts[face]<=race && parts[body]<=race && parts[horns]<=off && parts[tail]<=off &&
               (parts[claws]==race || parts[claws]==off) && parts[wings]<=off &&
               !reserved && !(grants & 0xE0);
    }
    // The ordinary PSQ wing selector remains authoritative if the user
    // deliberately picks a new wing there (including a new AWU preset).
    int choice(int i,bool psqWing) const {
        if(i<0 || i>=count)return off;
        if(i==wings)return psqWing?psq:(parts[i]==psq?off:parts[i]);
        return parts[i];
    }
    int next(int i,bool psqWing,int step=1) const {
        const int current=choice(i,psqWing);
        if(i==claws)return current==race?off:race;
        const int n=(i==face||i==body)?2:3;
        return (current+(step<0?n-1:1))%n;
    }
    bool edit(int i,bool& enabled,int step=1) {
        if(i<0 || i>=count)return false;
        const int value=next(i,enabled,step);
        if(i==wings)enabled=value==psq;
        parts[i]=static_cast<std::uint8_t>(value);
        return true;
    }
};
static_assert(sizeof(Settings)==12);
inline bool dsRace(unsigned local) {return local==0xD62u || local==0x807u;}
inline bool applicable(bool opted,bool esp,bool bridge,bool player,bool female,unsigned dsLocal) {
    return opted && esp && bridge && player && female && dsRace(dsLocal);
}
inline bool eligibleMask(int part,std::uint32_t bits,std::uint32_t used,std::uint32_t foreign) {
    if(!bits || (bits&(used|foreign)))return false;
    // Never add body, hands, feet, the TRX slot or a weapon as racial decoration.
    constexpr std::uint32_t reserved=(1u<<2)|(1u<<3)|(1u<<7)|(1u<<22);
    if(bits&reserved)return false;
    if(part==tail)return bits==(1u<<10);
    if(part==claws)return bits==(1u<<31);
    return (part==horns||part==wings) && !(bits&((1u<<10)|(1u<<31)));
}
enum class Mesh { unknown, standard, independent };
inline Mesh mesh(std::string path,unsigned index){
    constexpr std::array names{"femalebody","femalehands","femalefeet"};
    if(index>=names.size())return Mesh::unknown;
    for(auto& c:path){
        if(c=='/')c='\\';
        if(c>='A'&&c<='Z')c+='a'-'A';
    }
    if(path.starts_with("meshes\\"))path.erase(0,7);
    for(auto suffix:{"_1.nif","_0.nif"}){
        auto name=std::string(names[index])+suffix;
        if(path=="actors\\character\\character assets\\"+name)return Mesh::standard;
        if(path=="actors\\character\\daedra-seducer\\character assets\\"+name)return Mesh::independent;
    }
    return Mesh::unknown;
}
inline bool allowShape(const std::array<Mesh,3>& meshes,bool redirect,bool links){
    return std::all_of(meshes.begin(),meshes.end(),[](auto m){return m==Mesh::standard;}) ||
        (redirect && links && std::all_of(meshes.begin(),meshes.end(),[](auto m){return m==Mesh::independent;}));
}
inline bool validLegacy(std::string_view k) {
    return k.size()==5 && std::all_of(k.begin(),k.end(),[](char c){return c>='0'&&c<='9';});
}
// Mode 1 is the user's existing strict race protection setting. Shape and
// skin are separate: preserve custom skin and eyes even with a PSQ morph.
inline int preserve(int kind,int mode,bool dual,bool baseBody,bool customSkin,bool ube) {
    if(mode==1)return 1;
    if(kind==2)return baseBody;
    if(kind==1)return dual;
    return dual || customSkin || ube;
}
inline constexpr unsigned maximumPreset=16u*1024u*1024u;
using Json=nlohmann::json;
inline bool finite(const Json& x,double low,double high) {
    if(!x.is_number())return false;
    const auto a=x.get<double>();
    return std::isfinite(a)&&a>=low&&a<=high;
}
inline bool scalar(const Json& x,double max=4294967295.) {
    return (x.is_number_unsigned()||x.is_number_integer())&&finite(x,0,max);
}
inline bool str(const Json& x,const char* k) {
    return x.contains(k)&&x[k].is_string()&&x[k].get_ref<const std::string&>().size()<4096 &&
        x[k].get_ref<const std::string&>().find('\0')==std::string::npos;
}
inline bool faceData(const Json& j){
    const auto& m=j["morphs"];
    if(m.contains("sculptDivisor")&&(!scalar(m["sculptDivisor"])||m["sculptDivisor"]==0))return false;
    if(m.contains("custom")&&!m["custom"].is_null()){
        if(!m["custom"].is_array())return false;
        for(auto& x:m["custom"])
            if(!str(x,"name")||!x.contains("value")||!finite(x["value"],-10000,10000))return false;
    }
    if(m.contains("sculpt")&&!m["sculpt"].is_null()){
        if(!m["sculpt"].is_array())return false;
        for(auto& x:m["sculpt"]){
            if(!str(x,"host")||!x.contains("vertices")||!scalar(x["vertices"]))return false;
            if(!x.contains("data")||x["data"].is_null())continue;
            if(!x["data"].is_array())return false;
            for(auto& row:x["data"]){
                if(!row.is_array()||row.size()!=4||!scalar(row[0],65535)||row[0]>=x["vertices"])return false;
                for(int k=1;k<=3;++k)if(!finite(row[k],-2147483648.,2147483647.))return false;
            }
        }
    }
    for(auto name:{"faceTextures","tintInfo"})if(j.contains(name))for(auto& x:j[name])
        if(!x.contains("index")||!scalar(x["index"],name[0]=='f'?7:255)||
           (x.contains("texture")&&!str(x,"texture"))||(x.contains("color")&&!scalar(x["color"])))return false;
    if(j.contains("mods"))for(auto& entry:j["mods"])
        if(!str(entry,"name")||!entry.contains("index")||!scalar(entry["index"]))return false;
    if(j.contains("modNames"))for(auto& entry:j["modNames"])
        if(!entry.is_string()||entry.get_ref<const std::string&>().size()>4096||
           entry.get_ref<const std::string&>().find('\0')!=std::string::npos)return false;
    const auto& actor=j["actor"];
    return (!actor.contains("headTexture")||str(actor,"headTexture"))&&
        (!actor.contains("hairColor")||scalar(actor["hairColor"]));
}
inline bool supported(const Json& j) {
    if(!j.is_object()||!j.contains("version")||!j.contains("headParts")||
       !j.contains("actor")||!j["actor"].is_object()||!j.contains("morphs")||
       !j["morphs"].contains("default"))return false;
    auto& v=j["version"];auto& d=j["morphs"]["default"];
    if(!v.contains("signature") || v["signature"]!=1163086675u ||
       !v.contains("formatVersion") || v["formatVersion"]!=3 ||
       !d.contains("morphs")||!d["morphs"].is_array()||d["morphs"].size()!=19 ||
       !d.contains("presets")||!d["presets"].is_array()||d["presets"].size()!=4)return false;
    for(std::size_t i=0;i<19;i++){
        const auto& x=d["morphs"][i];
        // RaceMenu's unused last default slider is FLT_MAX, printed to 16/17 digits.
        if(i==18&&(x==3.402823466385289e38||x==3.4028234663852886e38))continue;
        if(!finite(x,-10000,10000))return false;
    }
    for(const auto& x:d["presets"])if(x!=-1&&x!=4294967295u&&!scalar(x,255))return false;
    if(!j["headParts"].is_array()||j["headParts"].empty()||j["headParts"].size()>128)return false;
    for(const auto& x:j["headParts"])
        if(!x.contains("type")||!scalar(x["type"],255)||!str(x,"formIdentifier")||
           x["formIdentifier"].empty()||(x.contains("formId")&&!scalar(x["formId"])))return false;
    for(auto name:{"mods","modNames","faceTextures","tintInfo"})
        if(j.contains(name)&&!j[name].is_null()&&!j[name].is_array())return false;
    return faceData(j);
}
// RaceMenu 0.4.16 writes the 24 low bits of the runtime FormID into
// formIdentifier, including the save's previous ESL slot. CommonLib adds the
// current compile indices itself. Never feed it a previous light-plugin slot.
inline unsigned localForm(unsigned encoded,bool light,unsigned saved) {
    if(!encoded || encoded>0xffffffu)return 0;
    const unsigned mask=light?0xfffu:0xffffffu;
    if(saved){
        const unsigned high=saved>>24;
        // Do not infer an ID migration between regular and compacted plugins.
        if(high==0xffu || (high==0xfeu)!=light)return 0;
        if(encoded!=(saved&mask) && encoded!=(saved&0xffffffu))return 0;
    }
    return encoded&mask;
}
// Operates on the in-memory copy only. Validate the plugin and record type
// before giving RaceMenu a canonical identifier. Keep ordinary 24-bit IDs.
template<class Light,class Resolve> inline bool resolveHeads(Json& j,Light light,Resolve resolve) {
    if(!supported(j))return false;
    auto bind=[&](Json& item,const char* field,bool texture){
        auto& key=item[field].get_ref<std::string&>();
        const auto cut=key.find_last_of('|');
        if(!cut||cut==std::string::npos||key.size()-cut>9||cut!=key.find('|'))return false;
        const auto plugin=std::string_view(key).substr(0,cut);
        const int kind=light(plugin);
        if(kind!=0&&kind!=1)return false;
        unsigned code{};
        auto end=key.data()+key.size();
        const auto v=std::from_chars(key.data()+cut+1,end,code,16);
        if(v.ec!=std::errc{}||v.ptr!=end)return false;
        const unsigned saved=!texture&&item.contains("formId")?item["formId"].get<unsigned>():0;
        const unsigned local=localForm(code,kind==1,saved);
        if(!local)return false;
        const unsigned live=resolve(plugin,local,texture);
        if(!live || localForm(local,kind==1,live)!=local)return false;
        if(kind==1 && local!=code){
            // Leave the identifier at RaceMenu's six hex digits, omitting
            // the old 12-bit ESL index. The live full ID is stored separately.
            key.replace(cut+1,key.size()-cut-4,"000");
        }
        if(!texture)item["formId"]=live;
        return true;
    };
    for(auto& h:j["headParts"])if(!bind(h,"formIdentifier",false))return false;
    auto& a=j["actor"];
    return !a.contains("headTexture")||a["headTexture"]==""||bind(a,"headTexture",true);
}
// Positive allow-list. Never save another mod's settings, a transform scale,
// overlays, weight, Outfit Gallery state, or a PSQ body key as part of a face.
inline Json extract(const Json& full) {
    if(!supported(full))return nullptr;
    Json head=Json::object();
    for(auto name:{"version","mods","modNames","headParts","faceTextures","morphs","tintInfo"})
        if(full.contains(name))head[name]=full[name];
    head["actor"]=Json::object();
    for(auto name:{"hairColor","headTexture"})
        if(full["actor"].contains(name))head["actor"][name]=full["actor"][name];
    return head;
}
// RaceMenu clears several namespaces even when import flags are zero.
// Supply the complete CURRENT non-face state, never a stripped preset.
inline Json compose(const Json& live,const Json& saved) {
    if(!supported(live)||!live["actor"].contains("weight")||
       !finite(live["actor"]["weight"],0,100))return nullptr;
    Json target=extract(saved);
    if(target.is_null())return nullptr;
    Json out=live;
    for(auto name:{"mods","modNames","headParts","faceTextures","morphs","tintInfo"}){
        out.erase(name);
        if(target.contains(name))out[name]=target[name];
    }
    for(auto name:{"hairColor","headTexture"}){
        out["actor"].erase(name);
        if(target["actor"].contains(name))out["actor"][name]=target["actor"][name];
    }
    return out;
}
}
