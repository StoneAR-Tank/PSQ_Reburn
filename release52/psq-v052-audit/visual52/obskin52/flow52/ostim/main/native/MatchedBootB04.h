#pragma once
#include "OutfitPartitions53.h"
#include <algorithm>
#include <array>
#include <span>
#include <string_view>
#include <cmath>

namespace psq::fit04 {
// Only consider a GT companion when the *actual selected PSQ proxy* is the
// matching GT corset. Never reroute a custom BodySlide build, an SMP shoe,
// the separate UBE proxies, or either third-party source ARMA.
constexpr auto torso=R"(3ba gt softbody\putra\helena succubus\corsetnowings_1.nif)";
constexpr auto stock=R"(putra\helena succubus\stockingsandheels_1.nif)";
constexpr auto upper=R"(3ba gt softbody\putra\helena succubus\stockingsandheels_1.nif)";
constexpr auto lower=R"(3ba gt softbody\putra\helena succubus\stockingsandheels_0.nif)";
constexpr auto tri=R"(3ba gt softbody\putra\helena succubus\stockingsandheels.tri)";
struct Shape {std::string_view name;unsigned vertices,minRows;};
constexpr std::array<Shape,4> expected{{
    {"Stocking",2632,40},{"Lace",88,33},{"Boots",7325,48},{"Feet",772,2}}};
constexpr bool path(std::string_view a,std::string_view b){
    if(a.size()!=b.size())return false;
    for(unsigned i=0;i<a.size();++i){
        auto c=a[i];
        if(c>='A'&&c<='Z')c=char(c+32);
        if(c=='/')c='\\';
        if(c!=b[i])return false;
    }
    return true;
}
constexpr unsigned index(std::string_view s){
    for(unsigned i=0;i<expected.size();++i)if(expected[i].name==s)return i;
    return unsigned(expected.size());
}
inline bool nif(std::vector<unsigned char>& data){
    outfit53::ModelLinks model;
    std::vector<std::string_view> xml;
    outfit53::PartitionReport report;
    if(!outfit53::Remap(data,{},&report,&xml,&model)||report.changed||!xml.empty()||
       model.tri.size()!=1||!path(model.tri[0],tri)||model.otherSlot||model.slots!=128||
       model.shapes.size()!=expected.size()||report.blocks!=expected.size())return false;
    unsigned seen=0;
    for(auto n:model.shapes){
        auto i=index(n);
        if(i>=expected.size()||(seen&(1u<<i)))return false;
        seen|=1u<<i;
    }
    return seen==15;
}
// Validate the compact BodySlide TRI before accepting a stock-to-GT switch.
// No payload or save data retained. An unknown version keeps the working
// original. Extra channels never make up for missing or duplicated shapes.
inline bool validTri(std::span<const unsigned char> data) {
    if(data.size()<6 || std::memcmp(data.data(),"PIRT",4))return false;
    auto r=data.subspan(4);
    auto read=[&](void* out,std::size_t length){
        if(length>r.size())return false;
        std::memcpy(out,r.data(),length);r=r.subspan(length);return true;
    };
    auto label=[&]()->std::string_view{
        unsigned char n{};
        if(!read(&n,1)||!n||n>r.size())return {};
        auto v=std::string_view(reinterpret_cast<const char*>(r.data()),n);
        r=r.subspan(n);return v;
    };
    std::uint16_t count{};
    if(!read(&count,2)||count!=expected.size())return false;
    unsigned seen{};
    for(unsigned i=0;i<count;++i){
        auto k=index(label());
        if(k>=expected.size()||(seen&(1u<<k)))return false;
        seen|=1u<<k;
        std::uint16_t rows{};
        if(!read(&rows,2)||rows<expected[k].minRows||rows>2048)return false;
        std::vector<std::string_view> unique;
        unique.reserve(rows);
        for(unsigned j=0;j<rows;++j){
            auto name=label();
            if(name.empty()||name.find('\0')!=name.npos)return false;
            unique.push_back(name);
            std::uint16_t n{};float scale{};
            if(!read(&scale,4)||!std::isfinite(scale)||!read(&n,2)||!n||
               n>expected[k].vertices||r.size()<8u*n)return false;
            for(unsigned p=0;p<n;++p){
                std::uint16_t id{};
                std::memcpy(&id,r.data()+p*8,2);
                if(id>=expected[k].vertices)return false;
            }
            r=r.subspan(n*8);
        }
        std::sort(unique.begin(),unique.end());
        if(std::adjacent_find(unique.begin(),unique.end())!=unique.end())return false;
    }
    return seen==15&&(r.empty()||(r.size()==2&&!r[0]&&!r[1]));
}
template<class Loader>
bool companion(int set,int part,bool matchedTorso,bool owned,unsigned slots,int flags,
               const char* worn,bool plain,Loader&& load){
    if(set!=2||part!=1||!matchedTorso||!owned||slots!=128||!(flags&2)||
       !worn||!path(worn,stock)||!plain)return false;
    for(auto file:{lower,upper}){
        auto bytes=load(file);
        if(!nif(bytes))return false;
    }
    const auto curve=load(tri);
    return validTri(curve);
}
}
