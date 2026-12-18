#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <format>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using String=std::string;using Tag=int;
struct Slot {int selection,part;};
namespace RE {
struct TESObjectARMO {const char* name;Slot slot;const char* GetName()const{return name;}};
struct TESDataHandler {static auto GetSingleton(){static TESDataHandler instance;return &instance;}};
struct TESQuest{};
template<class T>using BSTSmartPointer=std::shared_ptr<T>;
namespace BSScript {
struct Value {float value{};String text;bool IsInt()const{return true;}bool IsString()const{return true;}
    float GetFloat()const{return value;}int GetSInt()const{return int(value);}const String& GetString()const{return text;}};
using Array=std::vector<Value>;
}}
struct Row {String value;int flags;};
struct Fixture {
    std::map<String,RE::BSScript::Value> fields;
    std::map<String,std::shared_ptr<RE::BSScript::Array>> arrays;
    std::map<String,RE::TESObjectARMO*> armors;std::map<String,Row> rows;bool current=true;int hits=0;
} save;
namespace snapshot50{
struct Job{Fixture* q;RE::TESQuest* quest;
    const RE::BSScript::Value& field(const char* k){return q->fields[k];}
    bool flag(const char* k){return field(k).value!=0;}int integer(const char* k){return field(k).GetSInt();}
    template<class T> T* prop(const char* k){return q->armors[k];}};
bool job(Job& j,RE::TESQuest* q,int id){j={&save,q};return q&&id==1&&save.current;}
struct Page {
    std::map<String,Row> rows;
    void add(String k,String,String v,int f,String){rows[k]={v,f};}
    void toggle(String k,String,bool v,int f=0){rows[k]={v?"on":"off",f};}
    void slider(String k,String,float v,bool=false,int f=0){rows[k]={std::to_string(v),f};}
    void color(String k,String,int v){rows[k]={std::to_string(v),0};}
    bool publish(int){if(!save.current)return false;save.rows=rows;return true;}
};}
struct Result {std::chrono::steady_clock::time_point drawRequested=std::chrono::steady_clock::now();};
template<class F>void edit(int,F f){Result r;f(r);}
bool IsReady(Tag*){return true;}bool ResolveHairChoice(Tag*,int i){return i==1;}
namespace SKSE::log{template<class...A>void info(A&&...){}template<class...A>void warn(A&&...){}}
namespace outfitPlanner28{
constexpr std::array pieceFields{"chest","boots","gloves","horn","tail","wings"};
auto ArrayField(Fixture* q,const char* k){return q->arrays[k];}
Slot Identify(RE::TESDataHandler&,RE::TESObjectARMO* a){return a->slot;}
bool ResolveHornSource(Fixture* q,int& i){if(q->fields["optionalKey"].text.empty())return true;
    if(!q->fields["OptionalHornCatalogReady"].value)return false;i=9;return true;}
bool MissingPart42(int s,int p){return s==2&&p==4;}
}
namespace runtime34{
bool PartSelected(snapshot50::Job&j,int i){return j.flag(outfitPlanner28::pieceFields[i]);}
int StoredMode(snapshot50::Job&j,const char* k,bool){auto i=j.integer(k);return i>=0&&i<=2?i:1;}
int Rank(snapshot50::Job&j){return j.integer("rank");}}
namespace catalog38{String PartName(Tag*,RE::TESQuest*,int,int choice){return std::format("Set {}",choice);}}
#include "TransformDraw51.inc"
int main(){
    RE::TESQuest q;auto draw=[&](String eye="translated",String awu="AWU"){
        assert(transform51::Transform(nullptr,1,&q,"Skin",false,true,awu,eye));assert(save.rows.size()==38);};
    for(auto p:outfitPlanner28::pieceFields)save.fields[p].value=1;
    save.fields["HenshinBody"].value=1;save.fields["HenshinEyes"].value=1;save.fields["SuccubusEyeMaterialSelection"].value=1;
    save.fields["TransformPresetName"].text="OCumGutters";save.fields["HenshinWings"].value=1;save.fields["AWUWingID"].value=25;
    save.fields["rank"].value=9;save.fields["HenshinBuffMode"].value=1;save.fields["ContinuousAbilityMode"].value=2;
    save.fields["EnableSuccubusSpellBooster"].value=1;save.fields["SuccubusHairSelection"].value=1;
    auto& a=save.arrays["TransformPartSources"]=std::make_shared<RE::BSScript::Array>();
    for(auto x:{1,100,7,6,2})a->push_back({float(x),{}});
    draw();
    auto val=[](String k){return save.rows.at(k).value;};
    assert(val("BodySelection")=="OCumGutters" && val("SwitchWings")=="AWU");
    assert(val("TransformPart0")=="Set 1" && val("TransformPart1")=="Set 100" && val("TransformPart2")=="Set 7");
    assert(val("TransformPart4")=="$PSQ_PartSwitchOff" && val("SuccubusEyeMaterial")=="translated");
    assert(val("BCNGTransformSkin")=="Skin" && save.rows.at("BCNGTransformSkin").flags==1);
    assert(val("TransformHairMenu")=="BDOR Sharvis" && val("EnableSuccubusSpellBooster")=="on");
    assert(std::stof(val("HenshinBuffRateHealth"))==90 && val("ArmorCurrent")=="450 点");
    (*a)[2].value=0;save.fields["SuccubusOutfitSelection"].value=5;draw();
    assert(val("TransformPart2")=="$PSQ_PartSwitchOff");
    save.fields["TransformPresetName"].text.clear();save.fields["BCNGSelectedPresetId"].text="stored-id";
    a.reset();RE::TESObjectARMO external{"Mod gloves",{0,-1}},wings{"wings",{8,5}},chest{"Legacy UBE",{5,0}};
    save.armors["gloves"]=&external;save.armors["chest"]=&chest;save.armors["PSQSuccubusWings"]=&wings;
    save.fields["AWUWingID"].value=0;save.fields["optionalKey"].text="external.esp|123";save.armors["horn"]=&external;
    save.fields["SuccubusHairSelection"].value=3;save.fields["HenshinBuffMode"].value=2;save.fields["HenshinBuffRateHealth"].value=-20;
    save.fields["SuccubusArmorMagnitude"].value=13;save.arrays["TransformEyeNames"]=std::make_shared<RE::BSScript::Array>(1,RE::BSScript::Value{0,"cached eye"});
    draw("","");
    assert(val("BodySelection")=="stored-id" && val("TransformPart0")=="Set 5" && val("TransformPart2")=="Mod gloves");
    assert(val("TransformPart3")=="Mod gloves" && val("TransformHairMenu").starts_with("BDOR Paramella（"));
    assert(val("SwitchWings")=="$PSQ_OutfitWing8" && val("SuccubusEyeMaterial")=="cached eye");
    assert(std::stof(val("HenshinBuffRateHealth"))==0 && val("ArmorCurrent")=="117 点");
    save.fields["BCNGSelectedPresetId"].text.clear();save.fields["SuccubusBodySelection"].value=4;draw();
    assert(val("BodySelection")=="Demonic Body");
    save.fields["HenshinBody"].value=0;save.fields["HenshinEyes"].value=0;save.fields["HenshinWings"].value=0;
    save.fields["boots"].value=0;draw();assert(val("BodySelection")=="$PSQ_BodyNoChange" && val("TransformPart1")=="$PSQ_PartSwitchOff");
    assert(val("SwitchWings")=="$PSQ_WingsSwitchOff" && val("SuccubusEyeMaterial")=="$PSQ_EyeNoChange");
    save.current=false;assert(!transform51::Transform(nullptr,1,&q,"",false,true,"",""));
}
