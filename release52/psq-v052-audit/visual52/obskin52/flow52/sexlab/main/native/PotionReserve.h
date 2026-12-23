#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace psq::potions {
using Units = std::int64_t;
inline constexpr Units perBottle = 5000;
inline constexpr Units limit = Units{(std::numeric_limits<int>::max)()} * perBottle + perBottle - 1;
constexpr int bottles(Units amount) { return int(amount / perBottle); }
constexpr Units remainder(Units amount) { return amount % perBottle; }
inline bool automatic(bool enabled, float percent, float threshold) {
    return enabled && std::isfinite(percent) && std::isfinite(threshold) && percent > threshold;
}

// With ordinary feeding selected, only energy above capacity enters the reserve.
inline Units credit(Units& reserve, float drained, float room, bool divert) {
    if (!std::isfinite(drained) || drained <= 0 || !std::isfinite(room)) return 0;
    const double points = divert ? drained : (std::max)(0.0, double(drained) - room);
    const Units amount = (std::min)(limit - reserve, Units(std::round((std::min)(double(limit), points * 100.0))));
    reserve += amount;
    return amount;
}

struct Recipe { unsigned input, output; int cost; };
inline constexpr int recipeCount = 18, tiers = 8;
constexpr Recipe recipe(int index) {
    if (index < 0 || index >= recipeCount) return {};
    if (index < tiers) return {0xE2Fu + unsigned(index), 0xF18u + unsigned(index), 1};
    if (index < 2 * tiers) return {0xF18u + unsigned(index - tiers), 0xE2Fu + unsigned(index - tiers), 1};
    return index == 16 ? Recipe{0xE1B, 0xE1C, 10} : Recipe{0xE1C, 0xE1D, 2};
}
}
