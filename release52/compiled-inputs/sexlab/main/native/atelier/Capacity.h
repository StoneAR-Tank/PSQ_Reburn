#pragma once
#include <array>
#include <cstdint>
#include <cstddef>
namespace psq::atelier {
struct PageBudget {
    struct Limits {unsigned v,t;};
    static constexpr unsigned cloth=33,total=cloth+2;
    static constexpr Limits limits(unsigned i){
        if(i<10)return {320,480};
        if(i<20)return {1024,1800};
        if(i<26)return {3072,5600};
        if(i<30)return {8192,15000};
        if(i<32)return {24576,44000};
        if(i==32)return {51000,63500};
        if(i==33)return {17500,14500};
        return {10000,8600};
    }
    std::uint64_t used{};
    int next(size_t v,size_t t)const{
        int largest=-1;
        for(unsigned i=0;i<cloth;++i){
            if(used&(1ull<<i))continue;
            const auto lim=limits(i);
            if(lim.v>=v&&lim.t>=t)return int(i);
            largest=int(i);
        }
        return largest;
    }
};
}
