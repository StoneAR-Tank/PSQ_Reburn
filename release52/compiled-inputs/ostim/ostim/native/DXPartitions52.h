#pragma once

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include <vector>

namespace psq::dx52 {
// Read only the SSE block table and BSDismemberSkinInstance partition records.
// Shape order, vertex data, BODYTRI, physics, textures and collision proxies remain intact.
inline bool Remap(std::vector<unsigned char>& bytes, unsigned oldSlot, unsigned newSlot) {
    struct Reader {
        std::span<const unsigned char> bytes;
        std::size_t pos{};
        std::uint32_t number(unsigned n) {
            auto value = take(n);
            std::uint32_t out = 0;
            for (unsigned i = 0; i < n; ++i) out |= std::uint32_t(value[i]) << (8 * i);
            return out;
        }
        std::span<const unsigned char> take(std::size_t n) {
            if (n > bytes.size() - pos) throw false;
            auto result = bytes.subspan(pos, n);
            pos += n;
            return result;
        }
    };
    try {
        Reader file{bytes};
        constexpr std::string_view signature = "Gamebryo File Format, Version 20.2.0.7\n";
        const auto magic = file.take(signature.size());
        if (std::memcmp(magic.data(), signature.data(), magic.size()) ||
            file.number(4) != 0x14020007 || file.number(1) != 1 || file.number(4) != 12) return false;
        const auto count = file.number(4);
        if (count > 65535 || file.number(4) != 100) return false;
        for (unsigned i = 0; i < 3; ++i) file.take(file.number(1));
        const auto types = file.number(2);
        std::vector<bool> dismember(types);
        for (unsigned i = 0; i < types; ++i) {
            const auto type = file.take(file.number(4));
            dismember[i] = std::string_view(reinterpret_cast<const char*>(type.data()), type.size()) ==
                "BSDismemberSkinInstance";
        }
        std::vector<unsigned> ids(count), sizes(count);
        for (auto& id : ids) { id = file.number(2); if (id >= types) return false; }
        for (auto& size : sizes) size = file.number(4);
        const auto strings = file.number(4);
        file.number(4);
        for (unsigned i = 0; i < strings; ++i) file.take(file.number(4));
        const auto groups = file.number(4);
        file.take(std::uint64_t(groups) * 4);
        std::vector<std::size_t> edits;
        bool found = false;
        for (unsigned i = 0; i < count; ++i) {
            const auto start = file.pos;
            Reader block{file.take(sizes[i])};
            if (!dismember[ids[i]]) continue;
            block.take(12);
            block.take(std::uint64_t(block.number(4)) * 4); // bones
            const auto partitions = block.number(4);
            if (std::uint64_t(partitions) * 4 != sizes[i] - block.pos) return false;
            for (unsigned j = 0; j < partitions; ++j) {
                block.take(2); // flags
                const auto offset = block.pos;
                const auto slot = block.number(2);
                if (slot == oldSlot) edits.push_back(start + offset);
                found |= slot == oldSlot || slot == newSlot;
            }
        }
        if (!found || bytes.size() - file.pos < 4) return false;
        for (auto offset : edits) {
            bytes[offset] = static_cast<unsigned char>(newSlot);
            bytes[offset + 1] = static_cast<unsigned char>(newSlot >> 8);
        }
        return true;
    } catch (bool) { return false; }
}
}
