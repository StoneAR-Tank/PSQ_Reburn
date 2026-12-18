#pragma once
#include <string_view>

namespace psq::tattoo {
constexpr char pathChar(char c) {
    if (c=='/') return '\\';
    return c>='A' && c<='Z' ? char(c+'a'-'A') : c;
}
constexpr bool equalPathChars(std::string_view a,std::string_view b) {
    if(a.size()!=b.size())return false;
    for(size_t i=0;i<a.size();++i)if(pathChar(a[i])!=pathChar(b[i]))return false;
    return true;
}
constexpr std::string_view relativeTexture(std::string_view path) {
    constexpr std::string_view prefix="textures\\";
    return equalPathChars(path.substr(0,prefix.size()),prefix)?path.substr(prefix.size()):path;
}
constexpr bool sameTexture(std::string_view a,std::string_view b) {
    return equalPathChars(relativeTexture(a),relativeTexture(b));
}
inline constexpr std::string_view blankTexture=R"(Actors\Character\Overlays\Default.dds)";
constexpr bool emptyTexture(std::string_view path) {
    return path.empty() || sameTexture(path,blankTexture) ||
           sameTexture(path,R"(Actors\Character\slavetats\blank.dds)");
}
constexpr int fallbackPlayerSlot(std::string_view node) {return node=="Body [Ovl0]"?0:-1;}
constexpr bool receiptFemale(int value) {return value==1;}
constexpr int receiptSex(bool female) {return female?1:2;}
constexpr bool visible(bool transformOnly, bool transformed) {
    return !transformOnly || transformed;
}

constexpr bool needsEntryPaint(bool builtin, bool selected) {
    return builtin || selected;
}

// Waiting requests are awakened by a real load, model or appearance event.
// Completing a partial paint must never enqueue another immediate attempt.
struct PaintRequests {
    unsigned pending{}, waiting{};
    unsigned long long modelEvent{};
    void request(unsigned id) { pending=id; waiting=0; }
    void defer(unsigned id) { if (!pending) waiting=id; }
    void deferAfterDraw(unsigned id,unsigned long long started) {
        if(started!=modelEvent) request(id);
        else defer(id);
    }
    void wake() { if (waiting) request(waiting); }
    bool equipmentChanged() {
        ++modelEvent; // Include gear changes that arrive while paint is still in flight.
        if(!waiting)return false;
        wake();
        return true;
    }
    unsigned take() { auto id=pending; pending=0; return id; }
};

struct RegionResults {
    unsigned missingNodes{}, unavailableSlots{}, failedDraws{};
    void record(unsigned index, int result) {
        const auto bit=1u << index;
        if (result==-2) missingNodes |= bit;
        else if (result==-3) unavailableSlots |= bit;
        else if (result<0) failedDraws |= bit;
    }
    bool complete() const { return !(missingNodes | unavailableSlots | failedDraws); }
};

struct Layers {
    bool builtin;
    bool selected;
};
constexpr Layers layers(bool visible, bool succubus, bool ube, bool female,
                        bool builtin, bool selected) {
    return {visible && succubus && builtin && !ube,
            visible && succubus && selected && (!ube || female)};
}

// The base material can carry detail maps. Only a nonblank diffuse, an
// explicit TextureSet override or a positive SlaveTats claim owns this slot.
constexpr bool reservedSlot(int handle) {return handle>0;}
}
