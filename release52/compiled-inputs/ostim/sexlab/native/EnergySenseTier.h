#pragma once
#include <span>

namespace psq::sense {
inline int EnergyTier(float health, std::span<const float> config, bool lover, bool thrall,
                      float now, float last, float stored) {
    if (config.size()<4) return 0;
    float capacity=health*config[0];
    const bool minimum=config[3]!=0.f && capacity<config[1];
    if (minimum) capacity=config[1];
    float elapsed=last==0.f?1000.f:now-last;
    if (lover) elapsed*=config[2];
    if (thrall) {
        elapsed*=1.5f;
        capacity*=2.f;
    }
    float recovery=minimum?config[1]/3.f:health;
    float energy=stored+recovery*elapsed;
    if (energy>capacity) energy=capacity;
    if (capacity<=0.f || energy<200.f) return 0;
    float fraction=energy/capacity;
    if (fraction<0.5f) return 0;
    if (fraction>=0.8f && energy>=2000.f) return 3;
    if (fraction>=0.8f && energy>=640.f) return 2;
    return 1;
}
}
