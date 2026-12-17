#pragma once
#include <array>
#include <cstdint>
#include <cstring>

// Offsets below are local build identities, NOT a generic signature scan.
// Each previous slot comes from that build's paired PDB. Never modify them.
namespace psq::graphs {
using Addr=std::uintptr_t;
struct Build {
    std::uint32_t timestamp,imageSize,entry,previous;
    std::array<std::uint8_t,16> prefix;
};
inline constexpr Build oar{0x6b1a0bff,0x303000,0x91ae0,0x2ddec0,
    {0x40,0x55,0x56,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57,0x48,0x83,0xec,0x58,0x4c}};
inline constexpr Build bdi{0x6a8ca9e8,0xd2000,0x49cd0,0xc98b8,
    {0x4c,0x89,0x4c,0x24,0x20,0x4c,0x89,0x44,0x24,0x18,0x48,0x89,0x54,0x24,0x10,0x48}};
// SE 1.5.97, Address Library ID 62640 + 0x22a, as used by both installed builds.
inline constexpr Addr callRva=0xAEDD10+0x22A;
struct Chain {
    Addr site{},previous{};
    bool bdiFirst{};
    bool operator==(const Chain&) const=default;
};
template<class Check>
Chain validated(Addr game,Addr replacer,Addr injector,const Check& valid) noexcept {
    auto read=[]<class T>(Addr p,T*){
        T t{};std::memcpy(&t,reinterpret_cast<const void*>(p),sizeof t);return t;
    };
    auto u32=[&](Addr p){return read(p,(std::uint32_t*)nullptr);};
    auto ptr=[&](Addr p){return read(p,(Addr*)nullptr);};
    auto known=[&](Addr module,const Build& b){
        if(!module || !valid(module,4096,module,false) || (u32(module)&0xffff)!=0x5a4d)return false;
        const auto offset=u32(module+60);
        if(offset>4096-0x60)return false;
        const auto h=module+offset;
        return u32(h)==0x4550 && u32(h+8)==b.timestamp && u32(h+80)==b.imageSize &&
               valid(module+b.entry,b.prefix.size(),module,true) &&
               !std::memcmp(reinterpret_cast<const void*>(module+b.entry),b.prefix.data(),b.prefix.size()) &&
               valid(module+b.previous,sizeof(Addr),module,false);
    };
    if(!game || !known(replacer,oar) || !known(injector,bdi))return {};
    const Addr site=game+callRva;
    if(!valid(site,5,game,true) || *reinterpret_cast<const std::uint8_t*>(site)!=0xE8)return {};
    const auto target=site+5+read(site+1,(std::int32_t*)nullptr);
    // CommonLib Trampoline::write_call<5> uses an FF 25 00 00 00 00 <dst64> stub.
    auto forwards=[&](Addr p,Addr dest){
        return p==dest || (valid(p,14,0,true) && u32(p)==0x25ff && u32(p+2)==0 && ptr(p+6)==dest);
    };
    const Addr oHead=replacer+oar.entry,bHead=injector+bdi.entry;
    const Addr oPrev=ptr(replacer+oar.previous),bPrev=ptr(injector+bdi.previous);
    // Only a complete two-plugin chain ending in the game may be wrapped.
    if(forwards(target,bHead) && forwards(bPrev,oHead) && oPrev!=site && valid(oPrev,1,game,true))
        return {site,target,true};
    if(forwards(target,oHead) && forwards(oPrev,bHead) && bPrev!=site && valid(bPrev,1,game,true))
        return {site,target,false};
    return {};
}
}
