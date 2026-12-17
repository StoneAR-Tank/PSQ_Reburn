namespace exit41 {
// A bit means that a PSQ write may still need removal. Unknown starts full.
// Each remove/update pair commits only if no writer intervened.
struct Scales {
    static constexpr unsigned all=(1u<<10)-1;
    unsigned pending=all,needsUpdate{};
    int version=1, legacyWriters=0,session=1;
    void advance(){version=version==INT_MAX?1:version+1;}
    void unknown(){advance();pending=all;}
    void add(unsigned bit){advance();pending|=bit;}
    bool needed(unsigned bit) const {return legacyWriters || (pending&bit);}
    void finish(unsigned bit,int stamp){if(stamp==version && !legacyWriters){pending&=~bit;needsUpdate&=~bit;}}
    void reset(){unknown();needsUpdate=0;legacyWriters=0;session=session==INT_MAX?1:session+1;}
};
std::mutex lock;
Scales scales;
RE::FormID cycleQuest{},cycleRace{};
int cycleEpoch{}, entryOwner{};
void Reset(){
    std::scoped_lock guard(lock);
    scales.reset();cycleQuest=cycleRace=0;cycleEpoch=entryOwner=0;
}
int Legacy(RE::StaticFunctionTag*,bool begin,int ticket){
    std::scoped_lock guard(lock);
    if(begin){scales.unknown();++scales.legacyWriters;return scales.session;}
    if(ticket==scales.session && scales.legacyWriters){--scales.legacyWriters;scales.unknown();}
    return 0;
}
void Enter(RE::FormID q,RE::FormID race,int epoch,int owner){
    std::scoped_lock guard(lock);
    if(cycleQuest!=q || cycleRace!=race || cycleEpoch!=epoch || entryOwner)scales.unknown();
    cycleQuest=q;cycleRace=race;cycleEpoch=epoch;entryOwner=owner;
}
bool Tracked(RE::FormID q,RE::FormID race,int epoch){
    std::scoped_lock guard(lock);
    return entryOwner>0 && cycleQuest==q && cycleRace==race && cycleEpoch==epoch;
}
void Exit(){std::scoped_lock guard(lock);entryOwner=0;}
}
