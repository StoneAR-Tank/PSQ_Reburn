// Compile the production biped walk / lease code against a non-owning diagram.
// No game or SKSE functions are loaded in this executable.
namespace outfits {
inline bool dynamicCover{};
using Form=unsigned;
using IDs=std::unordered_set<Form>;
namespace RE {
namespace BSGraphics=fixture::RE::BSGraphics;
using BSEffectShaderData=fixture::RE::BSEffectShaderData;
using NiColorA=fixture::RE::NiColorA;
using fixture::RE::make_smart;
struct TESObjectARMO{
    Form id=0;
    unsigned slots=4u;
    auto GetSlotMask()const{return *this;}
    unsigned underlying()const{return slots;}
    Form GetFormID(){return id;}
    template<class T>T* As(){return this;}
};
using TESForm=TESObjectARMO;
struct BGSListForm {std::vector<TESForm*> items;};
struct BGSBipedObjectForm {enum class BipedObjectSlot:unsigned {};};
struct SpellItem {};
struct TESDataHandler {
    bool awu{},light{};
    static TESDataHandler* GetSingleton(){static TESDataHandler data;return &data;}
    bool LookupLoadedModByName(const char*)const{return awu&&!light;}
    bool LookupLoadedLightModByName(const char*)const{return awu&&light;}
    template<class T>T* LookupForm(int i,const char*){static T spell;return awu&&i==70?&spell:nullptr;}
};
}
template<class T>struct Ref{
    T* v{};
    Ref()=default;
    explicit Ref(T* p):v(p){}
    void reset(T* p){v=p;}
    T* get()const{return v;}
    T* operator->()const{return v;}
    explicit operator bool()const{return v!=nullptr;}
};
using fixture::gentle;
using fixture::white;
using fixture::transfer;
using Glow=fixture::Glow;
struct Property:fixture::Property{
    void* diffuse{};
    void* GetBaseTexture(){return diffuse;}
    unsigned refs=1;
    bool accepts=true;
    unsigned GetRefCount(){return refs;}
    bool AcceptsEffectData(){return accepts;}
};
struct Geo;struct Node;
struct AV{
    bool hidden=false;
    bool GetAppCulled(){return hidden;}
    void SetAppCulled(bool t){hidden=t;}
    virtual Geo* AsGeometry(){return nullptr;}
    virtual Node* AsNode(){return nullptr;}
};
struct Node:AV{
    std::vector<Ref<AV>> children;
    Node* AsNode()override{return this;}
    const auto& GetChildren(){return children;}
    void set(std::initializer_list<AV*> list){
        children.clear();for(auto* p:list)children.emplace_back(p);
    }
};
struct Geo:AV{
    Geo* AsTriShape(){return nullptr;}
    Property mat;
    Ref<Property> shaderProperty{&mat};
    std::string name,texture="textures/armor/outfit.dds";
    bool body=false;
    Geo* AsGeometry()override{return this;}
    Geo& GetGeometryRuntimeData(){return *this;}
};
static Form grantedWing{};
struct Player;
bool hasWing(Player*,Form x){return grantedWing==x;}
std::string_view nodeName(Geo* g){return g->name;}
bool keepCutouts(Geo*,Property* prop){return prop->cutout;}
bool sensitive(Geo* g,Property*){return g->body||rc::adapter::protectedShape(nodeName(g),g->texture);}
struct Ownership{
    AV* blocked{};
    bool Contains(AV* n){return n==blocked;}
}ownership;
struct Player{
    inline static Player* current{};
    static Player* GetSingleton(){return current;}
    std::array<RE::TESObjectARMO*,32> real{};
    auto* GetWornArmor(RE::BGSBipedObjectForm::BipedObjectSlot bit){return real[std::countr_zero(unsigned(bit))];}
    struct Object{Ref<AV> partClone;RE::TESObjectARMO* item{};RE::TESObjectARMO* addon{};};
    std::array<Object,32> objects{};
    Node root;
    RE::TESObjectARMO skin{1};
    bool loaded=true,biped=true;
    Player* GetBiped(bool){return biped?this:nullptr;}
    Node* Get3D(bool){return loaded?&root:nullptr;}
    RE::TESObjectARMO* GetSkin(){return &skin;}
    void set(unsigned i,AV* n,RE::TESObjectARMO* item){objects[i]={Ref<AV>(n),item};}
};
struct Field{
    RE::TESForm* item{};
    int awu{};
    bool IsObject()const{return item!=nullptr;}
    bool IsInt()const{return awu>0;}
    int GetSInt()const{return awu;}
    template<class T>T Unpack(){return item;}
};
struct FakeQuest{Field group[6];Field awu;bool wings{};};
struct Job {
    Player* actor{};FakeQuest q{};RE::BGSListForm list{};bool roseHide{};
    template<class T>T* prop(const char*){return &list;}
};
Field* AutoField(FakeQuest& q,unsigned part){return &q.group[part];}
Field* AutoField(FakeQuest& q,const char*){return &q.awu;}
bool field(FakeQuest& q,const char*){return q.wings;}
namespace galleryCompat{std::atomic_bool installed{};}
namespace appearance22{
std::vector<RE::TESForm*> protect;
auto ReadProtectedArmor42(void*,Player*){return protect;}
auto ListContents(RE::BGSListForm* list){return list->items;}
}
namespace outfitPlanner28{
constexpr unsigned pieceFields[]{0,1,2,3,4,5};
struct Part{int part;};
Part Identify(RE::TESDataHandler&,RE::TESObjectARMO*){return {-1};}
}
IDs Convert(const std::vector<RE::TESForm*>& items){
    IDs ids; for(auto* f:items)if(f)ids.insert(f->id);return ids;
}
namespace SKSE::log{
    unsigned attached{};
    template<class...Args>void info(const char* s,Args&&...){if(std::strstr(s,"meshAttached"))++attached;}
}
constexpr auto trace="offline";
float wipeOffset(Player*,AV*,Geo*,unsigned,float fallback){return fallback;}
float shapeSpan(Geo*){return 90.f;}
float shapeDelay(AV*,Geo*,unsigned){return .02f;}
#include "LeafUnderTest.inc"
namespace weilong{RE::TESObjectARMO* proxy{};RE::TESObjectARMO* selectedHead(){return proxy;}}
struct Canvas52{bool armed{},allow{};float seamMs{};static float elapsed(auto){return 0;}void clear(){}void begin(auto&&...){}};
struct Seams52{void report(auto&&...)const{}void paint(auto&&...){}};
using Clock=std::chrono::steady_clock;
namespace reserved52{
struct Locks{
    struct Item{unsigned id,slots;};
    std::array<Item,0> actor{};
    bool protects(unsigned,unsigned){return false;}
};
Locks current(auto*){return {};}
bool device(auto*){return false;}
}
#include "WardrobeUnderTest.inc"
void resumeOwnedRoot(){
    for(bool light:{false,true})for(bool installed:{false,true}){
        auto& data=*RE::TESDataHandler::GetSingleton();
        const auto oldData=data;const auto oldProtection=appearance22::protect;
        data.awu=installed;data.light=light;
        appearance22::protect.assign(13,nullptr);
        Job j{};j.q.wings=true;j.q.awu.awu=70;
        RE::TESObjectARMO veil{0x3000cc3bu,rc::nth(24)|rc::nth(25)};
        weilong::proxy=&veil;
        Wardrobe w;w.configure(j,{&veil},{});
        CHECK((w.mask&rc::nth(rc::wing))==(installed?rc::nth(rc::wing):0));
        CHECK(w.classify(veil.id,24)==rc::crown&&w.classify(veil.id,25)==rc::crown);
        CHECK(!(w.mask&rc::nth(rc::wrist)));
        CHECK(w.adornment==veil.id);
        Player actor;Geo ear;ear.name="Ear Cuff";actor.set(24,&ear,&veil);
        w.stripIssued=true;
        CHECK(w.dressing.add(1,veil.id,rc::nth(24)|rc::nth(25),rc::crown,true));
        w.dressing.arm(w.director,1.1f);
        CHECK(w.dressing.take(w.director,1.90f).form==veil.id);
        w.refresh(&actor,2.03f,{496,164},2.03f);
        w.refresh(&actor,2.23f,{496,164},2.23f);
        CHECK(w.leases.size()==1&&w.leases.front().group==rc::crown);
        CHECK((w.visible&rc::nth(rc::crown))&&ear.mat.effectData&&w.dressing.rows[0].lit);
        w.release();CHECK(!ear.hidden&&!ear.mat.effectData);
        Wardrobe reverse;reverse.configureReturn(j,{&veil});
        CHECK(reverse.adornment==veil.id);
        reverse.refresh(&actor,.12f,{497,164},.12f);
        CHECK(reverse.leases.size()==1&&reverse.leases.front().group==rc::crown);
        reverse.release();CHECK(!ear.hidden&&!ear.mat.effectData);
        weilong::proxy=nullptr;data=oldData;appearance22::protect=oldProtection;
    }
    for(unsigned group:{unsigned(rc::crown),unsigned(rc::wrist)})for(bool viaNode:{false,true}){
        Player actor;
        const auto slot=group==rc::crown?14u:3u;
        RE::TESObjectARMO item{301+group,rc::nth(slot)};
        Node parent;
        Geo leaf;
        leaf.name=group==rc::crown?"Horns":"Gloves";
        parent.set({&leaf});
        AV* target=viaNode?static_cast<AV*>(&parent):static_cast<AV*>(&leaf);
        actor.set(slot,target,&item);
        Wardrobe w;
        w.mask=rc::nth(group);w.ids[group]=item.id;w.stripIssued=true;w.chosen.insert(item.id);
        auto sample=[&](float time){w.refresh(&actor,time,{94,9},time);};
        ownership.blocked=target;target->SetAppCulled(true);
        sample(1.43f);sample(1.45f);
        CHECK(!w.seen&&!w.visible&&!leaf.mat.effectData&&target->hidden&&w.rebuilds==1);
        // Visibility50 releases its own cull, but no root or child was replaced.
        ownership.blocked=nullptr;target->SetAppCulled(false);
        sample(1.48f);sample(1.51f);
        CHECK(w.rebuilds==2&&w.seen==w.mask&&!w.visible&&leaf.hidden==(group==rc::crown)&&bool(leaf.mat.effectData)==(group==rc::wrist));
        sample(rc::strike[group]-rc::Director::lead);
        CHECK(w.director.assigned==w.mask&&!w.visible&&leaf.hidden==(group==rc::crown));
        sample(rc::strike[group]+.09f);
        CHECK(!leaf.hidden&&leaf.mat.effectData&&w.visible==w.mask);
        float first=w.firstAttach[group],when=w.director.contact[group];
        ownership.blocked=target;target->SetAppCulled(true);
        sample(rc::strike[group]+.12f);
        CHECK(!leaf.mat.effectData&&target->hidden&&!w.visible);
        ownership.blocked=nullptr;target->SetAppCulled(false);
        sample(rc::strike[group]+.16f);
        CHECK(w.visible==w.mask&&leaf.mat.effectData&&w.firstAttach[group]==first&&w.director.contact[group]==when);
        w.release();CHECK(!leaf.mat.effectData&&!leaf.hidden&&!target->hidden);
    }
}
void verify(){
    Player player;Node outfit,inner,protectedRoot;
    RE::TESObjectARMO top{40},jewelry{71};
    Geo first,second,hidden,other,skin,multi,owned,ignored;
    skin.body=true;multi.mat.refs=2;ignored.mat.accepts=false;
    hidden.SetAppCulled(true);other.mat.effectData=std::make_shared<RE::BSEffectShaderData>();
    auto foreign=other.mat.effectData;
    ownership.blocked=&owned;
    player.set(2,&outfit,&top);player.set(5,&outfit,&top);player.set(22,&protectedRoot,&jewelry);
    outfit.set({&skin,&hidden,&inner,nullptr,&other,&multi,&ignored,&owned,&protectedRoot});
    protectedRoot.set({&second});
    Wardrobe sw;sw.mask=rc::nth(rc::chest);sw.chosen.insert(40);
    sw.protectedIds.insert(71);sw.ids[rc::chest]=40;sw.stripIssued=true;
    auto refresh=[&](float t){sw.refresh(&player,t,{36,12});};
    refresh(1.2f);
    CHECK(!sw.bound&&!sw.visible&&!sw.seen&&sw.rebuilds==1&&sw.branches.size()==2);
    inner.set({nullptr,&first});refresh(1.3f);
    CHECK(sw.bound==1&&sw.seen==sw.mask&&!first.hidden&&first.mat.effectData&&!sw.visible&&!sw.late);
    CHECK(!second.hidden&&!hidden.mat.effectData&&hidden.hidden&&!skin.hidden&&!owned.hidden&&!ignored.hidden);
    CHECK(other.mat.effectData==foreign&&!multi.mat.effectData&&!skin.mat.effectData);
    refresh(2.56f);CHECK(!first.hidden&&first.mat.effectData&&!sw.visible);refresh(2.84f);CHECK(sw.visible==sw.mask&&!first.hidden&&first.mat.effectData);
    const auto calls=sw.rebuilds;
    for(int i=0;i<32;++i)refresh(2.85f+i*.01f);
    CHECK(sw.rebuilds==calls);
    inner.set({nullptr,&second});protectedRoot.set({});refresh(3.19f);
    CHECK(!first.mat.effectData&&second.mat.effectData&&sw.rebuilds==calls+1);
    CHECK(SKSE::log::attached==1);
    inner.SetAppCulled(true);refresh(3.24f);CHECK(!second.mat.effectData&&inner.hidden&&!sw.visible);
    inner.SetAppCulled(false);refresh(3.32f);CHECK(second.mat.effectData&&sw.visible==sw.mask);
    player.loaded=false;refresh(3.41f);
    CHECK(!second.mat.effectData&&!sw.visible&&sw.leases.empty()&&sw.branches.empty());
    player.loaded=true;refresh(3.57f);CHECK(second.mat.effectData);
    player.biped=false;refresh(3.72f);CHECK(!second.mat.effectData);
    player.biped=true;refresh(5.39f);CHECK(!sw.visible&&!second.mat.effectData&&!second.hidden);
    CHECK(!sw.late&&hidden.hidden&&other.mat.effectData==foreign&&SKSE::log::attached==1);
    sw.release();
    Wardrobe delayed;
    delayed.chosen=sw.chosen;delayed.ids=sw.ids;delayed.mask=sw.mask;
    delayed.gallery=true;delayed.before=sw.chosen;delayed.protectedIds=sw.protectedIds;
    // The same item can be chosen and already worn. A retained piece is protected.
    delayed.refresh(&player,.47f,{37,12});CHECK(!delayed.seen&&!second.mat.effectData);
    delayed.release();
    delayed.stripIds=delayed.before;
    delayed.refresh(&player,.47f,{37,12});CHECK(!delayed.seen&&second.mat.effectData);
    delayed.refresh(&player,1.17f,{37,12});CHECK(!second.hidden&&second.mat.effectData&&!delayed.visible);
    delayed.stripIssued=true;delayed.refresh(&player,3.1f,{37,12});delayed.refresh(&player,3.13f,{37,12});
    CHECK(!delayed.visible&&!second.hidden&&second.mat.effectData);delayed.refresh(&player,3.39f,{37,12});
    CHECK(delayed.late==sw.mask&&delayed.visible==sw.mask&&second.mat.effectData&&!second.hidden);
    player.set(8,&outfit,&player.skin);
    delayed.refresh(&player,3.43f,{37,12});
    CHECK(!delayed.visible&&delayed.branches.empty()&&!second.mat.effectData);
    delayed.release();ownership.blocked=nullptr;
}
}
