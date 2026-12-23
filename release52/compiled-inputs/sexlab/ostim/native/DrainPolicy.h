#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>

namespace psq::drain {
inline constexpr std::uint32_t cosaveRecord = 'PRLV';
inline constexpr float minMultiplier = 0.25f;
inline constexpr float maxMultiplier = 5.0f;
inline constexpr float defaultMultiplier = 1.0f;
inline constexpr float stepMultiplier = 0.25f;

// Default ON so high-rank lethality does not accidentally kill lovers/thralls.
inline std::atomic_bool protectLoved{true};
// Lock-free mirror of the quest's DrainValueMultipliers property for tasklet natives.
inline std::atomic<float> cachedMultiplier{defaultMultiplier};

inline void resetState() noexcept {
    protectLoved.store(true, std::memory_order_relaxed);
    cachedMultiplier.store(defaultMultiplier, std::memory_order_relaxed);
}

inline float sanitizeMultiplier(float value) noexcept {
    if (!std::isfinite(value) || value <= 0.f) return defaultMultiplier;
    return std::clamp(value, minMultiplier, maxMultiplier);
}

inline float syncCachedMultiplier(float value) noexcept {
    const float clean = sanitizeMultiplier(value);
    cachedMultiplier.store(clean, std::memory_order_relaxed);
    return clean;
}

inline float sampleCurve(const std::array<float, 10>& table, float rank) noexcept {
    if (!std::isfinite(rank) || rank <= 1.f) return table[0];
    if (rank >= 10.f) return table[9];
    const float clamped = std::clamp(rank, 1.f, 10.f);
    const auto low = static_cast<std::size_t>(clamped) - 1;
    const auto high = (std::min)(low + 1, std::size_t{9});
    const float frac = clamped - static_cast<float>(low + 1);
    return table[low] + (table[high] - table[low]) * frac;
}

// Nonlinear boost applied ON TOP of the incoming linear SuccubusRank factor.
// Combined effective multiplier vs Rank 1:
//   R1: 1.00x, R2: 2.20x, R3: 3.60x, R4: 5.40x, R5: 7.50x,
//   R6: 10.02x, R7: 13.02x, R8: 16.48x, R9: 20.97x, R10: 26.00x
inline float rankBoost(float rank) noexcept {
    static constexpr std::array<float, 10> kBoost{
        1.00f, 1.10f, 1.20f, 1.35f, 1.50f,
        1.67f, 1.86f, 2.06f, 2.33f, 2.60f
    };
    return sampleCurve(kBoost, rank);
}

// Additional target-health percentage lethality added to deferred drain damage.
// Gentle at ranks 1-3, noticeably stronger at 6+, overwhelming at 8-10.
inline float rankHpPercent(float rank) noexcept {
    static constexpr std::array<float, 10> kHpPct{
        0.00f, 0.00f, 0.10f, 0.20f, 0.30f,
        0.45f, 0.60f, 0.80f, 1.00f, 1.25f
    };
    return sampleCurve(kHpPct, rank);
}

// Minimum arousal multiplier floor when UseArousalAtDrain is enabled.
// Replaces the flat 0.10x floor so high-rank succubi are not crippled by low target arousal.
inline float arousalFloor(float rank) noexcept {
    static constexpr std::array<float, 10> kFloor{
        0.15f, 0.25f, 0.35f, 0.45f, 0.55f,
        0.68f, 0.80f, 0.90f, 1.00f, 1.00f
    };
    return sampleCurve(kFloor, rank);
}

inline float adjustArousal(float amount, float arousal, float rank) noexcept {
    if (!std::isfinite(amount)) return 0.f;
    if (!std::isfinite(arousal) || arousal < 0.f) return amount;
    const float raw = (arousal * arousal) / 10000.f;
    return amount * (std::max)(arousalFloor(rank), raw);
}

inline float scaledDamage(float baseAmount, float targetHealth, float rank, float userMult) noexcept {
    if (!std::isfinite(baseAmount) || baseAmount <= 0.f) return 0.f;
    const float mult = sanitizeMultiplier(userMult);
    const float hp = (std::isfinite(targetHealth) && targetHealth > 0.f) ? targetHealth : 0.f;
    const float result = baseAmount * rankBoost(rank) * mult + hp * rankHpPercent(rank) * mult;
    return std::isfinite(result) && result > 0.f ? result : 0.f;
}

struct Settlement {
    float amount{};
    float reward{};
};

inline Settlement settle(float requested, float available, float rank, float experience, float userMult) noexcept {
    if (!std::isfinite(requested) || !std::isfinite(available) ||
        !std::isfinite(rank) || !std::isfinite(experience)) {
        return {0.f, 0.f};
    }
    const float mult = sanitizeMultiplier(userMult);
    const float boost = rankBoost(rank);
    const float scaledReq = requested > 0.f ? requested * boost * mult : 0.f;
    const float amount = (std::max)(0.f, (std::min)(scaledReq, available));
    // Normalize EXP by rankBoost so high-rank drain efficiency doesn't cause runaway EXP inflation.
    const float denom = rank * 100.f * boost;
    const float reward = (rank > 0.f && denom > 0.f) ? (amount / denom) * experience : 0.f;
    return {amount, std::isfinite(reward) && reward > 0.f ? reward : 0.f};
}

inline bool effectiveLethal(bool requestedLethal, bool isLovedOrThrall, bool protect) noexcept {
    return requestedLethal && !(protect && isLovedOrThrall);
}

struct KissTick {
    float healthDamage{};
    float staminaDamage{};
    float energyRemaining{};
    float satietyGain{};
    float magickaRestore{};
    bool kill{};
};

inline constexpr float minKissKillRank = 8.0f;

// 1-second kiss tick HP% lethality: locked to 0% below Rank 8 (only Rank 8+ can kiss-kill).
// R1-7: 0%/s, R8: 8%/s, R9: 12%/s, R10: 16%/s.
inline float kissHpPercent(float rank) noexcept {
    if (!std::isfinite(rank) || rank < minKissKillRank) return 0.f;
    static constexpr std::array<float, 10> kKissHpPct{
        0.00f, 0.00f, 0.00f, 0.00f, 0.00f,
        0.00f, 0.00f, 0.08f, 0.12f, 0.16f
    };
    return sampleCurve(kKissHpPct, rank);
}

inline KissTick computeKissTick(
    float targetHealth, float targetMaxHealth, float availableEnergy,
    float rank, float userMult, bool allowKill, bool isLovedOrThrall, bool protect) noexcept
{
    if (!std::isfinite(targetHealth) || targetHealth <= 0.f || !std::isfinite(rank) || rank <= 0.f) {
        return {};
    }
    const float mult = sanitizeMultiplier(userMult);
    const float avail = (std::isfinite(availableEnergy) && availableEnergy > 0.f) ? availableEnergy : 0.f;
    const float maxHp = (std::isfinite(targetMaxHealth) && targetMaxHealth > 0.f)
        ? (std::max)(targetMaxHealth, targetHealth) : targetHealth;
    const bool rankAllowsKissKill = rank >= minKissKillRank;
    const bool lethal = rankAllowsKissKill && effectiveLethal(allowKill, isLovedOrThrall, protect);

    // Base energy drain per 1-second tick: Rank * 6.0 * rankBoost(rank) * mult.
    const float energyReq = rank * 6.0f * rankBoost(rank) * mult;
    // Kiss HP drain is gentler than sex drain: 0.5x flat energy drain + Rank 8+ max-HP%.
    const float hpPctDmg = maxHp * kissHpPercent(rank) * mult;

    if (!lethal) {
        const float energyTaken = (std::min)(energyReq, avail);
        if (energyTaken <= 0.f) return {0.f, 0.f, avail, 0.f, 0.f, false};
        const float safeHpBudget = (std::max)(0.f, targetHealth - 1.f);
        const float hpDmg = (std::min)(energyTaken * 0.5f, safeHpBudget);
        return {
            hpDmg,
            energyTaken,
            (std::max)(0.f, avail - energyTaken),
            energyTaken,
            energyTaken,
            false
        };
    }

    const float energyTaken = (std::min)(energyReq, avail);
    const float hpDmg = energyReq * 0.5f + hpPctDmg;
    const float appliedHp = (std::min)(hpDmg, targetHealth);
    const float overflow = (std::max)(0.f, energyReq - energyTaken);
    const float lifeSatiety = (std::min)(overflow, appliedHp) * 0.5f;
    const float satiety = energyTaken + lifeSatiety;
    const bool kill = hpDmg >= targetHealth;
    return {
        hpDmg,
        energyReq,
        (std::max)(0.f, avail - energyTaken),
        satiety,
        satiety,
        kill
    };
}

inline const char* pickText(int lang, const char* zhCN, const char* en, const char* ja, const char* zhTW, const char* ko) noexcept {
    const char* table[]{zhCN, en, ja, zhTW, ko};
    return (lang >= 0 && lang < 5) ? table[lang] : zhCN;
}

inline const char* protectLovedLabel(int lang) noexcept {
    return pickText(lang,
        "保护爱人/眷属不被吸死",
        "Protect Lovers & Thralls from Lethal Drain",
        "恋人・眷属を吸収死から保護",
        "保護愛人/眷屬不被吸死",
        "연인/권속 흡수사 방지");
}

inline const char* protectLovedHelp(int lang) noexcept {
    return pickText(lang,
        "开启后，即使允许吸取致死，爱人、配偶与魅魔眷属在性爱与亲吻吸取结算时也至少保留 1 点生命值，不会被吸死。",
        "When enabled, lovers, spouses, and succubus thralls always keep at least 1 Health during sex and kiss drain even if lethal drain is enabled.",
        "有効にすると、吸収による死亡が許可されていても、恋人・配偶者・サキュバス眷属は性行為やキスの吸収時に最低1の体力を残します。",
        "開啟後，即使允許吸取致死，愛人、配偶與魅魔眷屬在性愛與親吻吸取結算時也至少保留 1 點生命值，不會被吸死。",
        "활성화하면 흡수 사망이 켜져 있어도 연인, 배우자 및 서큐버스 권속은 성행위와 키스 흡수 시 최소 체력 1을 유지합니다.");
}

inline const char* multiplierLabel(int lang) noexcept {
    return pickText(lang,
        "吸取效率倍率",
        "Drain Efficiency Multiplier",
        "吸収効率倍率",
        "吸取效率倍率",
        "흡수 효율 배율");
}

inline const char* multiplierHelp(int lang) noexcept {
    return pickText(lang,
        "在魅魔等级自动成长的基础上额外缩放性爱与亲吻吸取效率及致死伤害（默认 1.00，范围 0.25–5.00）。1–3 级偏温和，6 级起显著增强，8–10 级附加高额生命百分比抽干并无视低性欲衰减。",
        "Scales sex and kiss drain efficiency and lethal damage on top of automatic Succubus Rank growth (default 1.00, range 0.25–5.00). Gentle at ranks 1–3, stronger from rank 6, with high HP% lethality and low-arousal resistance at ranks 8–10.",
        "サキュバスランクによる自動成長に上乗せして性行為・キスの吸収効率と致死ダメージを調整します（既定 1.00、範囲 0.25–5.00）。ランク1–3は緩やかで、6以降大幅に強化され、8–10では最大体力割合吸収と低性欲減衰耐性が付きます。",
        "在魅魔等級自動成長的基礎上額外縮放性愛與親吻吸取效率及致死傷害（預設 1.00，範圍 0.25–5.00）。1–3 級偏溫和，6 級起顯著增強，8–10 級附加高額生命百分比抽乾並無視低性慾衰減。",
        "서큐버스 등급 자동 성장에 더해 성행위와 키스 흡수 효율 및 치사 피해를 조절합니다(기본 1.00, 범위 0.25–5.00). 1–3등급은 완만하며 6등급부터 크게 강화되고 8–10등급에서는 높은 체력 비율 흡수와 저욕구 감쇠 내성이 적용됩니다.");
}
}
