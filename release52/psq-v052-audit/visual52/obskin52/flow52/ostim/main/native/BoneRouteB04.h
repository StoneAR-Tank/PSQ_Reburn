#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

// A path, never a retained NiObject. Every cached edge is read downwards
// starting at the current owner. No lookup dereferences a stale skeleton.
// NiTArray has holes: size() counts live entries, capacity()/end() delimit
// its storage. A vector-backed test tree instead ends at vector::size().
namespace psq::bone04 {
struct Route {
    static constexpr unsigned limit=48;
    std::array<std::uint16_t,limit> reversed{};
    std::uintptr_t start{},leaf{};
    unsigned depth{};
    template<class O> static std::uintptr_t stamp(O* o){return reinterpret_cast<std::uintptr_t>(o);}
    template<class Ptr> static auto raw(const Ptr& p){
        if constexpr(requires{p.get();})return p.get();
        else return p;
    }
    template<class O,class Name>
    O* find(O* root,const Name& name){
        if(!root)return nullptr;
        if(start==stamp(root)&&leaf){
            O* cur=root;
            for(unsigned d=depth;d;--d){
                auto* parent=cur->AsNode();
                if(!parent){cur=nullptr;break;}
                const auto& list=parent->GetChildren();
                const auto edge=reversed[d-1];
                auto b=list.begin(),e=list.end();
                if(b==e||std::size_t(e-b)<=edge){cur=nullptr;break;}
                cur=raw(list[edge]);
                if(!cur||cur->parent!=parent){cur=nullptr;break;}
            }
            if(cur&&leaf==stamp(cur)&&cur->name==name)return cur;
        }
        start=leaf=depth=0;
        O* found=root->GetObjectByName(name);
        if(!found||found->name!=name)return found;
        O* child=found;
        while(child!=root){
            if(depth==limit)return found;
            auto* parent=child->parent;
            if(!parent)return found;
            const auto& list=parent->GetChildren();
            unsigned slot=0;
            auto it=list.begin();
            for(;it!=list.end()&&raw(*it)!=child;++it)++slot;
            if(it==list.end()||slot>65535)return found;
            reversed[depth++]=static_cast<std::uint16_t>(slot);
            child=parent;
        }
        start=stamp(root);leaf=stamp(found);
        return found;
    }
};
}
