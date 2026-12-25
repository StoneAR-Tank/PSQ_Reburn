#include <json.hpp>
#include "Daedra52.h"
namespace psq::flight { bool flag(auto*,std::string_view){return false;} }
namespace dsr52 {
bool playerRace(auto*){return false;}
bool flying(){return false;}
struct Null {template<class T> operator T*()const{return nullptr;}};
bool active(auto*){return false;}
int classify(auto*){throw "unexpected inactive classification";}
int choice(int){throw "unexpected inactive choice";}
Null style(int){throw "unexpected inactive style";}
bool permitMagic(std::nullptr_t,auto*){throw "unexpected inactive spell";}
}
#include "Rosette.h"
#include "RitualLanes.h"
#include "RoseModels.h"
#include "CoronationSlots.h"
#include "VisibilityPolicy.h"
#include "OutfitGalleryPolicy.h"
#include <fstream>
#include <sstream>
#include <bit>
#include <coroutine>
#include <chrono>
#include <mutex>
#include <functional>
#include <iostream>
#include <string>
#include <stdexcept>
#include <map>
#include <cstring>
#include <set>
#include <unordered_set>
#include <vector>
#include <memory>
#include <atomic>
#include <limits>
#include <algorithm>
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::string("failed at line ")+std::to_string(__LINE__)+": "+#x);}while(0)
namespace rc=psq::coronation;
#include "playback.inc"
using namespace rc;
constexpr Key entry{468,158},newer{469,158},load{468,159};
static unsigned failures{},checks{},samples{};
static void cases(const char* desc,auto func){
    try{func();}catch(const std::exception& e){std::cout<<"FAIL "<<desc<<" "<<e.what()<<"\n";++failures;return;}std::cout<<"PASS "<<desc<<"\n";++checks;
}
// Exercise the exact leaf lease and event sink compiled for both game DLLs.
// These lightweight objects expose only the fields touched by the PSQ code.
namespace fixture {
using Form=unsigned;
namespace RE {
namespace BSGraphics {enum class TextureAddressMode {kClampSClampT};}
struct NiColorA{float r,g,b,a;};
struct BSEffectShaderData{
    NiColorA fillColor,rimColor;void* baseTexture{};
    bool ignoreTextureAlpha{},ignoreBaseGeomTexAlpha{};
    bool baseTextureProjectedUVs{}; BSGraphics::TextureAddressMode textureClampMode{};
    float boundDiameter{},uScale{},vScale{},uOffset{},vOffset{};
    float baseFillAlpha{},baseRimAlpha{},baseFillScale{},edgeExponent{};
};
template<class T>auto make_smart(){return std::make_shared<T>();}
struct TESObjectREFR{};
struct BSAnimationGraphEvent {std::string tag;TESObjectREFR* holder;std::string payload{};};
enum class BSEventNotifyControl {kContinue};
template<class T>struct BSTEventSource{};
template<class T>struct BSTEventSink{virtual BSEventNotifyControl ProcessEvent(const T*,BSTEventSource<T>*)=0;};
}
struct Player:RE::TESObjectREFR {
    int applied=0;
    bool AddAnimationGraphEventSink(void*){applied++;return true;}
    void RemoveAnimationGraphEventSink(void*){applied--;}
    static Player* GetSingleton(){static Player player;return &player;}
};
bool gentle{};
int transferInt;void* transfer=&transferInt;
int whiteInt;void* white=&whiteInt;
template<class T>using Ref=std::shared_ptr<T>;
using Glow=Ref<RE::BSEffectShaderData>;
struct Property{
    struct Tint{float red{},green{},blue{};};
    Tint* emissiveColor{};
    float emissiveMult{};
    int surface{};
    void* material=&surface;
    float alpha=1.f;
    float QMaterialAlpha()const{return alpha;}
    unsigned writes{};
    bool cutout{},copyOnWrite{};
    int copy{};
    void SetMaterialAlpha(float x){alpha=x;++writes;if(copyOnWrite)material=&copy;}
    Glow effectData;
    unsigned passChanges{};
    void SetEffectShaderData(Glow g){effectData=g;++passChanges;}
};
struct Geo{
    bool culled{};
    Ref<Property> shaderProperty=std::make_shared<Property>();
    bool GetAppCulled(){return culled;}
    void SetAppCulled(bool b){culled=b;}
    Geo& GetGeometryRuntimeData(){return *this;}
};
struct Ownership{
    bool own{};
    bool Contains(Geo*)const{return own;}
}ownership;
bool keepCutouts(Geo*,Property* prop){return prop->cutout;}
float shapeSpan(Geo*){return 90.f;}
Property* emission(Property* p){return p&&p->emissiveColor?p:nullptr;}
#include "LeafUnderTest.inc"
namespace SKSE::log {template<class...A> void info(A&&...){} }
#include "CoronationMarks.inc"
Leaf newLeaf(bool old,unsigned group){
    auto g=std::make_shared<Geo>();
    return {g,g->shaderProperty,{},group,old};
}
void leases(){
    for(bool old:{true,false})for(unsigned group=0;group<6;group++)for(unsigned interrupt=0;interrupt<376;++interrupt){
        auto l=newLeaf(old,group);
        for(unsigned frame=0;frame<=interrupt;++frame)l.apply(float(frame)/60.f);
        l.retire();l.retire();CHECK(!l.prop->effectData&&!l.geom->culled&&l.retired&&l.prop->alpha==1.f);
    }
    auto h=newLeaf(true,crown);h.apply(.45f);
    auto special=RE::make_smart<RE::BSEffectShaderData>();h.prop->SetEffectShaderData(special);
    h.apply(.76f);h.retire();CHECK(h.prop->effectData==special&&!h.geom->culled);
    auto s=newLeaf(false,boots);s.apply(1.f);CHECK(s.geom->culled);
    ownership.own=true;s.apply(3.7f);s.retire();CHECK(s.geom->culled);ownership.own=false;
    auto c=newLeaf(false,belt);c.apply(3.1f);CHECK(c.prop->effectData==c.shell);
    c.geom->shaderProperty=std::make_shared<Property>();c.apply(3.2f);
    CHECK(c.retired&&!c.prop->effectData&&!c.geom->shaderProperty->effectData);
    auto h2=newLeaf(true,crown);h2.geom->SetAppCulled(true);h2.apply(1.5f);h2.retire();CHECK(h2.geom->culled);
}
void sink(){
    auto* p=Player::GetSingleton();Player follower;
    using namespace coronation;
    auto send=[](RE::TESObjectREFR* who,std::string text){
        RE::BSAnimationGraphEvent event{text,who};markerSink.ProcessEvent(&event,nullptr);
    };
    CHECK(markerSink.arm(p,15));
    RE::BSAnimationGraphEvent viaPayload{"event",p,"PSQRosePrayer"};
    markerSink.ProcessEvent(&viaPayload,nullptr);CHECK(markerSink.read(15)==2);
    send(p," psqroselift ");CHECK(markerSink.read(15)==1);
    send(p,"PSQRoseNotAClip");CHECK(!markerSink.read(15));
    send(&follower,"PSQRoseLift");send(p,"FootLeft");CHECK(!markerSink.read(15));
    send(p,"PSQRoseLift");send(p,"PSQRoseLift");send(p,"PSQRosePrayer");
    CHECK(!markerSink.read(16));CHECK(markerSink.read(15)==3);CHECK(!markerSink.read(15));
    markerSink.disarm(15);CHECK(p->applied==0);
    CHECK(markerSink.arm(p,16));markerSink.disarm(15);CHECK(p->applied==1);
    send(p,"PSQRoseOpen");CHECK(markerSink.read(16)==(1u<<7));markerSink.disarm(16);
    send(p,"PSQRoseSeal");CHECK(markerSink.read(16)==0);
}
}
#include "wardrobe_fixture.inc"
void state(){
    std::set<std::string_view> names;
    std::set<unsigned> ids;
    for(auto& c:cues){
        CHECK(names.insert(c.name).second&&ids.insert(c.form).second&&c.start>=0&&c.start<finish);
    }
    CHECK(ids.size()==18);
    for(int fps:{15,24,30,45,60,90,120,144,240})for(unsigned mask=0;mask<=all;++mask){
        Session s;s.restart(entry,mask);
        std::set<unsigned> played,lit,restore;
        auto play=[&](unsigned n,const Cue& cue){
            CHECK(played.insert(n).second);CHECK(!cue.required||(cue.required&mask));CHECK(s.t+.00002f>=cue.start);
        };
        auto hit=[&](unsigned g,bool shatter){
            CHECK(mask&nth(g));CHECK((shatter?restore:lit).insert(g).second);
            if(shatter)CHECK(lit.contains(g)&&s.t>=land&&s.t>release);
        };
        for(int i=0;i<fps*7+1;i++){
            const float before=s.t;
            s.advance(newer,.01f,false,play,hit);s.advance(load,.01f,false,play,hit);
            s.advance(entry,3.f,true,play,hit);CHECK(before==s.t);
            s.advance(entry,i?1.f/float(fps):0.f,false,play,hit);
            s.advance(entry,0,false,play,hit);
            CHECK(s.t>=before&&s.t<=finish);
            auto missed=std::numeric_limits<float>::quiet_NaN();
            auto time=s.t;s.advance(entry,missed,false,play,hit);CHECK(time==s.t);
            samples++;
        }
        CHECK(s.events==mask&&s.sheds==mask&&s.done==((1u<<18)-1));
        CHECK((s.delivered&s.muted)==0&&(s.delivered|s.muted)==s.done);
        for(unsigned i=0;i<std::size(cues);i++)
            CHECK(played.contains(i)==(!cues[i].required||bool(mask&cues[i].required)));
        CHECK(s.t==finish&&!s.stop(load)&&s.stop(entry)&&!s.stop(entry));
        s.restart(newer,mask);CHECK(!s.done&&!s.stop(entry)&&s.active);
    }
}
void hitch(){
    Session s;s.restart(entry,all);
    auto fire=[](auto,auto){};auto bind=[](auto,auto){};
    s.advance(entry,0.f,false,fire,bind);CHECK(s.delivered==1);
    s.advance(entry,2.89f,false,fire,bind);
    CHECK(s.delivered==1&&s.events==7&&s.sheds==0);
    auto old=s.done;
    s.advance(entry,-99.f,false,fire,bind);CHECK(s.done==old);
    s.advance(entry,3.f,false,fire,bind);CHECK(s.events==all&&s.sheds==all&&s.delivered==1);
    CHECK(s.stop(entry));s.advance(entry,2.f,false,fire,bind);CHECK(s.delivered==1);
}
void graphics(){
    std::set<std::string_view> names;
    for(auto n:nodeNames)CHECK(names.insert(n).second);
    float last=999;
    for(int i=-600;i<=0;i+=2){
        Frame f;sample(f,i/1000.f,all,fallback(),-8.16f,1,9);
        unsigned active=0;
        for(unsigned k=0;k<count;++k)if(f[k].enabled()){
            CHECK(k==61||k==62||k==68||k==69);++active;
        }
        if(i<=-600)CHECK(!active);
        if(i>=-480)CHECK(active==4);
    }
    for(int i=0;i<=6200;i++){
        float t=i*.001f;
        CHECK(ringHeight(t)<=last+.0002f);last=ringHeight(t);
        Frame f;auto targets=fallback();
        for(auto& pair:targets)for(auto& point:pair)point.x+=1.65f*std::sin(7*t);
        sample(f,t,all,targets,-8.16f,1,10);
        for(auto& d:f){
            CHECK(std::isfinite(d.alpha+d.s+d.offset.x+d.offset.y+d.offset.z));
            if(d.enabled()){
                CHECK(std::abs(d.x.length()-1)<.0001f&&std::abs(d.y.length()-1)<.0001f);
                CHECK(std::abs(d.z.length()-1)<.0001f&&(d.x.cross(d.y)-d.z).length()<.0001f);
                CHECK(d.s<240.f&&d.offset.length()<290);
            }
        }
        for(unsigned k=0;k<6;++k){
            auto now=costume(t,k,false,false);
            if(t>4.20f&&t<4.55f)CHECK(!now.hide&&now.fill>.97f&&now.edge>.97f);
            if(t>burst[k]+.14f)CHECK(!now.hide&&now.fill==0&&now.edge==0);
            auto low=costume(t,k,false,true);CHECK(low.fill<=now.fill&&low.edge<=now.edge);
            auto old=costume(t,k,true,false);if(t>=.64f&&t<.85f)CHECK(!old.hide&&old.fill==1);
        }
        sample(f,t,all^nth(wing),targets,-8.16f,1,10,0);
        CHECK(!f[103].enabled());for(unsigned k=33;k<47;++k)CHECK(!f[k].enabled());
        samples++;
    }
    CHECK(std::abs(ringHeight(land)+6.6f)<.001f);
    for(unsigned k=0;k<6;++k){
        auto targets=fallback();Frame f;
        for(unsigned j=0;j<2;j++){
            unsigned head=19+7*(2*k+j);
            sample(f,strike[k],all,targets,-8.16f,1,10);
            CHECK((f[head+6].apply({1,0,0})-targets[k][j]).length()<.001f);
            sample(f,strike[k]+.13f,all,targets,-8.16f,1,10,0);
            CHECK(f[head].enabled());
            sample(f,strike[k]+.13f,all,targets,-8.16f,1,10,all);
            CHECK(!f[head].enabled());
        }
    }
}
void ownershipRules(){
    using Role=OutfitLeaf;
    for(unsigned flags=0;flags<64;++flags)for(unsigned i=0;i<32;++i){
        auto b=[&](int j){return bool(flags&nth(j));};
        auto role=roleOf(b(0),i,b(1),b(2),b(3),b(4),b(5));
        if(b(0)||b(1)||i==22)CHECK(role==Role::skip);
        else if(!b(5))CHECK(role==((b(2)||b(3)||b(4))?Role::outgoing:Role::skip));
        else if(b(2))CHECK(role==Role::incoming);
        else CHECK(role==(b(3)?Role::outgoing:Role::skip));
    }
    CHECK(roleOf(false,2,false,true,false,true,false)==Role::outgoing);
    CHECK(roleOf(false,2,false,true,true,true,true)==Role::incoming);
}
void filtering(){
    CHECK(storageMode(-2)==0&&storageMode(3)==0&&storageMode(2)==2);
    for(bool flag:{true,false})CHECK(allowHead(0,flag)&&!allowHead(1,flag)&&allowHead(-1,flag)==!flag);
    for(unsigned i=0;i<1024;i++){
        auto b=[&](int j){return bool(i&nth(j));};
        CHECK((Admission{b(0),b(1),b(2),b(3),b(4),b(5),b(6),b(7),b(8),b(9)}.canStart())==(i==63));
        if(i<256)CHECK((Policy{b(0),b(1),b(2),b(3),b(4),b(5),b(6),b(7)}.canMask())==(i==17));
        if(i<128)CHECK(skipEmptySlot(b(0),b(1),b(2),b(3),b(4),int(b(5)),int(b(6)))==(i==27));
    }
}
void motion(){
    CHECK(readScale(140.1f,27.4f)==1.f);CHECK(readScale(0,27)==1.f);
    CHECK(readScale(180,35)>1.25f);CHECK(readScale(94,24)>=.74f);
    for(unsigned fps:{24,30,60,144})for(float drift:{-.04f,.0f,.06f,.145f}){
        Alignment a;
        float t=0.f;unsigned events=0;
        const float dt=1.f/float(fps);
        for(int i=1;i<int(fps)*7;i++){
            float actual=float(i)*dt-drift;
            for(unsigned k=0;k<std::size(marks);k++)if(marks[k].frame<=actual*30)events|=nth(k);
            const float step=a.correct(t,dt,events);
            CHECK(step>=dt*.67f&&step<=dt*1.33f);t+=step;
            if(actual>1.12f)CHECK(std::abs(t-actual)<dt+.007f);
        }
        CHECK(!a.rejected&&a.accepted==1023);
        Alignment b;CHECK(b.correct(.3f,dt,512)==dt&&b.rejected==512);
    }
}
#include "adapter_fixture.inc"
#include "gear_fixture.inc"
#include "visibility_fixture.inc"
#include "director_fixture.inc"
#define PSQ_CONTINUITY_TEST 1
#include "sequence.inc"
#include "hardening.inc"
#include "stage_fixture.inc"
#include "flow_fixture.inc"
#include "layers_fixture.inc"
#include "tide_fixture.inc"
int main(){
    cases("reverse seal and descending flight bands, from socket / seal",tide_test::bandTests);
    cases("log 485+486 replay and reverse unweave",tide_test::logReplay);
    continuity::moreTests();
    cases("entry 482 + return 483 coverage",videoCase);
    cases("production scheduled inventory, beam, wardrobe and first-frame shader",staged::contacts);
    cases("per-piece owner, revision, masks, protections and stale job",staged::ownership);
    cases("real pulse and coroutine, fast/slow slot 52, pause and late tick",playback::stagedFlow);
    cases("midweave shutdown, old callback, save change and cancellation inside equip",playback::interruptStage);
    cases("one-piece sleeve cannot acknowledge gloves, same-region items light independently",staged::siblings);
    cases("ambiguous masks, duplicated ARMO and expired visual window",staged::closures);
    cases("64 clothing masks and late meshes, monotonic ring height clock",staged::descentCurve);
    try{
        cases("production session controller with mock SKSE clock, stages, events and pause",playback::verify);
        cases("32 slots x 64 flags, shared skin and identical Gallery/destination look",ownershipRules);
        cases("64 outfit masks x 9 frame rates, pause, repeated tick, stale epoch",state);
        cases("late frame, 3s stall, drop expired audio, no double transition",hitch);
        cases("105 NIF layers, monotonic sweep, aligned rays, absent wings, late armor, low flash",graphics);
        cases("manual/automatic eligibility, protection, race policy, TRX conservative no-op",filtering);
        cases("HKX marker order, 4 clocks x 4 start offsets, stale notifications, skeleton fit",motion);
        cases("real leaf code with mock scene graph, 4512 interruptions, foreign shaders and ownership",fixture::leases);
        cases("production graph-event sink with mock source, follower, stale teardown, duplicates",fixture::sink);
        cases("production biped traversal, delayed child, same-size swap, orphan, Gallery, late model and protected skin",outfits::verify);
        cases("same-pointer crown and cuff ownership release, reacquisition and single contact",outfits::resumeOwnedRoot);
        cases("plan mask, omitted headgear, accessory policy, transmog and extra pieces",policyTest);
        cases("dissolve by shape, immutable material alpha, close, slots and paired reveal",fadeTest);
        cases("live single-mesh handoff, shader swap, combined armor and protected actor",rigTest);
        cases("real configure with AWU, transmog, protected slot, accessories and Visibility50 transfer",handoffTest);
        cases("bounded armor contacts, side isolation, stale SMP, skeleton fallback at 24-144 fps",contactTest);
        cases("late gear smooth reveal, no replay on rebuild and no waiting at settle",lateTest);
        cases("NIF catalogue including Shattered Royal and both native PSQ bodies",catalogueTest);
        cases("captured Ageha/DX/Helena assembly and gallery occlusion under 4 trace inputs",recordedScenes);
        cases("v052 main score, DSR foreign effects, shared property, interruption and no body glow",recorded52);
        cases("v052 cast priority, transient settings and one-shot original removal",reservations52);
        cases("immutable alpha and shader takeover, shared materials, slot turnover and transient property references",immutableGear);
        cases("late restoration clock, six shatter cues, no gameplay time drift or premature expiry",releaseTests);
        cases("Gallery post-task rebind, protected accessories, switch, cancel and world guard",galleryTests);
        cases("long presents split pending impacts without refiring and let expired items pass",longFrameTest);
        cases("owned wing grant, missing and revoked spells, no external material writes",wingReceiptTest);
        cases("armor + ARMA, path, body and race cache isolation and bounded prefetch",modelsTest);
        cases("production early issue and slot-52 coroutine with two timed callback fixtures",gear::run);
        cases("52 mask closure, original slot retention, no double writes and legacy branches",laneTest);
        cases("short return, scene, flight, cancellation, saved ownership and no new idle",returnTest);
        cases("real return garment exchange, embedded skin and surviving accessories",returnWardrobe);
        cases("contact and isolation under data loss and stale callbacks",missingTest);
        if(failures)return 3;
        std::cout<<"PASS groups="<<checks<<" samples="<<samples<<"\n";return 0;
    }catch(const std::exception& e){std::cout<<e.what()<<'\n';return 3;}
}
