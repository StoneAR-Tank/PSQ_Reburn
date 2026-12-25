// Real daily controller with a small fake scene graph and texture service.
#include "ScarletPolicy.h"
#include "TattooVisibility42.h"
#include "atelier/InkChoice.h"
#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <chrono>
#include <filesystem>
#include <string>
#include <cmath>
#include <set>
using std::string;
namespace tattooVisibility42 { bool flowOn=true; }
namespace SKSE::log { void info(auto...){ } void warn(auto...){ } }
namespace external33{
bool missing=false;
unsigned calls=0;
bool HasResource(const char* file){
    ++calls;
    assert(std::string_view(file).starts_with("Data\\textures\\PSQ\\InkV5Flow\\"));
    return !missing;
}
}
namespace RE {
using BSFixedString=string;
template<class T>using BSTSmartPointer=std::shared_ptr<T>;
template<class T> BSTSmartPointer<T> make_smart(){return std::make_shared<T>();}
template<class T>struct NiPointer{
    T* value=nullptr;
    T* get()const{return value;}
    T* operator->()const{return value;}
    operator bool()const{return value!=nullptr;}
    void reset(T* v=nullptr){value=v;}
};
struct NiTexture{string name;};
namespace BSShaderManager{
std::map<string,NiTexture> pool;
void GetTexture(const char* name,bool,NiPointer<NiTexture>& slot,bool){
    auto& value=pool[name];value.name=name;slot.reset(&value);
}
}
struct NiColorA{NiColorA()=default;NiColorA(float,float,float,float){}};
namespace BSGraphics{
enum class DepthStencilDepthMode{kDisabled,kTest};
enum class TextureAddressMode{kClampSClampT};
}
struct BSEffectShaderData{
    bool ignoreTextureAlpha{},ignoreBaseGeomTexAlpha{};
    BSGraphics::DepthStencilDepthMode zTestFunc{};
    BSGraphics::TextureAddressMode textureClampMode{};
    NiColorA fillColor;
    float baseFillScale{},baseRimAlpha{},edgeExponent{},baseFillAlpha{};
    NiPointer<NiTexture> baseTexture;
};
struct BSShaderProperty{
    void* material=this;
    bool supports=true;
    NiTexture tex;
    BSTSmartPointer<BSEffectShaderData> effectData;
    bool AcceptsEffectData(){return supports;}
    NiTexture* GetBaseTexture(){return &tex;}
    void SetEffectShaderData(BSTSmartPointer<BSEffectShaderData> data){effectData=data;}
};
struct NiAVObject{
    struct Runtime{NiPointer<BSShaderProperty> shaderProperty;} rt;
    std::map<string,NiAVObject*> nodes;
    bool hidden=false;
    auto* AsGeometry(){return this;}
    bool GetAppCulled(){return hidden;}
    Runtime& GetGeometryRuntimeData(){return rt;}
    NiAVObject* GetObjectByName(const string& k){return nodes.contains(k)?nodes.at(k):nullptr;}
};
struct PlayerCharacter{
    NiAVObject root,face;
    bool loaded=true;
    auto* Get3D(bool){return loaded?&root:nullptr;}
    auto* GetFaceNodeSkinned(){return &face;}
};
}
struct { bool busy{};bool Contains(RE::NiAVObject*){return busy;} } ownership;
namespace inkPulse { using Clock=std::chrono::steady_clock; unsigned wakes{};void wakeDaily(){++wakes;} }
#include "liveflow.inc"
int main(){
    using namespace inkPulse::flow;
    namespace ink=psq::inkChoice;
    using Effect=RE::BSEffectShaderData;
    for(const char* bad:{"FemaleHead","Face [Ovl]","Face [Ovl001]","Face [Ovl1024]",
        "Face [Ovl-1]","Body [Ovl2]","Face [Ovl0]x","Head [Ovl3]","Face [SOvl0]",""})
        assert(!ink::overlay(2,bad));
    assert(ink::overlay(2,"Face [Ovl1023]")&&!ink::overlay(3,"Face [Ovl2]"));
    constexpr const char* keys[]{"PSQ_PlayerTattoo","PSQ_BuiltinHands","PSQ_BuiltinFace"};
    constexpr const char* nodes[]{"Body [Ovl23]","Hands [Ovl1]","Face [Ovl5]"};
    RE::PlayerCharacter p;
    RE::BSShaderProperty mat[3];
    RE::NiAVObject region[3];
    for(int i=0;i<3;++i){
        (i==2?p.face:p.root).nodes[nodes[i]]=&region[i];
        region[i].rt.shaderProperty.reset(&mat[i]);
    }
    std::set<string> unique;
    for(int level=1;level<=10;++level){
        auto paths=std::array{InkFileV5("Rank",level),InkRegionV5(1,level),InkRegionV5(3,level)};
        unsigned total=0;
        for(int i=0;i<3;++i){
            auto& file=paths[i];mat[i].tex.name=file;
            inkPulse::flow::bind(keys[i],nodes[i],file.c_str(),.75f);
            bool enabled=level>i;
            assert(enabled==!tracks[i].node.empty());
            if(enabled){++total;unique.insert(file);}
        }
        assert(tick(&p));
        for(int j=0;j<100;++j)for(int i=0;i<3;++i)if(!tracks[i].node.empty()){
            tracks[i].step(&p.root,j%count,i==2?&p:nullptr);
            auto data=mat[i].effectData;
            assert(data&&data->baseTexture&&data==tracks[i].layer);
            assert(data->zTestFunc==RE::BSGraphics::DepthStencilDepthMode::kTest);
            assert(std::abs(data->baseFillAlpha-.48f)<.0001f);
            assert(data->baseTexture->name.ends_with(std::format("\\{:02}.dds",j%count)));
        }
        int cached=0;
        for(auto& t:tracks)for(auto& frame:t.cache)if(frame)++cached;
        assert(cached==int(total*count)&&cached<=150);
    }
    assert(unique.size()==19&&RE::BSShaderManager::pool.size()==950&&external33::calls==950);
    auto foreign=std::make_shared<Effect>();
    mat[0].effectData=foreign;assert(tick(&p));
    assert(mat[0].effectData==foreign&&!tracks[0].layer);
    drop(keys[0]);assert(mat[0].effectData==foreign);
    region[1].hidden=true;ownership.busy=true;assert(tick(&p));
    assert(!mat[1].effectData&&!mat[2].effectData);
    region[1].hidden=false;ownership.busy=false;assert(tick(&p));
    assert(mat[1].effectData&&mat[2].effectData);
    mat[2].tex.name="AnotherMod\\Face10.dds";assert(tick(&p)&&!mat[2].effectData);
    mat[2].tex.name=InkRegionV5(3,10);assert(tick(&p)&&mat[2].effectData);
    inkPulse::flow::bind(keys[2],"FemaleHead",mat[2].tex.name.c_str(),1.f);
    assert(!mat[2].effectData&&tracks[2].node.empty());
    inkPulse::flow::bind(keys[2],nodes[2],"Foreign\\Face10.dds",1.f);
    assert(tracks[2].node.empty());
    inkPulse::flow::bind(keys[2],nodes[2],mat[2].tex.name.c_str(),NAN);
    assert(tracks[2].node.empty());
    p.loaded=false;assert(!tick(&p));p.loaded=true;
    for(auto& t:tracks)for(auto& frame:t.cache)assert(!frame);
    external33::missing=true;
    inkPulse::flow::bind(keys[1],nodes[1],mat[1].tex.name.c_str(),1.f);
    assert(tick(&p)&&!mat[1].effectData);
    tattooVisibility42::flowOn=false;assert(!tick(&p));
    assert(mat[0].effectData==foreign);
    std::cout<<"PASS V5 daily track 10 ranks, 950 frames, max 150 live refs, face fallback, ownership, missing resources and unload\n";
}
