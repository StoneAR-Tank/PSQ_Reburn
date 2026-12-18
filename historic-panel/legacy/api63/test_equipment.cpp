#include "native/EquipmentPlan.h"
#include <bit>
#include <cassert>
#include <iostream>
#include <unordered_set>
// Only fake the engine boundary. The two actual native entry points execute here.
namespace RE {
struct StaticFunctionTag {};
struct TESObjectARMO;
struct TESForm {
    unsigned id;
    bool armor;
    unsigned GetFormID() const { return id; }
    bool IsArmor() const { return armor; }
    template<class T> T* As() { return armor ? static_cast<T*>(this) : nullptr; }
};
struct Mask {unsigned bits; unsigned underlying() const {return bits;}};
struct TESObjectARMO : TESForm {
    unsigned mask; int type;
    Mask GetSlotMask() const {return {mask};}
    bool IsLightArmor() const {return type==0;}
    bool IsHeavyArmor() const {return type==1;}
};
struct Entry {TESForm* object; bool worn; bool IsWorn() const {return worn;}};
struct Inventory {std::vector<Entry*>* entryList;};
struct Actor {Inventory* inv; Inventory* GetInventoryChanges(bool) {return inv;}};
Actor* player;
struct PlayerCharacter {static Actor* GetSingleton() {return player;}};
}
bool ready=true;
bool IsReady(void*) {return ready;}
std::unordered_set<unsigned> Convert(const std::vector<RE::TESForm*>& forms) {
    std::unordered_set<unsigned> result;
    for (auto* form: forms) if(form) result.insert(form->id);
    return result;
}
#include "native/EquipmentQueries.inc"

int main() {
    using namespace RE;
    TESObjectARMO body{{1,true},12,0}, boots{{2,true},128,1}, tail{{3,true},1024,2}, hat{{4,true},1,1};
    TESForm weapon{5,false};
    Entry e1{&body,true}, e2{&boots,true}, e3{&tail,true}, e4{&hat,false}, e5{&weapon,true};
    std::vector<Entry*> entries{&e2,&e1,&e3,&e4,&e5};
    Inventory inv{&entries};
    Actor actor{&inv};
    player=&actor;
    std::vector<TESForm*> header{&boots,&body,&body,nullptr,nullptr,&tail,nullptr};
    auto expected=header;
    expected.push_back(&boots);
    assert(ReadOutfitSnapshot(nullptr,player,{&tail,&boots,&weapon,&boots,&body},{&body},&tail)==expected);
    expected=header;
    expected.insert(expected.end(),{&body,&boots,&tail});
    assert(ReadOutfitSnapshot(nullptr,player,{}, {},nullptr)==expected);
    hat.mask=4; e4.worn=true;
    assert(ReadOutfitSnapshot(nullptr,player,{}, {},nullptr).empty());
    entries.clear();
    assert(ReadOutfitSnapshot(nullptr,player,{}, {},nullptr)==std::vector<TESForm*>(7));
    actor.inv=nullptr;
    assert(ReadOutfitSnapshot(nullptr,player,{}, {},nullptr).empty());
    ready=false;
    assert(PlanOutfitDifference(nullptr,{}, {},{}, {},false,false,false).empty());
    ready=true;
    assert(PlanOutfitDifference(nullptr,{}, {},{}, {},false,false,false).empty());

    int cases;
    std::cin>>cases;
    assert(std::cin && cases>0);
    for(int i=0;i<cases;++i) {
        int n,m,p,head,hide,diag;
        std::cin>>n>>m>>p>>head>>hide>>diag;
        std::vector<TESObjectARMO> table(n+1);
        for(int j=1;j<=n;++j) {
            auto& item=table[j]; item.id=j; item.armor=true;
            std::cin>>item.mask>>item.type;
        }
        std::vector<TESObjectARMO*> parts;
        std::vector<bool> enabled;
        for(int j=0;j<6;++j) {
            int id,on;std::cin>>id>>on;
            parts.push_back(id?&table[id]:nullptr);enabled.push_back(on!=0);
        }
        std::vector<TESForm*> originals, protectedItems;
        for(int j=0;j<m;++j) {int id; std::cin>>id; originals.push_back(id?&table[id]:nullptr);}
        for(int j=0;j<p;++j) {int id; std::cin>>id; protectedItems.push_back(id?&table[id]:nullptr);}
        int length;std::cin>>length;
        std::vector<int> want(length);
        for(auto& x:want) std::cin>>x;
        assert(std::cin);
        auto result=PlanOutfitDifference(nullptr,parts,enabled,originals,protectedItems,head,hide,diag);
        if(result!=want) {std::cerr<<"difference mismatch at case "<<i;return 1;}
    }
    std::cout<<cases<<" outfit comparisons and snapshot edge cases passed\n";
}
