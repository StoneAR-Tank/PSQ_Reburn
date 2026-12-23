#pragma once
#include <string_view>
#include <fstream>
#include <cmath>
#include <format>
#include <array>
#include <string>
#include <algorithm>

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
    while(!path.empty() && pathChar(path.front())=='\\')path.remove_prefix(1);
    if(equalPathChars(path.substr(0,5),"data\\"))path.remove_prefix(5);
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
inline std::string readBlank(std::istream& in){
    std::string line;bool section=false,first=true;
    auto trim=[](std::string s){auto i=s.find_first_not_of(" \t\r\"");return i==s.npos?std::string{}:s.substr(i,s.find_last_not_of(" \t\r\"")-i+1);};
    while(std::getline(in,line)){
        if(first){first=false;if(line.starts_with("\xEF\xBB\xBF"))line.erase(0,3);}
        line=trim(line.substr(0,line.find_first_of(";#")));
        if(line.starts_with('[')){section=equalPathChars(line,"[Overlays/Data]");continue;}
        auto at=line.find('=');
        if(section && at!=line.npos && equalPathChars(trim(line.substr(0,at)),"sDefaultTexture")){
            auto value=trim(line.substr(at+1));if(!value.empty())return std::string(relativeTexture(value));
        }
    }
    return std::string(blankTexture);
}
inline const std::string& configuredBlank(){
    static const auto value=[] {std::ifstream in("Data/SKSE/Plugins/skee64.ini");return readBlank(in);}();
    return value;
}
// A filename alone does not identify a placeholder. Only normalize
// separators, never discard a foreign directory or resolve traversal.
inline std::string overlayPath(std::string_view path){
    std::string out;
    for(char c:path){
        c=pathChar(c);
        if(c=='\\' && (out.empty() || out.back()=='\\'))continue;
        out+=c;
    }
    return std::string(relativeTexture(out));
}
inline bool availableTexture(std::string_view path,std::string_view configured){
    if(path.empty())return true;
    const auto key=overlayPath(path);
    if(key.empty() || key.starts_with("psq\\") || key.find("..")!=key.npos)return false;
    return equalPathChars(key,blankTexture) ||
           equalPathChars(key,R"(actors\character\slavetats\blank.dds)") ||
           (!configured.empty() && key==overlayPath(configured));
}
enum class Rejection { missingNodes, stored, liveDiffuse, txst, slaveTats };
inline constexpr std::array reasonNames{"missingNodes","stored","liveDiffuse","txst","slaveTats"};
struct SlotAudit {
    int limit=-1, sample=-1;
    std::array<int,5> counts{};
    Rejection reason{};
    std::string path,alpha="n/a";
    bool needsSample(int slot) const {
        return sample<0 || (sample==0 && slot>0) || (sample<4 && slot>=4);
    }
    void reject(int slot,Rejection why,std::string_view texture,std::string_view opacity){
        ++counts[static_cast<unsigned>(why)];
        if(needsSample(slot)){sample=slot;reason=why;path=texture;alpha=opacity;}
    }
    std::string summary() const {
        return std::format("limit={} missingNodes={} stored={} liveDiffuse={} txst={} slaveTats={} sample(slot={} reason={} path={} alpha={})",
            limit,counts[0],counts[1],counts[2],counts[3],counts[4],sample,sample<0?"none":reasonNames[static_cast<unsigned>(reason)],path,alpha);
    }
};
inline bool newFailure(std::string& last,const std::string& now){
    if(last==now)return false;
    last=now;return true;
}
inline bool publishCached(unsigned long long pass,unsigned long long current,std::string_view node,
                          std::string& state,std::string& nodes){
    if(pass!=current)return false;
    state="Active";nodes=node;return true;
}
inline float opacity(bool enabled,float ratio){return enabled?std::clamp(std::isfinite(ratio)?ratio:0.f,.15f,1.f):1.f;}
struct MountRetry {
    unsigned long long generation{}; unsigned attempts{};bool mounting{},scheduled{};
    void cancel(){++generation;attempts=0;mounting=scheduled=false;}
    unsigned delay(bool added,bool missing){
        mounting|=added;
        if(!mounting||!missing||scheduled||attempts==3)return 0;
        constexpr unsigned ms[]{250,500,1000};scheduled=true;return ms[attempts++];
    }
    bool fire(unsigned long long token){if(token!=generation||!scheduled)return false;scheduled=false;return true;}
};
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
