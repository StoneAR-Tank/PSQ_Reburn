#pragma once
#include "core/Contact.h"
namespace RE { class BSGeometry; }
namespace psq::ritual::skyrim {
// Host passes a live, held, private armor leaf on its game thread. Only the
// copied matrix palette can cross a thread or a 3D rebuild boundary.
struct Palette {
    std::array<Matrix,256> data{};
    size_t size{};
    std::span<const Matrix> view()const noexcept{return {data.data(),size};}
};
bool snapshot(RE::BSGeometry& geo,Palette& destination) noexcept;
}
