#pragma once
#include <algorithm>
#include <array>
#include <span>
#include <cstdint>
#include <vector>

namespace psq::equipment {
struct Item {
    std::uint32_t id{}, mask{};
    bool armored{};
};

inline bool Contains(const std::vector<std::uint32_t>& ids, std::uint32_t id) {
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

// Indices refer to the caller's arrays so the VM keeps the original forms.
// Header: selected count, manual strip count, automatic displacement count.
inline std::vector<std::int32_t> Plan(std::span<const Item> parts,
    const std::vector<Item>& originals, const std::vector<std::uint32_t>& protectedIDs,
    bool replaceBody, bool replaceHead, bool hideAccessories, bool diagnostics) {
    std::vector<std::int32_t> result(3);
    auto excluded = protectedIDs;
    std::uint32_t rawMask{};
    for (int i = 0; i < int(parts.size()); ++i) {
        const auto& item = parts[i];
        if (!item.id || Contains(excluded, item.id)) continue;
        excluded.push_back(item.id);
        result.push_back(i);
        ++result[0];
        rawMask |= item.mask;
    }
    const auto conflictMask = rawMask & 2142189872u;
    for (std::size_t i = 0; i < originals.size(); ++i) {
        const auto& item = originals[i];
        if (!item.id || Contains(excluded, item.id)) continue;
        excluded.push_back(item.id);
        const bool visibleSlot = (item.mask & 6287u) != 0;
        if (hideAccessories && !diagnostics && !visibleSlot) continue;
        const bool head = replaceHead && (item.mask & 6147u);
        const bool remove = head || (item.mask & conflictMask) ||
            (replaceBody && item.armored && (item.mask & 2142222640u));
        if (!remove) continue;
        if (!head && (item.mask & rawMask)) {
            ++result[2];
        } else if (!hideAccessories || visibleSlot) {
            result.push_back(static_cast<std::int32_t>(i));
            ++result[1];
        }
    }
    return result;
}
}
