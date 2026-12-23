#pragma once
#include <algorithm>
#include <array>
#include <cmath>
namespace psq::rules {
inline float RankSpeed(int rank, bool transformed) {
    return static_cast<float>((std::clamp(rank, 1, 10) - 1) * (transformed ? 4 : 2));
}
inline float ShoutReduction(int rank) {
    return static_cast<float>(std::clamp(rank, 1, 10) - 1) * 0.05f;
}
inline int UnlockRank(int index) {
    constexpr std::array levels{3,3,3,2,6,7,1,4,2,7,4,1,6,5,1};
    return index >= 0 && index < static_cast<int>(levels.size()) ? levels[index] : 10;
}
inline int DrainAmount(int rank) {
    if (rank < 5) return 0;
    if (rank < 9) return 10;
    return rank == 9 ? 20 : 30;
}
inline int MagicReduction(int rank, bool transformed) {
    const int level = std::clamp(rank, 0, 7);
    const int percent = level <= 3 ? level * 20 : 60 + (level - 3) * 10;
    return transformed ? percent : percent / 2;
}
inline int ThrallCapacity(int rank) {
    return std::clamp(rank, 6, 10) - 6;
}
inline float SatiationStep(float ratio) {
    return std::floor(std::clamp(ratio, 0.0f, 1.0f) * 10.0f + 0.00001f) / 10.0f;
}
inline float SatiationScale(int rank) {
    return static_cast<float>(std::clamp(rank, 1, 10)) / 10.0f;
}
}
