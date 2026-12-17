#pragma once
#include <cstdint>
namespace psq::graphs {
constexpr bool eligible(bool editor,unsigned major,unsigned minor,unsigned patch,unsigned build) noexcept {
    return !editor && major==1 && minor==5 && patch==97 && build==0;
}
enum class Dependency { OAR, BDI };
bool matchesFile(const wchar_t*, Dependency) noexcept;
bool matchesModule(std::uintptr_t, Dependency) noexcept;
template<class Match>
bool acceptedPair(std::uintptr_t o,std::uintptr_t b,Match match) noexcept {
    return o && b && o!=b && match(o,Dependency::OAR) && match(b,Dependency::BDI);
}
}
