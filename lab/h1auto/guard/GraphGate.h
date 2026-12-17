#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <string_view>

// Only the shared third-person project has evidence of contention. Use the
// project name rather than the actor or graph instance (which can both differ).
namespace psq::graphs {
inline bool character(const char* path) noexcept {
    if(!path)return false;
    std::string_view s(path);
    auto sep=[](char c){return c=='\\'||c=='/';};
    auto part=[&](std::string_view label) {
        while(!s.empty() && sep(s.front()))s.remove_prefix(1);
        if(s.size()<label.size())return false;
        for(size_t i=0;i<label.size();++i) {
            char c=s[i];if(c>='A' && c<='Z')c+=32;
            if(c!=label[i])return false;
        }
        if(s.size()!=label.size() && !sep(s[label.size()]))return false;
        s.remove_prefix(label.size());
        return true;
    };
    part("data"); part("meshes");
    if(!part("actors") || !part("character"))return false;
    while(!s.empty() && sep(s.front()))s.remove_prefix(1);
    return s.empty();
}
struct Sample {
    unsigned call{}, contentions{};
    bool waited{};
    int64_t waitUs{}, linkUs{};
};
class Gate {
    std::recursive_mutex registration;
public:
    std::atomic_uint calls{}, waits{};
    template<class Callback,class Observe>
    auto dispatch(const char* path,Callback&& original,Observe&& observer) {
        if(!character(path))return original();
        using Clock=std::chrono::steady_clock;
        const auto start=Clock::now();
        std::unique_lock lock(registration,std::defer_lock);
        const bool waited=!lock.try_lock();
        if(waited) { ++waits;lock.lock(); }
        const auto entered=Clock::now();
        const unsigned order=++calls;
        auto result=original(); // Preserve one complete existing registration per request.
        const auto finished=Clock::now();
        lock.unlock();
        if(order<=6 || (waited && waits.load()<=16)) {
            using namespace std::chrono;
            observer(Sample{order,waits.load(),waited,
                duration_cast<microseconds>(entered-start).count(),
                duration_cast<microseconds>(finished-entered).count()});
        }
        return result;
    }
};
}
