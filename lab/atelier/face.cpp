#include <cassert>
#include <cstdio>
#include <string>
#include <string_view>
#include <cstring>
#include <memory>
#include "atelier/ShellEvidence53.h"
using Name=std::string;
struct Key{int owner=31;};
namespace psq::tattoo{bool equalPathChars(std::string_view x,std::string_view y){return !_stricmp(Name(x).c_str(),Name(y).c_str());}}
namespace art52=psq::atelier;
struct Aura51{static bool contains(const char*a,const char*w){for(;*a;++a)if(!_strnicmp(a,w,strlen(w)))return true;return false;}};
namespace SKSE::log{void info(auto...){}}
namespace RE{
struct BSShaderMaterial{
 enum class Type{kLighting};enum class Feature{kFaceGen=4,kFaceGenRGBTint=5};
 Type GetType()const{return Type::kLighting;}
 Feature f=Feature::kFaceGenRGBTint;
 Feature GetFeature()const{return f;}
};
struct BSTextureSet{enum class Textures{kDiffuse};std::string name="textures\\Actors\\Character\\Female\\FemaleHead.dds";const char* GetTexturePath(Textures)const{return name.c_str();}};
struct Image{std::string name="textures\\OSkin\\Bijin Skin CBBE\\actors\\character\\female\\femalehead.dds";};
struct BSLightingShaderMaterialBase:BSShaderMaterial{std::shared_ptr<BSTextureSet>textureSet=std::make_shared<BSTextureSet>();std::shared_ptr<Image>diffuseTexture=std::make_shared<Image>();};
}
struct Prop{RE::BSLightingShaderMaterialBase m;RE::BSShaderMaterial* material=&m;};
struct AV{AV* parent=nullptr;bool culled=false;bool GetAppCulled(){return culled;}void SetAppCulled(bool b){culled=b;}};
struct Geo:AV{
 Name name="FemaleHead";bool fod=false;
 std::shared_ptr<Prop>shaderProperty=std::make_shared<Prop>();
 Geo& GetGeometryRuntimeData(){return *this;}
 bool GetExtraData(Name){return fod;}
};
struct FaceBoundary52{enum class Part{kFace};struct Source{Geo*mesh;};};
struct Own{bool owns=false;bool Contains(Geo*){return owns;}}ownership;
struct Player{
 Geo* actual=nullptr;Geo* appointed=nullptr;
 Player*GetFaceNodeSkinned(){return this;}
 Geo*GetObjectByName(Name){return actual;}
 Geo*GetHeadPartObject(FaceBoundary52::Part){return appointed;}
};
#include "shell_test.inc"
int main(){
 for(int test=0;test<15;++test){
 Geo a,b;a.name="00KLH_FemaleHeadNordVampire";a.shaderProperty->m.f=RE::BSShaderMaterial::Feature::kFaceGen;Player p{&a,&a};ownership.owns=false;
 switch(test){
 case 1:a.name="FemaleHead";break;
 case 2:b.name="Face [Ovl0]";break;
 case 3:b.name="Face [Ovl1]";break;
 case 4:b.name="Face [Ovl15]";break;
 case 5:b.fod=true;break;
 case 6:b.shaderProperty->m.f=RE::BSShaderMaterial::Feature::kFaceGen;break;
 case 7:b.shaderProperty->m.textureSet->name="textures\\tattoo.dds";break;
 case 8:b.shaderProperty->m.diffuseTexture->name="textures\\tattoo.dds";break;
 case 9:p.appointed=&b;break;
 case 10:p.actual=nullptr;break;
 case 11:a.culled=true;break;
 case 12:ownership.owns=true;break;
 case 13:b.shaderProperty=a.shaderProperty;break;
 case 14:b.shaderProperty->m.diffuseTexture.reset();break;
 }
 checkShell(&p,{&a},&b,{});
 assert(a.culled==(test==11));assert(b.culled==(test==0));
 }
 puts("OSkin double head + 14 protected/ambiguous cases passed");
}