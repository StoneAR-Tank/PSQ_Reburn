#include <cstdio>
#include <cstring>
#include <cassert>
#include <memory>
#include <vector>
#include <set>
#include <algorithm>
#include "../main/native/Aura51.h"
#include "../main/native/Rosette.h"
namespace rc=psq::coronation;
namespace light51=psq::aura51;
template<class T>using Ref=std::shared_ptr<T>;
using Name=const char*;
using Form=unsigned;
struct Geo;
struct X {float scale=1;X Invert(){return {};} rc::P translate;rc::P operator*(rc::P v){return v;}};
struct AV { X world; Geo* geom{};AV* GetObjectByName(Name){return nullptr;} };
namespace RE{
struct NiTexture{};
struct NiColorA{NiColorA(float=0,float=0,float=0,float=0){}};
namespace BSGraphics{
enum class DepthStencilDepthMode{kDisabled,kTest};
enum class TextureAddressMode{kClampSClampT};
}
struct BSEffectShaderData{
 Ref<NiTexture> baseTexture;
 bool ignoreTextureAlpha,ignoreBaseGeomTexAlpha;
 BSGraphics::DepthStencilDepthMode zTestFunc;
 BSGraphics::TextureAddressMode textureClampMode;
 NiColorA fillColor,rimColor;float edgeExponent,baseFillAlpha,baseRimAlpha,baseFillScale;
};
template<class T> Ref<T> make_smart(){return std::make_shared<T>();}
struct Art {const char* name;auto GetModel(){return name;}};
struct Base {struct {Art* hitEffectArt;} data;};
struct Effect{Base* baseEffect;};
struct SpellItem {std::vector<Effect*> effects;};
struct TESForm{static inline SpellItem* spell{};template<class T>static T* LookupByID(unsigned){return spell;}};
struct TESObjectARMO{int GetFormID(){return 17;}template<class T>T* As(){return this;}};
struct ModelReferenceEffect{bool finished;unsigned target;Art* artObject;Geo* geo;AV* Get3D(){return new AV{{},geo};}};
namespace BSContainer {enum class ForEachResult{kContinue};}
struct ProcessLists {ModelReferenceEffect fx;static ProcessLists* GetSingleton(){static ProcessLists p;return &p;}void ForEachModelEffect(auto fn){fn(&fx);}};
}
using Glow=Ref<RE::BSEffectShaderData>;
struct Property {
 const void* material=this;int refs=1;Glow effectData;
 int GetRefCount(){return refs;}bool AcceptsEffectData(){return true;}
 void SetEffectShaderData(Glow x){effectData=x;}
};
struct Geo {
 bool hidden{};struct{float radius=48;}worldBound;
 struct RT {Ref<Property> shaderProperty=std::make_shared<Property>();}rt;
 RT& GetGeometryRuntimeData(){return rt;}bool GetAppCulled(){return hidden;}
};
bool personal=false;
bool sensitive(Geo*,Property*){return personal;}
struct {bool Contains(Geo*){return false;}} ownership;
struct Player{
 unsigned GetHandle(){return 14;}bool HasSpell(auto){return true;}
 struct Biped{struct {RE::TESObjectARMO* item{};Ref<AV> partClone;}objects[32];}b;
 auto* GetBiped(bool){return &b;}
};
struct Suit{
 unsigned wingSpell{},ids[6]{};std::set<Form> outgoingIDs;
 struct L{bool retired;int group;Ref<Geo>geom;bool original;Form item;Glow shell;Ref<Property> prop;};
 std::vector<L> leases;
};
bool gentle=false;
auto white=std::make_shared<RE::NiTexture>();
using Node=AV;
#define _strnicmp _strnicmp
struct Probe {
 bool reverse=false;
 const char* kind="none"; unsigned wingFrames=0,traces=0;
 void play(Player*,int,const char*){}
 void walk(AV* a,auto f){if(a&&a->geom)f(a->geom);}
 #include "probe.inc"
int main(){
 Probe p;Geo g;auto& s=g.rt.shaderProperty;
 // Mock properties are stack-owned via the RT. Do not construct a second owning pointer.
 auto ink=std::make_shared<RE::NiTexture>();
 personal=true;assert(!p.lightWing(&g,ink,.9f)&&!s->effectData);personal=false;
 assert(!p.lightWing(&g,{},.9f)&&!p.lightWing(&g,ink,0.f)&&!s->effectData);
 s->refs=2;assert(!p.lightWing(&g,ink,.9f));s->refs=1;
 assert(p.lightWing(&g,ink,.9f));
 auto a=s->effectData;
 assert(a->baseTexture==ink&&a->ignoreTextureAlpha&&!a->ignoreBaseGeomTexAlpha&&a->zTestFunc==RE::BSGraphics::DepthStencilDepthMode::kTest);
 auto foreign=std::make_shared<RE::BSEffectShaderData>();s->effectData=foreign;p.release();
 assert(s->effectData==foreign&&!p.lightWing(&g,ink,.9f));
 s->effectData.reset();assert(p.lightWing(&g,ink,.9f));p.release();assert(!s->effectData);
 RE::Art art{"Feathered wings/Old wings black.nif"};RE::Base b{&art};RE::Effect e{&b};RE::SpellItem spell{{&e}};
 RE::TESForm::spell=&spell;auto& fx=RE::ProcessLists::GetSingleton()->fx;fx={false,18,&art,&g};
 Suit suit;Player player;AV root;suit.wingSpell=1;
 auto run=[&](){rc::Frame f{};p.wings(&player,&root,p.reverse?.45f:5.12f,suit,f,rc::fallback(),1,0,.9f);return f[34].enabled()&&f[41].enabled();};
 assert(!run()&&!s->effectData);
 fx.target=14;assert(run()&&s->effectData&&std::string_view(p.kind)=="Feather");p.release();
 art.name="Dragon.nif";p.reverse=true;assert(run()&&std::string_view(p.kind)=="Bat");p.release();
 fx.finished=true;assert(!run());suit.wingSpell=0;
 RE::TESObjectARMO armor;player.b.objects[12]={&armor,std::make_shared<AV>(AV{{},&g})};
 p.reverse=false;suit.ids[1]=33;assert(!run());
 suit.ids[1]=17;assert(run()&&std::string_view(p.kind)=="Static");
 p.release();assert(!s->effectData);
 puts("PASS actual binding & wing code with mock scene: no theft, interrupt, foreign actor, stale effect, feather, bat, static and both trails");
}
