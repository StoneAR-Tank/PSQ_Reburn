#pragma once
#include "RoseAdapter.h"
namespace psq::coronation {
enum class OutfitLeaf { skip, outgoing, incoming };
// The same asset can be both the manual look and the destination look.
// Before strip the player's visible outfit is still the outgoing one, even
// if an external transmog happens to match the selected destination.
inline OutfitLeaf roleOf(bool skin,unsigned slot,bool protectedItem,bool chosen,bool prior,bool gallery,bool stripped){
    if(skin||adapter::skipSlot(slot)||protectedItem)return OutfitLeaf::skip;
    if(stripped&&chosen)return OutfitLeaf::incoming;
    if(prior||(!stripped&&(chosen||gallery)))return OutfitLeaf::outgoing;
    return OutfitLeaf::skip;
}
}
