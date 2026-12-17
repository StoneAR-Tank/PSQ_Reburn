#pragma once
#include <algorithm>
#include <cmath>
namespace psq::end_settlement {
template<class Values>
void nonlethal(Values& av,float health,float stamina){
    const float hp=av.health();
    const float h=std::isfinite(hp) && std::isfinite(health) && health>0 ? (std::min)(health,hp-1.f) : 0.f;
    if(h>0)av.damageHealth(h);
    if(std::isfinite(stamina)&&stamina>0)av.damageStamina(stamina);
}
}
