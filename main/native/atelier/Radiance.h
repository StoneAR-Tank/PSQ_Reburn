#pragma once
#include "core/EvolutionInk.h"
#include "SurfaceData.h"

namespace psq::atelier {
// A slot may light up only for an automatic, level-dependent tattoo.
// The original catalogue has one rank layer. V5 adds hands and face.
inline bool tattooCompatible(int choice,int family,int sex,bool enabled){
    if(!enabled||family<0||(sex!=0&&sex!=1))return false;
    if(choice==0)return family!=1||sex==1;
    return choice==ink::evolutionMark&&family!=1&&sex==1;
}
// One reference belongs to the displayed geometry. Discount only verified
// PSQ holders, never an arbitrary second owner or foreign magic effect.
constexpr bool ownInkReferences(unsigned total,bool daily,bool pulse,bool flow,bool accent){
    return !(flow&&accent)&&total==1u+unsigned(daily)+unsigned(pulse)+unsigned(flow)+unsigned(accent);
}
inline ink::Assets rankRegions(int choice,int level){
    auto rows=ink::forRank(level);
    if(choice==0)return {rows[0],0,0};
    return choice==ink::evolutionMark?rows:ink::Assets{};
}
// A temporary UV mask is only an entry effect. It cannot claim an
// overlay, outlive an edit, light a lower rank early, or change daily ink.
constexpr unsigned pendingInk54(int choice,int level,unsigned verified,unsigned available,
                               std::uint64_t edit,std::uint64_t now,bool entering){
    if(choice!=ink::evolutionMark||!entering||(now&1)||edit!=now)return 0;
    const auto selected=ink::forRank(level);
    unsigned mask=0;
    for(unsigned j=0;j<selected.size();++j)if(selected[j])mask|=1u<<j;
    return mask&available&~verified;
}
inline ink::Accent rankAccent(const Frame& f,int choice,int level,unsigned verified){
    auto rows=rankRegions(choice,level);
    for(unsigned i=0;i<rows.size();++i)if(!(verified&(1u<<i)))rows[i]=0;
    return ink::accent(f,{ink::evolutionMark,level,true,true,rows});
}
}
