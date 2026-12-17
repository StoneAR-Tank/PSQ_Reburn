// SKEE node ABI prefix, matched to local RaceMenuOverrideABI.h and SKEE IPluginInterface.h
#pragma once

#include <type_traits>

namespace psq::ink_compat
{
    // Old SKSE BSFixedString crosses the DLL boundary as a trivial pointer-
    // sized value. CommonLib BSFixedString has a destructor and is passed
    // INDIRECTLY by MSVC x64, despite having the same sizeof. Keep its owning
    // temporary alive at the call site and pass only this trivial borrowed ABI.
    struct LegacyNodeName final
    {
        const char* data{};

        template <class OwningString>
        LegacyNodeName(const OwningString& value) noexcept : data(value.c_str()) {}
    };
    static_assert(sizeof(LegacyNodeName) == sizeof(const char*));
    static_assert(std::is_trivially_copyable_v<LegacyNodeName>);
    static_assert(std::is_trivially_destructible_v<LegacyNodeName>);
    static_assert(std::is_standard_layout_v<LegacyNodeName>);
}

#include <cctype>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace RE { class TESObjectREFR; class TESObjectARMO; class TESObjectARMA; class NiAVObject; class BGSTextureSet; }

// Shared ABI declarations only. Face skin and paint have separate state and policy.
namespace psq::ink_abi
{
    using psq::ink_compat::LegacyNodeName;
    class IPluginInterface
    {
    public:
        virtual ~IPluginInterface() = default;
        virtual std::uint32_t GetVersion() {std::abort();}
        virtual void Revert() {std::abort();}
    };

    class LegacyFixedString final
    {
    public:
        LegacyFixedString() : hash_(HashLower(value_)) {}
        explicit LegacyFixedString(const std::string_view value) : value_(value), hash_(HashLower(value_)) {}
        [[nodiscard]] const char* c_str() const noexcept { return value_.c_str(); }

    private:
        [[nodiscard]] static std::size_t HashLower(const std::string_view value) noexcept
        {
            std::size_t result = 14695981039346656037ULL;
            for (const auto character : value) {
                result ^= static_cast<unsigned char>(std::tolower(
                    static_cast<unsigned char>(character)));
                result *= 1099511628211ULL;
            }
            return result;
        }

        // Exact RaceMenu 0.4.16 SKEEFixedString data layout.
        std::string value_;
        std::size_t hash_{};
    };

    struct LegacyOverrideVariant final
    {
        enum : std::uint8_t
        {
            kTypeNone = 0,
            kTypeIdentifier = 1,
            kTypeString = 2,
            kTypeInt = 3,
            kTypeFloat = 4,
            kTypeBool = 5
        };

        union Value
        {
            std::int32_t i;
            std::uint32_t u;
            float f;
            bool b;
            void* p;
        };

        std::uint16_t key{};
        std::uint8_t type{ kTypeNone };
        std::int8_t index{ -1 };
        Value data{};
        std::shared_ptr<LegacyFixedString> string;

        [[nodiscard]] static LegacyOverrideVariant String(const std::uint16_t key,
            const std::uint8_t index, const std::string_view value)
        {
            LegacyOverrideVariant result;
            result.key = key;
            result.type = kTypeString;
            result.index = static_cast<std::int8_t>(index);
            result.data.p = nullptr;
            result.string = std::make_shared<LegacyFixedString>(value);
            return result;
        }

        [[nodiscard]] static LegacyOverrideVariant Int(const std::uint16_t key,
            const std::uint8_t index, const std::int32_t value) noexcept
        {
            LegacyOverrideVariant result;
            result.key = key;
            result.type = kTypeInt;
            result.index = static_cast<std::int8_t>(index);
            result.data.i = value;
            return result;
        }

        [[nodiscard]] static LegacyOverrideVariant Float(const std::uint16_t key,
            const std::uint8_t index, const float value) noexcept
        {
            LegacyOverrideVariant result;
            result.key = key;
            result.type = kTypeFloat;
            result.index = static_cast<std::int8_t>(index);
            result.data.f = value;
            return result;
        }
    };

    static_assert(sizeof(LegacyFixedString) == 40U);
    static_assert(sizeof(LegacyOverrideVariant) == 32U);

    // RaceMenu v1 exposes the concrete OverrideInterface. The reserved entries
    // below intentionally mirror its exact 0.4.16 virtual order up to the node
    // operations BCNG uses. Names and signatures of unused entries are local;
    // their slots are never invoked.
    class IOverrideInterfaceV1 : public IPluginInterface
    {
    public:
        virtual void ReservedSave() {std::abort();}
        virtual void ReservedLoad() {std::abort();}
        virtual void ReservedLoadOverrides() {std::abort();}
        virtual void ReservedLoadNodeOverrides() {std::abort();}
        virtual void ReservedLoadWeaponOverrides() {std::abort();}
        virtual void ReservedAddRawOverride() {std::abort();}
        virtual void ReservedAddOverride() {std::abort();}
        virtual void ReservedAddRawNodeOverride() {std::abort();}
        virtual void AddNodeOverride(RE::TESObjectREFR*, bool, LegacyNodeName,
            LegacyOverrideVariant&) {std::abort();}
        virtual void ReservedSetArmorAddonProperty() {std::abort();}
        virtual void ReservedGetArmorAddonProperty() {std::abort();}
        virtual void SetNodeProperty(RE::TESObjectREFR*, LegacyNodeName,
            LegacyOverrideVariant*, bool) {std::abort();}
        virtual void GetNodeProperty(RE::TESObjectREFR*, bool, LegacyNodeName,
            LegacyOverrideVariant*) {std::abort();}
        virtual void ReservedHasArmorAddonNode() {std::abort();}
        virtual void ReservedApplyNodeOverrides() {std::abort();}
        virtual void ReservedApplyOverrides() {std::abort();}
        virtual void ReservedRemoveAllOverrides() {std::abort();}
        virtual void ReservedRemoveAllReferenceOverrides() {std::abort();}
        virtual void ReservedRemoveAllArmorOverrides() {std::abort();}
        virtual void ReservedRemoveAllArmorAddonOverrides() {std::abort();}
        virtual void ReservedRemoveAllArmorAddonNodeOverrides() {std::abort();}
        virtual void ReservedRemoveArmorAddonOverride() {std::abort();}
        virtual void ReservedRemoveAllNodeOverrides() {std::abort();}
        virtual void ReservedRemoveAllReferenceNodeOverrides() {std::abort();}
        virtual void ReservedRemoveAllNodeNameOverrides() {std::abort();}
        virtual void RemoveNodeOverride(RE::TESObjectREFR*, bool, LegacyNodeName,
            std::uint16_t, std::uint8_t) {std::abort();}
        virtual void ReservedGetOverride() {std::abort();}
        virtual LegacyOverrideVariant* GetNodeOverride(RE::TESObjectREFR*, bool,
            LegacyNodeName, std::uint16_t, std::uint8_t) {std::abort();}
    };

    // Public wrapper ABI used by Overlay/Override v2 releases.
    class IOverrideInterfaceV2 : public IPluginInterface
    {
    public:
        class GetVariant
        {
        public:
            virtual void Int(std::int32_t) {std::abort();}
            virtual void Float(float) {std::abort();}
            virtual void String(const char*) {std::abort();}
            virtual void Bool(bool) {std::abort();}
            virtual void TextureSet(const RE::BGSTextureSet*) {std::abort();}
        };
        class SetVariant
        {
        public:
            enum class Type { None, Int, Float, String, Bool, TextureSet };
            virtual Type GetType() { return Type::None; }
            virtual std::int32_t Int() { return 0; }
            virtual float Float() { return 0.0F; }
            virtual const char* String() { return nullptr; }
            virtual bool Bool() { return false; }
            virtual RE::BGSTextureSet* TextureSet() { return nullptr; }
        };

        virtual bool HasArmorAddonNode(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, bool) {std::abort();}
        virtual bool HasArmorOverride(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t) {std::abort();}
        virtual void AddArmorOverride(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t, SetVariant&) {std::abort();}
        virtual bool GetArmorOverride(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t, GetVariant&) {std::abort();}
        virtual void RemoveArmorOverride(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t) {std::abort();}
        virtual void SetArmorProperties(RE::TESObjectREFR*, bool) {std::abort();}
        virtual void SetArmorProperty(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t, SetVariant&, bool) {std::abort();}
        virtual bool GetArmorProperty(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*, std::uint16_t, std::uint8_t, GetVariant&) {std::abort();}
        virtual void ApplyArmorOverrides(RE::TESObjectREFR*, RE::TESObjectARMO*, RE::TESObjectARMA*, RE::NiAVObject*, bool) {std::abort();}
        virtual void RemoveAllArmorOverrides() {std::abort();}
        virtual void RemoveAllArmorOverridesByReference(RE::TESObjectREFR*) {std::abort();}
        virtual void RemoveAllArmorOverridesByArmor(RE::TESObjectREFR*, bool, RE::TESObjectARMO*) {std::abort();}
        virtual void RemoveAllArmorOverridesByAddon(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*) {std::abort();}
        virtual void RemoveAllArmorOverridesByNode(RE::TESObjectREFR*, bool, RE::TESObjectARMO*, RE::TESObjectARMA*, const char*) {std::abort();}
        virtual bool HasNodeOverride(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t) {std::abort();}
        virtual void AddNodeOverride(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t, SetVariant&) {std::abort();}
        virtual bool GetNodeOverride(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t, GetVariant&) {std::abort();}
        virtual void RemoveNodeOverride(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t) {std::abort();}
        virtual void SetNodeProperties(RE::TESObjectREFR*, bool) {std::abort();}
        virtual void SetNodeProperty(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t, SetVariant&, bool) {std::abort();}
        virtual bool GetNodeProperty(RE::TESObjectREFR*, bool, const char*, std::uint16_t, std::uint8_t, GetVariant&) {std::abort();}
    };
}
