#pragma once
namespace psq::gallery {
constexpr bool enabled(bool marker,bool module){return marker && module;}
constexpr bool bypass(bool active,bool player){return active && player;}
constexpr bool loaded(bool transformed,bool entering,bool global,bool uninstall){
    return !uninstall && (transformed || entering || global);
}
constexpr bool reveal(bool culled,bool protectedPiece,bool hiddenOriginal){
    return culled && protectedPiece && !hiddenOriginal;
}
}
