#pragma once
#include "Panel46.h"

namespace panel46 {
// The movie reads eight consecutive fields per row. Signed coordinates and IDs
// stay numeric, including -1 for non-interactive text.
template<class Put>
bool WriteRowChanges(const std::vector<Op>& before,const std::vector<Op>& after,Put put){
    for(size_t i=0;i<after.size();++i){
        const auto& next=after[i];
        const Op* old=i<before.size()?&before[i]:nullptr;
        auto field=[&](int column,auto Op::*member){
            return (old && old->*member==next.*member) || put(i*8+column,next.*member);
        };
        if(!field(0,&Op::kind)||!field(1,&Op::x)||!field(2,&Op::y)||!field(3,&Op::w)||
           !field(4,&Op::h)||!field(5,&Op::id)||!field(6,&Op::a)||!field(7,&Op::b))return false;
    }
    return true;
}
}
