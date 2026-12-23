#pragma once
namespace psq::load {
enum class Route : int { stable, precommit, recover };
constexpr Route classify(int direction, bool changing, bool transformed, bool pending) {
    if (pending || changing) return Route::recover;
    if (direction == 1 && !transformed) return Route::precommit;
    return direction == 0 ? Route::stable : Route::recover;
}
}
