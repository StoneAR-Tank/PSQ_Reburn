#pragma once
#include "core/CueSheet.h"
namespace psq::ritual::run {
enum class Backend { OBodyAndOSkin, BodyChange };
enum Channel:Mask { Height=1, Body=2, Skin=4, Ink=8 };
inline constexpr Mask channels=Height|Body|Skin|Ink;
enum class Provider { PSQHeight, OBody, OSkin, BodyChange, PSQInk };
struct Update {
    Provider provider;
    Mask fields;
};
struct Changes {
    std::array<Update,4> items{};
    size_t size=0;
    void add(Provider p,Mask fields){if(fields)items[size++]={p,fields};}
};
inline Changes route(Backend backend,Mask wanted){
    Changes list;
    list.add(Provider::PSQHeight,wanted&Height);
    if(backend==Backend::BodyChange)list.add(Provider::BodyChange,wanted&(Body|Skin));
    else {
        list.add(Provider::OBody,wanted&Body);
        list.add(Provider::OSkin,wanted&Skin);
    }
    list.add(Provider::PSQInk,wanted&Ink);
    return list;
}
}
