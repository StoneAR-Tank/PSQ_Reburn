#pragma once
#include <array>
#include <cstdint>
#include <limits>

namespace psq::entry {
// Positive action IDs form the API with the effect script. Only this table
// defines execution order. Zero is both the start acknowledgement and Done.
enum class Step : std::int32_t {
    done, snapshot, commit, primary, appearance, accessories, finish
};
inline constexpr std::array order{Step::snapshot, Step::commit, Step::primary,
                                  Step::appearance, Step::accessories, Step::finish};
class Flow {
public:
    explicit Flow(std::int32_t seed = 0) : serial_(seed) {}
    std::int32_t Begin(std::int32_t owner, std::int32_t load) {
        // Keep the last key even after completion/cancellation. A delayed
        // Begin from the same operation must never start a second charge.
        if (owner <= 0 || load < 0 || load < load_ || (load == load_ && owner <= owner_))
            return -1;
        owner_ = owner;
        load_ = load;
        serial_ = serial_ == (std::numeric_limits<std::int32_t>::max)() ? 1 : serial_ + 1;
        ticket_ = serial_;
        issued_ = 0;
        return ticket_;
    }
    std::int32_t Advance(std::int32_t ticket, std::int32_t owner,
                         std::int32_t load, std::int32_t completed) {
        if (ticket <= 0 || ticket != ticket_ || owner != owner_ || load != load_)
            return -1;
        const auto expected = issued_ ? order[issued_ - 1] : Step::done;
        if (static_cast<std::int32_t>(expected) != completed)
            return -1;
        if (issued_ == order.size()) {
            ticket_ = 0;
            return 0;
        }
        return static_cast<std::int32_t>(order[issued_++]);
    }
    void Cancel(std::int32_t ticket) {
        if (ticket == ticket_) ticket_ = 0;
    }
    void Reset() {
        ticket_ = 0;
        owner_ = load_ = -1;
        issued_ = 0;
    }
private:
    std::int32_t serial_{}, ticket_{}, owner_{-1}, load_{-1};
    std::size_t issued_{};
};
}
