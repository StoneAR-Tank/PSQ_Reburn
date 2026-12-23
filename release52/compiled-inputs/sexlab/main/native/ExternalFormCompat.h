#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace psq::externalForm {

inline constexpr std::uint32_t cosaveRecord = 'EXFM';

constexpr char asciiLower(char c) noexcept {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

constexpr bool containsIgnoreCase(std::string_view haystack, std::string_view needle) noexcept {
    if (needle.empty()) return true;
    if (needle.size() > haystack.size()) return false;
    for (std::size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
        bool match = true;
        for (std::size_t j = 0; j < needle.size(); ++j) {
            if (asciiLower(haystack[i + j]) != asciiLower(needle[j])) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

constexpr bool isKnownExternalEditorId(std::string_view editorId) noexcept {
    if (editorId.empty()) return false;
    constexpr std::array<std::string_view, 8> tokens{
        "Lich",
        "Werewolf",
        "Werebear",
        "VampireBeast",
        "VampireLord",
        "DragonAvatar",
        "FeralDragon",
        "Gargoyle"
    };
    for (auto token : tokens) {
        if (containsIgnoreCase(editorId, token)) return true;
    }
    return false;
}

constexpr bool isHumanoidVampireEditorId(std::string_view editorId) noexcept {
    return !editorId.empty() &&
           containsIgnoreCase(editorId, "Vampire") &&
           !isKnownExternalEditorId(editorId);
}

struct RaceSignals {
    bool isVanillaBeast{};
    bool isKnownExternalEditorId{};
    bool isVanillaHumanoid{};
    bool isRaceCompatPaired{};
    bool isPlayable{};
    bool hasActorTypeNPC{};
    bool hasVampireKeyword{};
    bool hasHumanoidVampireEditorId{};
};

// Distinguishes temporary full-form external transformations (Werewolf, Vampire Lord /
// VLrn, Undeath / Path of Transcendence Lich, Feral Dragon Avatar, generic non-playable
// transform races) from normal playable races and normal/custom humanoid vampire races.
constexpr bool isExternalTransformRace(const RaceSignals& s) noexcept {
    if (s.isVanillaBeast) return true;
    if (s.isVanillaHumanoid || s.isRaceCompatPaired) return false;
    if (s.isPlayable) return false;
    if (s.isKnownExternalEditorId) return true;
    if (s.hasActorTypeNPC && (s.hasVampireKeyword || s.hasHumanoidVampireEditorId)) return false;
    return true;
}

enum class Phase { idle, suspended, recovering, pending, issued, entering };

class StateMachine {
public:
    Phase phase() const noexcept { return phase_; }
    bool needsPump() const noexcept { return phase_ == Phase::suspended || phase_ == Phase::pending; }
    unsigned generation() const noexcept { return generation_; }

    void reset() noexcept {
        ++generation_;
        phase_ = Phase::idle;
        owner_ = epoch_ = -1;
        request_ = 0;
    }

    std::uint8_t cosaveValue() const noexcept {
        if (phase_ == Phase::suspended || phase_ == Phase::recovering) return 1;
        return phase_ == Phase::pending ? 2 : 0; // An issued request must never be replayed.
    }
    void restoreFromCosave(std::uint8_t value) noexcept {
        reset();
        if (value == 1) phase_ = Phase::suspended;
        if (value == 2) phase_ = Phase::pending;
    }

    bool suspend(bool wasTransformed) noexcept {
        if (phase_ == Phase::suspended || (!wasTransformed && phase_ == Phase::idle)) return false;
        reset();
        phase_ = Phase::suspended;
        return true;
    }
    bool claimRecovery(int result) noexcept {
        if (phase_ != Phase::suspended) return false;
        if (result == 2) phase_ = Phase::recovering;
        if (result == 1) phase_ = Phase::pending;
        return phase_ == Phase::pending;
    }
    int issue(int serial) noexcept {
        if (!needsPump() || serial <= 0) return 0;
        phase_ = Phase::issued;
        return request_ = serial;
    }
    bool issued(int serial) const noexcept {
        return phase_ == Phase::issued && serial > 0 && serial == request_;
    }
    void deferUntilLanding(int serial) noexcept {
        if (!issued(serial)) return;
        request_ = 0;
        phase_ = Phase::pending;
    }
    void skip(int serial) noexcept { if (issued(serial)) reset(); }
    void close(int serial) noexcept {
        if (serial > 0 && serial == request_ && (phase_ == Phase::issued || phase_ == Phase::entering)) reset();
    }
    bool open(int direction, int owner, int epoch, bool recoveryExit, int serial) noexcept {
        if (serial != 0) {
            if (!issued(serial) || direction != 1) { skip(serial); return false; }
            phase_ = Phase::entering;
        } else if (phase_ == Phase::recovering && recoveryExit && direction == 2 && owner_ < 0) {
            // The regular exit spell owns this specific recovery.
        } else {
            if (phase_ != Phase::idle && !(phase_ == Phase::suspended && recoveryExit)) reset();
            return true;
        }
        owner_ = owner;
        epoch_ = epoch;
        return true;
    }
    bool isFree(int owner, int epoch) const noexcept {
        return phase_ == Phase::entering && owner >= 0 && owner == owner_ && epoch == epoch_;
    }
    bool ownsFinish(int direction, int owner, int epoch) const noexcept {
        // Entry completion belongs exclusively to CloseTicket(request), never to a timeline notification.
        return direction == 2 && phase_ == Phase::recovering && owner >= 0 && owner == owner_ && epoch == epoch_;
    }
    bool finish(unsigned generation, int direction, int owner, int epoch, bool ok) noexcept {
        if (generation != generation_ || !ownsFinish(direction,owner,epoch)) return false;
        reset();
        if (ok && direction == 2) phase_ = Phase::pending;
        return phase_ == Phase::pending;
    }
private:
    Phase phase_{Phase::idle};
    unsigned generation_{};
    int owner_{-1}, epoch_{-1}, request_{};
};

}  // namespace psq::externalForm
