#pragma once
#include <algorithm>
#include <cmath>
#include <deque>
#include <mutex>
#include <vector>
#include <cstdint>
#include <limits>
#include <utility>

// A single OStim native climax notification becomes one immutable receipt.
// Wakeups and Papyrus mod-event echoes never create a receipt.
namespace psq::npc {
struct Receipt {
    int ticket{};
    int thread{};
    int donor{};
    std::vector<int> partners;
};
inline void addPartner(Receipt& r, int actor) {
    if(actor&&actor!=r.donor&&std::find(r.partners.begin(),r.partners.end(),actor)==r.partners.end())
        r.partners.push_back(actor);
}
class Receipts {
public:
    std::uint64_t generation() {
        std::scoped_lock lock(mutex_);
        return generation_;
    }
    int push(Receipt event, std::uint64_t generation) {
        std::scoped_lock lock(mutex_);
        if (generation != generation_) return 0;
        event.ticket = nextID();
        pending_.push_back(std::move(event));
        return claim();
    }
    int wake() {
        std::scoped_lock lock(mutex_);
        return claim();
    }
    void dispatchFailed(int worker) {
        std::scoped_lock lock(mutex_);
        if (worker == worker_ && !active_) worker_ = 0;
    }
    Receipt next(int worker) {
        std::scoped_lock lock(mutex_);
        if (!worker || worker != worker_ || active_) return {};
        if (pending_.empty()) {
            worker_ = 0;
            return {};
        }
        auto receipt = std::move(pending_.front());
        pending_.pop_front();
        active_ = receipt.ticket;
        return receipt;
    }
    bool current(int worker, int ticket) {
        std::scoped_lock lock(mutex_);
        return worker && worker == worker_ && ticket && ticket == active_;
    }
    bool finish(int worker, int ticket, float transferred) {
        std::scoped_lock lock(mutex_);
        if (!worker || worker != worker_ || !ticket || ticket != active_) return false;
        active_ = 0;
        if (!std::isfinite(transferred) || !(transferred > 0)) return false;
        ++paid_;
        return true;
    }
    unsigned paid() {
        std::scoped_lock lock(mutex_);
        return paid_;
    }
    void reset() {
        std::scoped_lock lock(mutex_);
        pending_.clear();
        worker_ = active_ = 0;
        ++generation_;
        paid_ = 0;
    }
private:
    int nextID() {
        if (id_ == (std::numeric_limits<int>::max)()) id_ = 0;
        return ++id_;
    }
    int claim() {
        if (worker_ || pending_.empty()) return 0;
        return worker_ = nextID();
    }
    std::mutex mutex_;
    std::deque<Receipt> pending_;
    int id_{}, worker_{}, active_{};
    unsigned paid_{};
    std::uint64_t generation_{};
};
}

