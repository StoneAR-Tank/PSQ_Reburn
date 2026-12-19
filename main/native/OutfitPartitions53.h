#pragma once

#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace psq::outfit53 {
// Sparse read-only NIF view for startup classification. Keep block indices,
 // partition metadata and root references intact for the validating reader.
template<class Read>
std::vector<unsigned char> metadata18(unsigned length,Read read){
    using Bytes=std::vector<unsigned char>;
    if(length<64||length>64u*1024*1024)return {};
    try{
        Bytes b;
        unsigned pos=0;
        auto need=[&](unsigned n){
            if(n>length-pos)throw false;
            if(pos+n>b.size()){
                auto old=unsigned(b.size());
                unsigned end=pos+n;
                if(end>4u*1024*1024)throw false;
                if(end+4096<length)end+=4096;
                b.resize(end);
                if(!read(old,b.data()+old,end-old))throw false;
            }
            pos+=n;
        };
        auto num=[&](unsigned n=4){need(n);unsigned v=0;std::memcpy(&v,b.data()+pos-n,n);return v;};
        need(unsigned(std::string_view("Gamebryo File Format, Version 20.2.0.7\n").size())+9);
        unsigned count=num();if(!count||count>65535)return {};
        need(4);
        for(int i=0;i<3;++i)need(num(1));
        std::vector<bool> keep(num(2));
        for(unsigned i=0;i<keep.size();++i){
            auto n=num();need(n);
            std::string_view type(reinterpret_cast<char*>(b.data()+pos-n),n);
            keep[i]=type=="BSShaderTextureSet"||type=="NiStringExtraData"||type=="BSDismemberSkinInstance";
        }
        std::vector<unsigned> ids(count),sizes(count);
        for(auto& id:ids){id=num(2);if(id>=keep.size())return {};}
        const auto table=pos;
        for(auto& n:sizes)n=num();
        auto strings=num();need(4);
        if(strings>1000000)return {};
        for(unsigned i=0;i<strings;++i)need(num());
        auto groups=num();if(groups>length/4)return {};
        need(groups*4);
        b.resize(pos);
        auto append=[&](unsigned size){
            auto old=b.size();
            if(size>length-pos||size>4u*1024*1024)return false;
            b.resize(old+size);
            return !size||read(pos,b.data()+old,size);
        };
        for(unsigned i=0;i<count;++i){
            auto size=sizes[i];if(size>length-pos)return {};
            if(!keep[ids[i]])std::memset(b.data()+table+4*i,0,4);
            else if(!append(size))return {};
            pos+=size;
        }
        if(!append(length-pos))return {};
        return b;
    }catch(bool){return {};}
}
using PartitionMap = std::pair<unsigned, unsigned>;
// Optional read-only metadata for selecting a matched alternate. The
// returned views live only as long as the caller's input bytes.
struct ModelLinks {
    std::vector<std::string_view> tri, shapes;
    std::uint32_t slots{};
    bool otherSlot{};
};
struct PartitionReport {
    unsigned blocks{};
    unsigned partitions{};
    unsigned changed{};
};

// Only the explicitly named dismember partition IDs are rewritten. Apply all
// mappings to the original values, so 44->32 and 32->45 cannot cascade.
// Rigid accessories and BSSkin meshes have no dismember fields to rewrite.
// For these valid files an unchanged result is successful with partitions=0.
inline bool Remap(std::vector<unsigned char>& bytes,
                  std::span<const PartitionMap> mapping,
                  PartitionReport* report = nullptr, std::vector<std::string_view>* physics = nullptr,
                  ModelLinks* links=nullptr) {
    struct Reader {
        std::span<const unsigned char> bytes;
        std::size_t pos{};
        std::span<const unsigned char> take(std::size_t size) {
            if (size > bytes.size() - pos) throw false;
            auto value = bytes.subspan(pos, size);
            pos += size;
            return value;
        }
        std::uint32_t number(unsigned size) {
            auto octets = take(size);
            std::uint32_t value = 0;
            for (unsigned i = 0; i < size; ++i)
                value |= std::uint32_t(octets[i]) << (8 * i);
            return value;
        }
        void reference(unsigned count) {
            const auto index = number(4);
            if (index != 0xffffffffu && index >= count) throw false;
        }
    };
    if (report) *report = {};
    if (links) *links={};
    ModelLinks metadata;
    // Conflicting rules are configuration errors. Exact duplicates are harmless.
    for (unsigned i = 0; i < mapping.size(); ++i) {
        if (mapping[i].first > 65535 || mapping[i].second > 65535) return false;
        for (unsigned j = 0; j < i; ++j)
            if (mapping[i].first == mapping[j].first && mapping[i].second != mapping[j].second)
                return false;
    }
    try {
        Reader file{bytes};
        constexpr std::string_view signature = "Gamebryo File Format, Version 20.2.0.7\n";
        const auto magic = file.take(signature.size());
        if (std::memcmp(magic.data(), signature.data(), magic.size()) ||
            file.number(4) != 0x14020007 || file.number(1) != 1 || file.number(4) != 12) return false;
        const auto count = file.number(4);
        const auto bethesda = file.number(4);
        if (!count || count > 65535 || (bethesda != 83 && bethesda != 100)) return false;
        for (unsigned i = 0; i < 3; ++i) file.take(file.number(1));
        const auto types = file.number(2);
        std::vector<bool> dismember(types),extra(types),triShape(links?types:0);
        for (unsigned i = 0; i < types; ++i) {
            auto type = file.take(file.number(4));
            extra[i] = std::string_view(reinterpret_cast<const char*>(type.data()), type.size()) == "NiStringExtraData";
            if(links)triShape[i]=std::string_view(reinterpret_cast<const char*>(type.data()),type.size())=="BSTriShape";
            dismember[i] = std::string_view(reinterpret_cast<const char*>(type.data()), type.size()) ==
                "BSDismemberSkinInstance";
        }
        std::vector<unsigned> ids(count), sizes(count);
        for (auto& id : ids) {
            id = file.number(2);
            if (id >= types) return false;
        }
        for (auto& size : sizes) size = file.number(4);
        const auto strings = file.number(4);
        file.number(4); // maximum string length
        if (strings > bytes.size()/4 || strings>1000000) return false;
        std::vector<std::string_view> names;
        if(physics||links) names.reserve(strings);
        for (unsigned i = 0; i < strings; ++i) {
            auto value=file.take(file.number(4));
            if(physics||links) names.emplace_back(reinterpret_cast<const char*>(value.data()),value.size());
        }
        file.take(std::uint64_t(file.number(4)) * 4); // group sizes

        std::vector<std::pair<std::size_t, unsigned>> edits;
        PartitionReport result;
        for (unsigned i = 0; i < count; ++i) {
            const auto start = file.pos;
            Reader block{file.take(sizes[i])};
            if(links&&triShape[ids[i]]){
                const auto index=block.number(4);
                if(index>=strings)return false;
                metadata.shapes.push_back(names[index]);
            }
            if((physics||links) && extra[ids[i]]) {
                const auto name=block.number(4),value=block.number(4);
                if(links&&name<strings&&names[name]=="BODYTRI"){
                    if(value>=strings)return false;
                    metadata.tri.push_back(names[value]);
                }
                if(physics && name<strings && names[name].starts_with("HDT Skinned Mesh Physics Object")) {
                    if(value>=strings)return false;
                    physics->push_back(names[value]);
                }
            }
            if (!dismember[ids[i]]) continue;
            ++result.blocks;
            for (unsigned j = 0; j < 3; ++j) block.reference(count);
            const auto bones = block.number(4);
            for (unsigned j = 0; j < bones; ++j) block.reference(count);
            const auto partitions = block.number(4);
            if (std::uint64_t(partitions) * 4 != block.bytes.size() - block.pos) return false;
            result.partitions += partitions;
            for (unsigned j = 0; j < partitions; ++j) {
                block.take(2); // flags
                const auto offset = block.pos;
                const auto original = block.number(2);
                if(links){
                    if(original>=30 && original<62)metadata.slots|=1u<<(original-30);
                    else metadata.otherSlot=true;
                }
                for (const auto& [from, to] : mapping) {
                    if (original != from) continue;
                    if (from != to) edits.emplace_back(start + offset, to);
                    break;
                }
            }
        }
        const auto roots = file.number(4);
        if (std::uint64_t(roots) * 4 != file.bytes.size() - file.pos) return false;
        for (unsigned i = 0; i < roots; ++i) file.reference(count);
        // Commit only after the complete table, target records and footer pass.
        for (const auto& [offset, slot] : edits) {
            bytes[offset] = static_cast<unsigned char>(slot);
            bytes[offset + 1] = static_cast<unsigned char>(slot >> 8);
        }
        result.changed = static_cast<unsigned>(edits.size());
        if (report) *report = result;
        if (links) *links=std::move(metadata);
        return true;
    } catch (bool) { return false; }
}
}
