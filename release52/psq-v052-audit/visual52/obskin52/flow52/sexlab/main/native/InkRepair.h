#pragma once
#include "TattooVisibility42.h"
#include <atomic>
#include <charconv>
namespace psq::tattoo {
struct EditCycle {
    // Low bit means release-only. Every boundary invalidates in-flight VM replies.
    std::atomic<unsigned long long> epoch{2}, done{};
    bool menu(bool open){
        auto s=epoch.load();
        do{
            if(bool(s&1)==open)return false;
        }while(!epoch.compare_exchange_weak(s,s+1));
        return true;
    }
    void reset(){epoch.fetch_add(2);menu(false);}
    void repair(){epoch.fetch_add(2);}
    bool pending(unsigned long long id)const{return done.load()!=id;}
    bool finish(unsigned long long id){
        if(epoch.load()!=id)return false;
        done=id;
        return true;
    }
};
inline int overlaySlot(std::string_view name,std::string_view area){
    if(!name.starts_with(area))return -1;
    name.remove_prefix(area.size());
    if(!name.starts_with(" [Ovl") || !name.ends_with("]") || name.size()<7)return -1;
    name.remove_prefix(5); name.remove_suffix(1);
    int n=-1;
    auto r=std::from_chars(name.data(),name.data()+name.size(),n);
    return r.ec==std::errc{} && r.ptr==name.data()+name.size() && n>=0 &&
        (name.size()==1 || name[0]!='0') ? n : -1;
}
struct InkStamp{
    std::string_view texture,node;
    int slot=-1,tint=0,glow=0;
    float opacity=0,intensity=0;
    bool female=false;
};
constexpr bool coalesce(bool background,bool selected,bool confirmed,int mask,int slot){
    return background && selected && confirmed && mask==0 && slot<0;
}
inline InkStamp stamp(std::string_view s){
    // Old mixed key. Its prefix has the actual abdomen style only for active
    // custom colours. Otherwise derive it from the original 22 switches.
    if(s.starts_with("50:") && s.find("|501|")==s.npos){
        auto parts=[](std::string_view x,char delim,auto& out){
            for(size_t i=0;i<out.size();++i){
                auto pos=x.find(delim);
                if(!pos || (pos==x.npos)!=(i+1==out.size()))return false;
                out[i]=x.substr(0,pos);
                if(pos!=x.npos)x.remove_prefix(pos+1);
            }
            return !out.back().empty();
        };
        std::array<std::string_view,18> v;
        std::array<std::string_view,7> h;
        if(!parts(s,'|',v)||!parts(v[0],':',h)||v[1]!="22"||v[3]!="true")return {};
        int mask{};
        auto r=std::from_chars(h[1].data(),h[1].data()+h[1].size(),mask);
        if(r.ec!=std::errc{}||r.ptr!=h[1].data()+h[1].size()||mask<1||mask>15)return {};
        if(v[2]!="true"&&v[2]!="false")return {};
        if(v[5]!="0"&&v[5]!="1"&&v[5]!="2")return {};
        for(int i=6;i<=11;++i)if(v[i]!="true"&&v[i]!="false")return {};
        const bool active=h[2]=="true"||h[2]=="1";
        if(!active && h[2]!="false" && h[2]!="0")return {};
        const bool custom=v[10]=="true",mode=v[5]!="0";
        auto reconstructed=std::format("501|{}|{}|{}|{}|{}|{}|{}|{}",v[4],
            active?h[3]:(v[6]=="true"&&!(custom&&v[11]=="true")?v[12]:"-1"),active?h[4]:v[15],
            active?h[5]:(mode&&(custom||v[8]=="true")?v[13]:"0"),active?h[6]:(mode&&(custom||v[9]=="true")?v[14]:"0"),
            v[16],v[17],h[2]);
        auto decoded=stamp(reconstructed);
        decoded.texture=v[4];decoded.node=v[16];
        return decoded;
    }
    // B04 persisted the last complete player-only paint, independent of StorageUtil.
    InkStamp a;
    if(s.starts_with("50:")){
        const auto pos=s.rfind("|501|");
        if(pos==s.npos || s.find("|22|")==s.npos)return {};
        s.remove_prefix(pos+1);
    }
    if(!s.starts_with("501|"))return {};
    s.remove_prefix(4);
    auto take=[&](){
        auto end=s.find('|');
        if(end==s.npos)return std::string_view{};
        auto part=s.substr(0,end);s.remove_prefix(end+1);return part;
    };
    auto number=[&](auto& n){
        auto t=take();if(t.empty())return false;
        auto r=std::from_chars(t.data(),t.data()+t.size(),n);
        return r.ec==std::errc{} && r.ptr==t.data()+t.size() && std::isfinite(n);
    };
    a.texture=take();
    if(a.texture.empty()||!number(a.tint)||!number(a.opacity)||!number(a.glow)||!number(a.intensity))return {};
    a.node=take();a.slot=overlaySlot(a.node,"Body");
    auto sex=take();
    if((sex!="true" && sex!="false") || (s!="true" && s!="false" && s!="0" && s!="1"))return {};
    a.female=sex=="true";return a;
}
inline bool recoverable(const InkStamp& a,int limit,bool female,bool catalog,bool exactStyle,bool clear){
    return a.slot>=0 && a.slot<limit && a.female==female && catalog && exactStyle && clear;
}
inline bool unclaimed(bool setOverride,int slaveClaim,bool liveCompatible,bool storedMatches){
    return !setOverride && slaveClaim==0 && liveCompatible && storedMatches;
}
}
