#pragma once
#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>
namespace psq::atelier {
inline bool deviceKeyword(std::string_view id){
    // Inventory devices and rendered devices are different ARMO records.
    // Do not dependency-check by plugin index, filename or display name.
    for(std::string_view word:{"zad_devious","zad_inventorydevice","zad_rendereddevice","zad_lockable"}){
        if(id.size()<word.size())continue;
        bool match=true;
        for(size_t i=0;i<word.size();++i){
            char c=id[i];if(c>='A'&&c<='Z')c=char(c+32);
            if(c!=word[i]){match=false;break;}
        }
        if(match)return true;
    }
    return false;
}
struct Reserve {
    struct Piece{unsigned id,slots;bool held;};
    std::vector<Piece> actor;
    unsigned occupied{};
    void note(unsigned id,unsigned slots,bool locked){
        if(!id)return;
        actor.push_back({id,slots,locked});
        if(locked)occupied|=slots;
    }
    void propagate(){
        unsigned before;
        do{
            before=occupied;
            for(const auto& piece:actor)if(piece.slots&occupied)occupied|=piece.slots;
        }while(before!=occupied);
    }
    bool protects(unsigned id,unsigned slots)const{
        return (slots&occupied)||std::any_of(actor.begin(),actor.end(),[&](auto& p){
            return p.id==id&&(p.held||(p.slots&occupied));
        });
    }
};
}
