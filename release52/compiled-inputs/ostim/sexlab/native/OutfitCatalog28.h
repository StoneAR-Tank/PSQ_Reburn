#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace psq::outfit28 {
// Catalog slot order: cuirass, boots, gauntlets, horns, tail, wings.
// EquipmentPlan's established input layout puts boots first and wings before tail.
inline constexpr std::array<int, 6> planOrder{1, 0, 2, 3, 5, 4};
inline constexpr std::string_view core = "PSQ PlayerSuccubusQuest.esm";
inline constexpr std::string_view converted = "PSQ UBE Outfits.esp";
inline constexpr std::string_view dx = "DX Succubus Armor.esp";
inline constexpr std::string_view helena = "Helena Succubus [SE].esp";

struct Record {
    std::string_view plugin;
    std::uint32_t id{};
    std::string_view requiredPlugin;
};
constexpr Record Catalog(bool ube, int selection, int part) {
    if (part < 0 || part >= 6) return {};
    if (selection == 101) {
        if(ube || part==5)return {};
        return {core,0xcc20u+static_cast<unsigned>(part),{}};
    }
    if (selection == 100) {
        if (part == 3 || part == 5) return {};
        return {ube ? converted : core, (ube ? 2368u : 45056u) + static_cast<unsigned>(part), {}};
    }
    if (selection < 1 || selection > 8) return {};
    if (!ube) return {core, static_cast<unsigned>(40835 + (selection - 1) * 12 + part * 2), {}};
    if (selection == 1) return {converted, static_cast<unsigned>(2272 + part), dx};
    return {converted, static_cast<unsigned>(2304 + (selection - 2) * 6 + part),
            selection == 2 ? helena : std::string_view{}};
}

struct Slot {
    int selection{};
    int part{-1};
    bool ube{};
};
// A decoded slot is only a candidate. Callers verify identity against the
// catalog plugin's form, since unrelated plugins can use the same local ID.
constexpr Slot Classify(std::uint32_t id) {
    if (id >= 40835 && id <= 40929 && (id - 40835) % 2 == 0) {
        const int n = static_cast<int>(id - 40835) / 2;
        return {1 + n / 6, n % 6, false};
    }
    if (id >= 45056 && id <= 45060) return {100, static_cast<int>(id - 45056), false};
    if (id >= 2272 && id <= 2277) return {1, static_cast<int>(id - 2272), true};
    if (id >= 2304 && id <= 2345) {
        const int n = static_cast<int>(id - 2304);
        return {2 + n / 6, n % 6, true};
    }
    if (id >= 2368 && id <= 2372) return {100, static_cast<int>(id - 2368), true};
    return {};
}
}
