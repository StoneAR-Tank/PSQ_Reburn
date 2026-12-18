#include <json.hpp>
#include "../main/native/Daedra52.h"
#include "../main/native/EquipmentPlan.h"
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstring>
using namespace psq::seducer;
#define CHECK(expr) do{if(!(expr)) throw std::runtime_error(#expr);}while(false)
namespace fs=std::filesystem;
Json sample(int i){
    Json x={{"version",{{"signature",1163086675u},{"formatVersion",3}}},
            {"actor",{{"weight",42.0+i},{"hairColor",200+i}}},
            {"headParts",Json::array({{{"type",i},{"formIdentifier","Skyrim.esm|001234"}}})},
            {"tintInfo",Json::array({{{"index",i},{"texture","makeup.dds"}}})},
            {"mods",Json::array()},{"modNames",Json::array()},
            {"morphs",{{"default",{{"morphs",std::vector<int>(19,i)},{"presets",{0,1,-1,4294967295u}}}},
                 {"custom",Json::array({{{"name","nose"},{"value",i}}})},
                 {"sculpt",Json::array({{{"vertices",32},{"host","Head.tri"},{"data",Json::array({{0,1,2,3}})}}})}}}};
    for(auto k:{"bodyMorphs","skinOverrides","overrides","transforms","privateData"})x[k]=Json::array({k,i});
    return x;
}
void roundtrip(const Json& a,const Json& b){
    CHECK(supported(a)&&supported(b));
    auto human=extract(a),daedra=extract(b);
    auto next=compose(a,daedra);
    CHECK(next.is_object()&&next.at("version")==a.at("version"));
    auto expected=daedra;
    expected["version"]=a.at("version"); // only the current RaceMenu runtime header may be loaded
    CHECK(extract(next)==expected);
    CHECK(next.at("actor").at("weight")==a.at("actor").at("weight"));
    CHECK(!daedra.at("actor").contains("weight"));
    for(auto k:{"bodyMorphs","skinOverrides","overrides","transforms","privateData"}){
        CHECK(!human.contains(k)&&!daedra.contains(k));
        if(a.contains(k))CHECK(next.at(k)==a.at(k));
        else CHECK(!next.contains(k));
    }
    CHECK(compose(next,human)==a);
    next["actor"]["weight"]=12.5;
    next["overrides"]={"SlaveTats","custom"};
    auto back=compose(next,human);
    CHECK(back["actor"]["weight"]==12.5 && back["overrides"]==next["overrides"]);
}
void headIds(){
    auto light=[](std::string_view n){return n=="Light.esp"?1:n=="Skyrim.esm"?0:-1;};
    auto lookup=[](std::string_view n,unsigned local,bool texture)->unsigned {
        if(n=="Light.esp"&&local==(texture?0x811u:0x801u))return 0xfe314000u|local;
        if(n=="Skyrim.esm"&&!texture&&local==0x1234u)return local;
        return 0;
    };
    auto face=sample(1);
    face["headParts"].push_back(Json{{"type",7},{"formIdentifier","Light.esp|2CF801"},{"formId",0xfe2cf801u}});
    face["actor"]["headTexture"]="Light.esp|2CF811";
    const auto orig=face;
    CHECK(resolveHeads(face,light,lookup));
    CHECK(face["headParts"][1]["formIdentifier"]=="Light.esp|000801");
    CHECK(face["actor"]["headTexture"]=="Light.esp|000811");
    CHECK(face["headParts"][1]["formId"]==0xfe314801u);
    CHECK(face["headParts"][0]["formId"]==0x1234u);
    const auto normalized=face;
    CHECK(resolveHeads(face,light,lookup)&&face==normalized);
    for(const char* bad:{"Absent.esp|2CF801","Light.esp|2CF811","Light.esp|301801","Light.esp|2CF000",
                         "Light.esp|","Light.esp|801x","Light.esp|123456789","Light.esp||801","Light.esp|00"}){
        auto wrong=orig;
        wrong["headParts"][1]["formIdentifier"]=bad;
        CHECK(!resolveHeads(wrong,light,lookup));
    }
    auto wrong=orig;
    wrong["actor"]["headTexture"]="Light.esp|2CF801";
    CHECK(!resolveHeads(wrong,light,lookup));
    CHECK(!localForm(0x810,true,0x01000810));
    CHECK(!localForm(0x810,false,0xfe000810));
    CHECK(!localForm(0x800,false,0xff000800));
    for(unsigned slot=0;slot<4096;slot++){
        auto id=(slot<<12)|0x811u;
        CHECK(localForm(id,true,0xfe000000u|id)==0x811u);
        CHECK(localForm(0x811u,true,0xfe000000u|id)==0x811u);
        CHECK(localForm(id,false,0x01000000u|id)==id);
    }
    std::cout<<"PASS 4096 ESL slots, regular 24-bit IDs, typed head parts and textures, stale IDs rejected\n";
}
void panelSources(){
    std::array<int,count> mapped{};
    for(int p=-1;p<=9;++p)for(int s=-1;s<=5;++s){
        const int slot=sourceSlot(p,s);
        if(slot>=0){CHECK(slot<count);++mapped[slot];}
    }
    CHECK(sourceSlot(5,3)==face && sourceSlot(0,0)==body && sourceSlot(2,0)==claws);
    CHECK(sourceSlot(5,0)==horns && sourceSlot(6,0)==wings && sourceSlot(7,0)==tail);
    CHECK(accessFor(-1,true,true,false)==Access::hidden && accessFor(count,true,true,false)==Access::hidden);
    for(int i=0;i<count;++i){
        CHECK(mapped[i]==1);
        CHECK(accessFor(i,false,true,false)==Access::hidden);
        CHECK(accessFor(i,true,true,true)==Access::locked);
        CHECK(accessFor(i,true,false,false)==(i==body?Access::keepBase:Access::editable));
        CHECK(accessFor(i,true,true,false)==Access::editable);
        Settings state{};bool enabled=false;
        auto before=state.parts;
        int n=(i==face||i==body||i==claws)?2:3;
        for(int step:{-1,1}){
            for(int j=0;j<n;++j){
                int v=state.choice(i,enabled);
                CHECK(state.edit(i,enabled,step)&&state.valid()&&v!=state.choice(i,enabled));
                CHECK(state.edit(i,enabled,-step)&&state.choice(i,enabled)==v);
                CHECK(state.edit(i,enabled,step)&&state.valid());
            }
            CHECK(state.parts==before && !enabled);
        }
    }
}
int main(int argc,char**argv)try{
    panelSources();
    headIds();
    unsigned matrix=0,profiles=0;
    for(unsigned bits=0;bits<32;bits++)for(auto r:{0xd62u,0x807u,0x123u,0u}){
        CHECK(applicable(bits&1,bits&2,bits&4,bits&8,bits&16,r)==(bits==31&&(r==0xd62u||r==0x807u)));
        ++matrix;
    }
    Settings a;
    bool e=false;
    CHECK(a.valid()&&a.choice(wings,true)==psq::seducer::psq&&a.choice(wings,false)==race);
    for(int i=0;i<count;i++){
        auto c=a;
        CHECK(c.edit(i,e));
        CHECK(c.valid());
        CHECK(c.edit(i,e));
        if(i!=face&&i!=body&&i!=claws)CHECK(c.edit(i,e));
        CHECK(!e && c.parts==a.parts);
    }
    auto corrupt=a;corrupt.grants=255;CHECK(!corrupt.valid());
    corrupt=a;corrupt.parts[claws]=0;CHECK(!corrupt.valid());
    corrupt=a;corrupt.reserved=1;CHECK(!corrupt.valid());
    CHECK(!a.edit(-1,e)&&!a.edit(count,e));
    for(unsigned bit=0;bit<32;++bit){
        auto mask=1u<<bit;
        for(auto i:{horns,tail,claws,wings}){
            CHECK(!eligibleMask(i,mask,mask,0)&&!eligibleMask(i,mask,0,mask));
            CHECK(!eligibleMask(i,0,0,0));
            CHECK(!eligibleMask(i,mask|(1u<<22),0,0));
            if(i==tail)CHECK(eligibleMask(i,mask,0,0)==(bit==10));
            if(i==claws)CHECK(eligibleMask(i,mask,0,0)==(bit==31));
            ++matrix;
        }
    }
    // Actual inventory planner. Simulate pre-worn originals, both diagnostics
    // policies and both accessory modes at each of the four DSR positions.
    for(auto bit:{10,18,25,31})for(unsigned flags=0;flags<8;flags++){
        const unsigned form=flags&1 ? 912 : 913;
        std::vector<psq::equipment::Item> equipped{{form,1u<<bit,true}};
        std::array<psq::equipment::Item,8> pieces{};
        pieces[1]={400,4,true};
        pieces[7]={912,1u<<bit,true};
        if(form!=912)pieces[7]={}; // blocked at the adapter
        auto packet=psq::equipment::Plan(pieces,equipped,{form},true,true,flags&2,flags&4);
        CHECK(packet==std::vector<int>({1,0,0,1}));
        ++matrix;
    }
    CHECK(eligibleMask(horns,1u<<18,1u<<14,0)&&eligibleMask(wings,1u<<15,0,0));
    CHECK(!eligibleMask(horns,(1u<<18)|(1u<<14),1u<<14,0));
    for(auto mode:{0,1,2})for(int k=0;k<3;k++)for(unsigned b=0;b<16;b++){
        auto v=preserve(k,mode,b&1,b&2,b&4,b&8);
        CHECK(bool(v)==(mode==1||(k==0?bool(b&13):k==1?bool(b&1):bool(b&2))));
        ++matrix;
    }
    auto s=Mesh::standard,d=Mesh::independent,u=Mesh::unknown;
    CHECK(mesh("Actors/Character/Character Assets/FemaleBody_1.NIF",0)==s);
    CHECK(mesh("meshes/actors/character/daedra-seducer/character assets/femalehands_0.nif",1)==d);
    CHECK(mesh("meshes/actors/character/daedra-seducer/character assets/femalehands_0.nif",2)==u);
    for(auto x:{s,d,u})for(auto y:{s,d,u})for(auto z:{s,d,u})for(unsigned b=0;b<4;b++){
        CHECK(allowShape({x,y,z},b&1,b&2)==((x==s&&y==s&&z==s)||(x==d&&y==d&&z==d&&b==3)));
        ++matrix;
    }
    CHECK(validLegacy("12345")&&!validLegacy("../01")&&!validLegacy("000001")&&!validLegacy(""));
    auto h=sample(0),v=sample(1);
    h["morphs"]["default"]["morphs"][18]=3.402823466385289e38;
    roundtrip(h,v);roundtrip(v,h);
    for(int n=0;n<13;n++){
        auto bad=v;
        switch(n){
        case 0:bad["version"]["signature"]=0;break;
        case 1:bad["morphs"]["default"]["presets"].clear();break;
        case 2:bad["headParts"][0]["formIdentifier"]=false;break;
        case 3:bad["morphs"]["sculpt"][0]["data"][0][0]=32;break;
        case 4:bad["morphs"]["custom"][0]["value"]=nullptr;break;
        case 5:bad["morphs"]["sculptDivisor"]=0;break;
        case 6:bad["morphs"]["default"]["morphs"][0]=INFINITY;break;
        case 7:bad["tintInfo"][0]["index"]=-1;break;
        case 8:bad["morphs"]["default"]["morphs"].push_back(0);break;
        case 9:bad["actor"]["hairColor"]=-4;break;
        case 10:bad["mods"].push_back({{"index",0},{"name",42}});break;
        case 11:bad["modNames"].push_back(Json::object());break;
        case 12:bad["morphs"]["default"]["presets"][0]=1.5;break;
        }
        CHECK(!supported(bad)&&compose(h,bad).is_null());
    }
    if(argc==2){
        auto prev=h;
        for(auto& f:fs::recursive_directory_iterator(argv[1])){
            if(f.path().extension()!=".jslot"||!f.is_regular_file())continue;
            auto j=Json::parse(std::ifstream(f.path(),std::ios::binary));
            roundtrip(j,prev);roundtrip(prev,j);
            prev=std::move(j);++profiles;
        }
        CHECK(profiles>0);
    }
    std::cout<<"PASS "<<matrix<<" policy cases, settings and face export, 13 malformed presets blocked, "<<profiles<<" external profiles bidirectional\n";
    return 0;
}catch(const std::exception& e){std::cerr<<"FAILED: "<<e.what()<<'\n';return 2;}
