namespace weilong {
#include "WeiLongBundles.inc"
constexpr int menuBase=10000;
#include "WeiLongData.inc"
constexpr char core[]="PSQ PlayerSuccubusQuest.esm";
constexpr char plugin[]="WeiLong.esp";
using Armor=RE::TESObjectARMO;
template<class T> T* form(unsigned id,const char* file=core) {
    auto* d=RE::TESDataHandler::GetSingleton(); return d?d->LookupForm<T>(id,file):nullptr;
}
int read(int index) {auto* g=form<RE::TESGlobal>(0xcc10+index);return g?int(g->value):0;}
void write(int index,int value) {
    if(auto* g=form<RE::TESGlobal>(0xcc10+index);g && int(g->value)!=value){
        g->value=float(value);g->AddChange(0x20);
    }
}
bool ready(){
    static const bool installed = std::ifstream("Data/SKSE/Plugins/PSQ/WeiLong3BA.ini").good();
    return installed && form<Armor>(0x8fa,plugin) && form<Armor>(0xcc20);
}
RE::TESObjectARMA* transformAddon(RE::TESObjectARMA* source);
Armor* rebuild(int p) {
    if(p<0 || p>=5 || !ready())return nullptr;
    auto* proxy=form<Armor>(0xcc20+p);
    if(!proxy)return nullptr;
    std::vector<RE::TESObjectARMA*> addons;
    unsigned mask=0;
    for(int i=0;i<15;++i){
        if(groups[i]!=p)continue;
        unsigned id=read(i);
        if(!id || std::find(items[i].begin(),items[i].end(),id)==items[i].end())continue;
        auto* piece=form<Armor>(id,plugin);
        if(!piece)continue;
        mask|=piece->GetSlotMask().underlying();
        for(auto* original:piece->armorAddons){
            auto* addon=transformAddon(original);
            if(addon && std::find(addons.begin(),addons.end(),addon)==addons.end())addons.push_back(addon);
        }
        // The jewel bra includes the full 3BA body and replaces the worn torso.
        if(p==0 && id==0x87c)mask|=1u<<(32-30);
    }
    if(proxy->armorAddons.size()!=addons.size() || !std::equal(addons.begin(),addons.end(),proxy->armorAddons.begin())){
        proxy->armorAddons.clear();for(auto* a:addons)proxy->armorAddons.push_back(a);
    }
    proxy->SetSlotMask(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(mask));
    return mask?proxy:nullptr;
}
Armor* part(int p){ auto* a=(p>=0 && p<5 && ready())?form<Armor>(0xcc20+p):nullptr;return a && !a->armorAddons.empty()?a:nullptr; }
constexpr int crownBase=20000;
constexpr std::array crownBundles{0,1,2,3,4,5,9,10,11,12,13,14};
int crownChoice(){int c=read(32);return c>=1 && c<=int(crownBundles.size())?c:0;}
// No composition/ARMA mutation while reading a visibility snapshot.
static Armor* selectedHead(){
    const int choice=crownChoice();
    return choice?form<Armor>(0xcc30+choice):nullptr;
}
void prepareCrown(Armor*);
Armor* customPart(int c);
Armor* crown(int c){
    if(c)if(auto* custom=customPart(c))return custom->armorAddons.empty()?nullptr:custom;
    auto* item=ready() && c>=1 && c<=int(crownBundles.size())?form<Armor>(0xcc30+c):nullptr;
    if(item)prepareCrown(item);
    return item;
}
int legacyCrown(){
    std::vector<unsigned> saved;
    for(int i=0;i<15;++i)if(groups[i]==3 && read(i))saved.push_back(read(i));
    for(size_t i=0;i<crownBundles.size();++i){
        const auto& ids=wlBundles[3][crownBundles[i]].pieces;
        if(std::is_permutation(saved.begin(),saved.end(),ids.begin(),ids.end()))return int(i)+1;
    }
    return 0;
}
void restoreHead();
void restore(){restoreHead();if(ready()){for(int p=0;p<5;++p)rebuild(p);crown(crownChoice());}}
}
