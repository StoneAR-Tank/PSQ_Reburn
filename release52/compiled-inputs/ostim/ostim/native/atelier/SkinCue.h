#pragma once
#include <cstdint>
namespace psq::atelier {
struct SkinKey {
    std::uint32_t quest{},actor{},race{};
    int owner{},epoch{},direction{};
    bool valid()const{
        return quest&&actor&&race&&owner>0&&epoch>=0&&(direction==1||direction==2);
    }
    bool operator==(const SkinKey&)const=default;
};
struct SkinWindow {
    SkinKey key{};
    int ticket{};
    unsigned stages{};
    bool closed{};
    void note(SkinKey k,int id,int phase){
        if(k!=key||closed||!k.valid()||id<=0)return;
        if(phase==0){
            // A later menu request supersedes our single allowance.
            if(ticket&&ticket!=id){closed=true;return;}
            ticket=id;
        }
        if(id!=ticket||phase<0||phase>6)return;
        stages|=1u<<phase;
        if(phase==3||phase==4||phase==6)closed=true;
    }
    bool permits(SkinKey k,int id,bool safe,bool transformed)const{
        return safe&&ticket>0&&!closed&&key==k&&k.valid()&&(!id||id==ticket)&&
            (k.direction==1)==transformed;
    }
};
}
