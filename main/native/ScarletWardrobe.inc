namespace scarlet {
using namespace psq::scarlet;
constexpr auto record='SG50';
std::mutex uiLock;
State saved;
InkHistory inkHistory;
std::array<WardrobeHistory,5> wardrobeHistory;
WardrobeHistory history(int part){std::scoped_lock guard(uiLock);return wardrobeHistory.at(part);}
void remember(int part,const WardrobeSelection& was,const WardrobeSelection& now,bool undo){
    std::scoped_lock guard(uiLock);
    if(undo)wardrobeHistory[part]={};
    else wardrobeHistory[part].remember(was,now);
}
State get(){std::scoped_lock guard(uiLock);return saved;}
void set(const State& value){std::scoped_lock guard(uiLock);saved=value;inkHistory={};wardrobeHistory={};}
template<class Fn>void update(Fn f){std::scoped_lock guard(uiLock);f(saved);}
#include "ScarletCatalog.inc"
using Armor=RE::TESObjectARMO;
using Addon=RE::TESObjectARMA;
constexpr const char* files[]{"WeiLong.esp","[Caenarvon] Cosplay Basics.esp","[Caenarvon] Cosplay Pack Casual.esp","[Caenarvon] Cosplay Pack Gala.esp"};
const Item* find(int code){
    for(auto& i:inventory)if(i.key==code)return &i;
    return nullptr;
}
Armor* source(int code){
    const auto* item=find(code);
    if(!item || (code<65536 && !weilong::ready()))return nullptr;
    auto* a=weilong::form<Armor>(code&0xffff,files[code>>16]);
    if(!a || a->GetSlotMask().underlying()!=(1u<<(item->slot-30)) || a->armorAddons.empty())return nullptr;
    return a;
}
int indexInSlot(int col,int code){
    if(code<=0 || col<0 || col>=15)return 0;
    const auto& list=weilong::items[col];
    auto it=std::find(list.begin(),list.end(),static_cast<unsigned>(code));
    return it==list.end()?0:int(it-list.begin())+1;
}
// The public body picker deals exclusively in complete, authored groups.
// Globals still store the original 15 local IDs, so an existing custom outfit
// can be worn and undone without rewriting a single choice on menu open.
bool mainBundle(int part,int index,std::array<int,15>& ids){
    if(part<0 || part>=5 || index<0 || index>=int(weilong::wlBundles[part].size()))return false;
    const auto& bundle=weilong::wlBundles[part][index];
    if(bundle.pieces.empty())return false;
    std::array<int,15> next{};
    for(int id:bundle.pieces){
        int col=0;
        while(col<15 && (weilong::groups[col]!=part || !indexInSlot(col,id)))++col;
        // Horn slot 48 is the only primary head slot. Other headwear lives
        // on the composited proxy, never on the horn record.
        if(col==15 || (part==3 && col!=10) || next[col] || !source(id))return false;
        for(int j=0;j<15;++j)if(conflicts(col,j,id,next[j]))return false;
        next[col]=id;
    }
    ids=next;
    return true;
}
std::vector<int> headItems(int col,bool ube){
    std::vector<int> ids{0};
    if(col>=0 && col<4)
        for(auto& i:inventory)if(i.slot==headSourceSlot[col] && (!ube || i.key>=65536) && source(i.key))ids.push_back(i.key);
    return ids;
}
bool ubeSafe(Head h){
    return h.proxy && std::none_of(h.piece.begin(),h.piece.end(),[](auto p){return p && p<65536;});
}
bool ubeSafe(){return ubeSafe(get().head);}
Head fromPreset(int c){
    Head h;
    if(c>=1 && c<=int(weilong::crownBundles.size()))
        for(int code:weilong::wlBundles[3][weilong::crownBundles[c-1]].pieces)
            for(int i=0;i<3;++i)if(indexInSlot(wlIndex[i],code))h.piece[i]=code;
    return h;
}
int preset(const Head& h){
    // A blindfold is independent. The preset setter deliberately retains it.
    for(int i=1;i<=int(weilong::crownBundles.size());++i){
        const auto expected=fromPreset(i);
        if(std::equal(expected.piece.begin(),expected.piece.begin()+3,h.piece.begin()))return i;
    }
    return 0;
}
Head current(int legacy=0){
    auto h=get().head;
    int c=weilong::crownChoice();
    if(h.proxy && h.proxy==c)return h;
    return fromPreset(c?c:legacy);
}
bool validPart(int part,int choice,bool ube){
    if(part<0 || part>4)return false;
    if(choice>=undoBase)return choice==undoBase+part && (part==3 || (!ube && weilong::ready()));
    if(choice>=clearBase)return choice==clearBase+3 && part==3;
    if(choice>=slotBase || part!=3 || choice<headBase)return false;
    const int off=choice-headBase;
    return off/100<4 && off%100<int(headItems(off/100,ube).size());
}
std::string label(int id){
    auto* i=find(id);return !id?"关闭":i?i->name:"未安装";
}
// Two existing PSQ-only armor records alternate. Their authored addon lists are
// restored before reusing a regular preset and on profile/save transitions.
// No source ARMO/ARMA, local FormID or NIF in another plugin is edited.
struct Authoring {Armor* item{};std::vector<Addon*> original;std::uint32_t mask{};};
std::array<Authoring,2> authoring;
void rememberProxies(){
    for(int i=0;i<2;++i)if(auto* a=weilong::form<Armor>(0xcc3b+i);a && !authoring[i].item)
        authoring[i]={a,{a->armorAddons.begin(),a->armorAddons.end()},a->GetSlotMask().underlying()};
}
void fill(Armor* a,const std::vector<Addon*>& addons,std::uint32_t mask){
    if(!a)return;
    a->armorAddons.clear();
    for(auto* b:addons)a->armorAddons.push_back(b);
    a->SetSlotMask(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(mask));
}
void resetProxy(int proxy){
    if(proxy<11 || proxy>12)return;
    auto& p=authoring[proxy-11];
    fill(p.item,p.original,p.mask);
}
Armor* compose(const Head& head,bool restoring=false){
    if(head.proxy!=11 && head.proxy!=12)return nullptr;
    rememberProxies();
    auto* proxy=authoring[head.proxy-11].item;
    if(!proxy)return nullptr;
    std::vector<Addon*> found;
    unsigned mask=0;
    for(int i=0;i<4;++i){
        auto key=head.piece[i];if(!key)continue;
        auto* ar=source(key);
        if(!ar || find(key)->slot!=headSourceSlot[i]){
            if(restoring)continue;
            return nullptr;
        }
        // The old E*** private ear and veil both occupied slot 59.
        // D*** ears keep slot 43. Only the crown/veil use E*** (54/59).
        const auto bit=1u<<(headSlot[i]-30);
        bool any=false;
        for(auto* ad:ar->armorAddons){
            if(!ad)continue;
            auto* part=key>=65536?ad:weilong::copyPrivateAddon(ad,i==1?0xd000:0xe000);
            if(!part || part->GetSlotMask().underlying()!=bit)continue;
            if(std::find(found.begin(),found.end(),part)==found.end())found.push_back(part);
            any=true;
        }
        if(!any && !restoring)return nullptr;
        if(any)mask|=bit;
    }
    fill(proxy,found,mask);
    return mask?proxy:nullptr;
}
std::atomic_bool customUsed=false;
void restore(){
    rememberProxies();
    resetProxy(11);resetProxy(12);
    auto h=get().head;
    customUsed=h.proxy && h.proxy==weilong::crownChoice();
    if(customUsed)compose(h,true);
}
}
namespace weilong {
Armor* customPart(int c){
    if(!scarlet::customUsed || c<11 || c>12 || scarlet::get().head.proxy!=c)return nullptr;
    return form<Armor>(0xcc30+c);
}
void restoreHead(){scarlet::restore();}
}
