#include <algorithm>
#include <array>
#include <format>
#include <chrono>
#include <filesystem>
#include <string>
#include <cassert>
#include <iostream>
#include <memory>
#include "ScarletPolicy.h"
#include "paths.inc"
namespace tattooVisibility42 {bool flowOn=true;}
namespace external33{bool HasResource(const char*){return true;}}
namespace psq::tattoo{bool sameTexture(std::string a,std::string b){return a==b;}}
namespace SKSE::log{void info(...){}void warn(...){}}
namespace RE{
using BSFixedString=std::string;
template<class T>struct Ptr{T* p{};T* get(){return p;}void reset(T* t=nullptr){p=t;}T* operator->(){return p;}operator bool()const{return p!=nullptr;}};
template<class T>using NiPointer=Ptr<T>;
template<class T>using BSTSmartPointer=std::shared_ptr<T>;
template<class T>auto make_smart(){return std::make_shared<T>();}
struct NiTexture{std::string name;};
struct BSShaderManager{static void GetTexture(const char* s,bool,Ptr<NiTexture>& t,bool){
 auto path=std::filesystem::path(s);auto k=path.parent_path().filename();assert(std::filesystem::exists(std::filesystem::path("flowdata")/k/path.filename()));
 static NiTexture pool[1000];static int i=0;t.reset(&pool[i++]);t->name=s;
}};
namespace BSGraphics{enum class DepthStencilDepthMode{kTest};enum class TextureAddressMode{kClampSClampT};}
struct NiColorA{float a,b,c,d;};
struct BSEffectShaderData{bool ignoreTextureAlpha,ignoreBaseGeomTexAlpha;BSGraphics::DepthStencilDepthMode zTestFunc;BSGraphics::TextureAddressMode textureClampMode;NiColorA fillColor;float baseFillScale,baseRimAlpha,edgeExponent,baseFillAlpha;Ptr<NiTexture> baseTexture;};
struct BSShaderProperty{
 NiTexture base;int* material=(int*)this;BSTSmartPointer<BSEffectShaderData> effectData;
 void SetEffectShaderData(BSTSmartPointer<BSEffectShaderData> e){effectData=e;}
 NiTexture* GetBaseTexture(){return &base;}bool AcceptsEffectData(){return true;}
};
struct NiAVObject{
 Ptr<BSShaderProperty> shaderProperty;
 auto* AsGeometry(){return this;}auto* GetObjectByName(std::string){return this;}auto& GetGeometryRuntimeData(){return *this;}bool GetAppCulled(){return false;}
};
struct PlayerCharacter:NiAVObject{auto* Get3D(bool){return this;}};
}
struct {bool Contains(RE::NiAVObject*){return false;}}ownership;
namespace inkPulse { using Clock=std::chrono::steady_clock;void wakeDaily(){}}
#include "FlowV5.inc"
int main(){
 using namespace inkPulse::flow;
 RE::PlayerCharacter player;RE::BSShaderProperty p;player.shaderProperty.reset(&p);
 auto& t=tracks[0];p.base.name=InkFileV5("Rank",10);
 bind("PSQ_PlayerTattoo","Body",p.base.name.c_str(),1);
 for(int i=0;i<50;i++){
  t.step(&player,i);assert(p.effectData);
  assert(p.effectData->baseTexture->name.ends_with(std::format("Rank10\\{:02}.dds",i)));
 }
 auto other=RE::make_smart<RE::BSEffectShaderData>();p.effectData=other;
 t.step(&player,4);assert(p.effectData==other);
 p.effectData.reset();t.step(&player,2);assert(p.effectData);
 p.base.name="foreign.dds";t.step(&player,3);assert(!p.effectData);
 p.base.name=InkFileV5("Rank",10);assert(tick(&player));assert(p.effectData);
 tattooVisibility42::flowOn=false;assert(!tick(&player)&&!p.effectData);
 tattooVisibility42::flowOn=true;bind("PSQ_PlayerTattoo","Body","foreign.dds",1);assert(!tick(&player));
 bind("PSQ_BuiltinHands","Hands",InkRegionV5(1,4).c_str(),1);
 bind("PSQ_BuiltinFace","Face",InkRegionV5(3,7).c_str(),1);
 assert(!tracks[1].path.empty()&&!tracks[2].path.empty());
 drop("PSQ_BuiltinHands");assert(tracks[1].path.empty());
 clear();assert(!tick(&player));
 std::cout<<"PASS 50-frame sequence, takeover, foreign texture, toggle, region cleanup";
}
