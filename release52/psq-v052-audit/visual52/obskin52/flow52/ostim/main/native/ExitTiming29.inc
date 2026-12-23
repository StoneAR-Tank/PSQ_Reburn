namespace exitTiming29 {
using Clock = std::chrono::steady_clock;
using Time = Clock::time_point;
using Duration = Clock::duration;

// One player exit. Each boundary closes one wall-clock interval and opens the
// next. The native return spans yields, including equipment confirmations.
struct Trace {
    int ticket, owner, epoch;
    Time boundary;
    int phase{1};
    std::array<Duration, 7> phases{};
    std::optional<Time> gearStart, returnStart, returnEnd;

    void Advance(int next, Time now) {
        phases[phase] += now - boundary;
        if (next == 3) gearStart = now;
        boundary = now;
        phase = next;
    }

    std::array<Duration, 4> GearIntervals() const {
        if (!gearStart || !returnStart) return {Duration{}, Duration{}, Duration{}, phases[3]};
        const auto gearEnd = *gearStart + phases[3];
        const auto end = returnEnd.value_or(gearEnd);
        return {*returnStart - *gearStart, end - *returnStart, gearEnd - end, Duration{}};
    }
};

std::mutex traceLock;
std::optional<Trace> active;

void Reset() {
    std::scoped_lock guard(traceLock);
    active.reset();
}

void Begin(int ticket, int owner, int epoch, bool enabled) {
    std::scoped_lock guard(traceLock);
    active.reset();
    if (enabled) active.emplace(Trace{ticket, owner, epoch, Clock::now()});
}

void Boundary(int ticket, int owner, int epoch, int next) {
    std::optional<Trace> finished;
    int last = 0;
    {
        std::scoped_lock guard(traceLock);
        if (!active || active->ticket != ticket || active->owner != owner || active->epoch != epoch) return;
        last = active->phase;
        active->Advance(next, Clock::now());
        if (next > 0) return;
        finished = std::exchange(active, std::nullopt);
    }
    const auto& trace = *finished;
    const auto& p = trace.phases;
    const auto gear = trace.GearIntervals();
    const auto ms = [](Duration d){return std::chrono::duration<double, std::milli>(d).count();};
    SKSE::log::info("[PSQ-PERF] exit.phases29 owner={} epoch={} ticket={} outcome={} lastPhase={} effectsMs={:.1f} appearanceMs={:.1f} beforeReturnMs={:.1f} nativeReturnMs={:.1f} afterReturnMs={:.1f} unsplitGearMs={:.1f} bodySettleMs={:.1f} hairMs={:.1f} finishMs={:.1f} stageTotalMs={:.1f}",
        owner, epoch, ticket, next == 0 ? "complete" : "interrupted", last, ms(p[1]), ms(p[2]),
        ms(gear[0]), ms(gear[1]), ms(gear[2]), ms(gear[3]), ms(p[4]), ms(p[5]), ms(p[6]),
        ms(p[1] + p[2] + p[3] + p[4] + p[5] + p[6]));
}

class ReturnSpan {
public:
    ReturnSpan(int owner, int epoch) {
        std::scoped_lock guard(traceLock);
        if (active && active->owner == owner && active->epoch == epoch && active->phase == 3 &&
            !active->returnStart) {
            ticket_ = active->ticket;
            active->returnStart = Clock::now();
        }
    }
    ReturnSpan(const ReturnSpan&) = delete;
    ReturnSpan& operator=(const ReturnSpan&) = delete;
    ~ReturnSpan() {
        if (!ticket_) return;
        std::scoped_lock guard(traceLock);
        if (active && active->phase == 3 && active->ticket == ticket_) active->returnEnd = Clock::now();
    }
private:
    int ticket_{};
};
}
