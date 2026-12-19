// Use production channel interpolation, key scope and part dispatch. The mock
// below models only geometry delta work, not the game's renderer or timings.
#include <cassert>
#include <iostream>
#include <unordered_set>
#include <stdexcept>
#include <numeric>
#include <memory>
#include <sstream>
#include "SmoothMorph50.h"
namespace m50=psq::morph50;
using Name=std::string;
template<class T> using Ref=std::shared_ptr<T>;
#define PSQ_B04_TEST_TRI 1
namespace RE{
    struct BSResourceNiBinaryStream {
        struct Data{unsigned totalSize;};
        Data info;
        Data* stream=&info;
        static inline unsigned n=8;
        static inline unsigned char last{};
        static inline bool ok=true;
        explicit BSResourceNiBinaryStream(const std::string&):info{n}{}
        bool good()const{return ok;}
        bool read(unsigned char* out,unsigned length){
            if(length!=8)return false;
            std::copy_n("PIRT",4,out);out[7]=last;return true;
        }
    };
    struct NiStringExtraData{const char* value;};
}
template<class T>T netimmerse_cast(RE::NiStringExtraData* p){return p;}
namespace external33{
    unsigned probes{};
    bool HasResource(const char* path){
        ++probes;return !std::string_view(path).contains("absent");
    }
}
struct AV{ bool culled{};bool GetAppCulled()const{return culled;}
    RE::NiStringExtraData link{};
    AV* parent{};
    std::vector<Ref<AV>> children;
    unsigned payload{};
    std::vector<float> xyzuv;
    AV* AsNode(){return this;}
    auto& GetChildren(){return children;}
    auto* GetExtraData(const Name& key){
        return key=="BODYTRI"&&link.value?&link:nullptr;
    }
    unsigned GetExtraDataSize()const{return link.value!=nullptr;}
};
struct Part {
    AV *item{},*addon{},*part{};
    Ref<AV> partClone;
};
struct Biped{
    AV* root{};
    Part objects[42]{},bufferedObjects[42]{};
};
struct Player{
    AV host[2];
    Biped rig[2]{{host},{host+1}};
    AV* Get3D(bool first){return &host[first];}
    Biped* GetBiped(bool first){return &rig[first];}
    Ref<AV> add(unsigned i,const char* tag,unsigned payload=0,bool first=false){
        auto p=std::make_shared<AV>();
        p->link.value=tag;p->parent=Get3D(first);p->payload=payload;
        rig[first].objects[i].partClone=p;
        return p;
    }
};
#include "FastMorphB04.inc"
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::to_string(__LINE__)+" "#x);}while(0)
struct Offset{
    unsigned vertex;
    float x,y,z;
};
struct Channel{
    std::string name;
    std::vector<Offset> points;
};
struct Tri{
    unsigned total{};
    std::vector<Channel> rows;
    Tri()=default;
    explicit Tri(const std::filesystem::path& path){
        std::ifstream f(path,std::ios::binary);
        f.exceptions(std::ios::badbit|std::ios::failbit);
        auto read=[&]<class T>(T& v){f.read((char*)&v,sizeof(v));};
        auto u16=[&](){std::uint16_t v;read(v);return unsigned(v);};
        auto label=[&](){
            std::uint8_t n;read(n);
            std::string s(n,0);f.read(s.data(),n);return s;
        };
        char tag[4];read(tag);
        CHECK(std::string_view(tag,4)=="PIRT");
        for(bool uv:{false,true}){
            if(uv&&f.peek()==EOF)break;
            auto shapes=u16();
            for(unsigned i=0;i<shapes;++i){
                auto name=label();auto count=u16();
                unsigned peak=0;
                for(unsigned n=0;n<count;++n){
                    auto& row=rows.emplace_back();
                    row.name=label();float scale;read(scale);
                    CHECK(std::isfinite(scale));
                    auto size=u16();row.points.reserve(size);
                    for(unsigned j=0;j<size;++j){
                        const auto id=u16();
                        const auto x=std::int16_t(u16());
                        const auto y=std::int16_t(u16());
                        const auto z=uv?std::int16_t{}:std::int16_t(u16());
                        row.points.push_back({total+id*3,x*scale,y*scale,z*scale});
                        peak=(std::max)(peak,id+1);
                    }
                }
                total+=peak*3;
            }
        }
        CHECK(f.peek()==EOF);
    }
};
std::vector<Tri> dataSet(1);
struct API{
    unsigned writes{},full{},parts{},failPart{},failWrite{};
    std::uint64_t operations{};
    m50::Values render;
    std::vector<AV*> seen;
    void ClearBodyMorphKeys(Player*,const char* key){
        CHECK(std::string_view(key)==m50::renderKey);
        render.clear();
    }
    void SetMorph(Player*,const char* name,const char* key,float value){
        CHECK(std::string_view(key)==m50::renderKey);
        render[name]=value;
        if(++writes==failWrite)throw std::runtime_error("write failed");
    }
    void paint(AV* part){
        if(part->link.value&&part->payload){
            auto& file=dataSet.at(part->payload);
            part->xyzuv.assign(file.total,0.f);
            for(const auto& c:file.rows){
                auto it=render.find(c.name);
                if(it==render.end())continue;
                float multiplier=it->second;
                for(auto& o:c.points){
                    auto* d=part->xyzuv.data()+o.vertex;
                    d[0]+=o.x*multiplier;d[1]+=o.y*multiplier;d[2]+=o.z*multiplier;
                }
                operations+=c.points.size();
            }
        }
        for(const auto& child:part->children)if(child)paint(child.get());
    }
    void ApplyVertexDiff(Player*,AV* part,bool attaching){
        CHECK(!attaching&&part&&part->parent&&!render.empty());
        seen.push_back(part);
        if(++parts==failPart)throw std::runtime_error("subscriber failed");
        paint(part);
    }
    void ApplyBodyMorphs(Player* p,bool defer){
        CHECK(!defer&&!render.empty());
        ++full;
        // Baseline conservatively deduplicates aliases before geometry work.
        std::unordered_set<AV*> found;
        auto run=[&](const auto& a){
            for(auto& slot:a){
                AV* part=slot.partClone.get();
                if(part&&part->parent&&found.insert(part).second)paint(part);
            }
        };
        for(auto& r:p->rig){run(r.objects);run(r.bufferedObjects);}
    }
};
using fastB04::Presenter;
void coverage(const m50::Plan& plan){
    Player p;
    API r;
    Presenter f;
    auto call=[&](float t,bool body=false,bool outfit=false){
        auto changed=f.draw(r,&p,plan,t,false,false,body,outfit);
        CHECK(r.render.empty());return changed;
    };
    CHECK(!f.draw(r,(Player*)nullptr,plan,.1f,false,false));
    CHECK(!call(-.2f)&&!call(1.2f)&&!call(std::numeric_limits<float>::quiet_NaN()));
    auto a=p.add(2,"body.tri");
    auto b=p.add(1,nullptr);
    b->children.push_back(std::make_shared<AV>());
    b->children[0]->parent=b.get();
    p.rig[0].objects[0].partClone=a;
    p.rig[0].bufferedObjects[5].partClone=a;
    CHECK(call(.1f));CHECK(r.parts==1&&r.seen[0]==a.get()&&r.full==0);
    CHECK(f.stats.aliases==2);
    auto probes=external33::probes;
    CHECK(!call(.1f));CHECK(r.parts==1&&f.stats.coalesced==1);
    auto c=p.add(4,"hands.tri");
    CHECK(call(.1f));CHECK(r.parts==2&&r.seen.back()==c.get());
    CHECK(f.stats.rebindParts==1);
    auto d=p.add(5,"hands.tri",0,true);
    CHECK(call(.1f));CHECK(r.parts==3&&r.seen.back()==d.get());
    CHECK(external33::probes==probes+1);
    auto e=p.add(7,"shoes.tri");e->parent=nullptr;
    CHECK(!call(.1f));CHECK(f.stats.detached==1);
    e->parent=p.Get3D(false);
    CHECK(call(.1f));CHECK(r.seen.back()==e.get());
    auto bChild=std::make_shared<AV>();
    bChild->parent=b.get();bChild->link.value="top.tri";
    b->children[0]=bChild;
    CHECK(call(.1f));CHECK(r.seen.back()==b.get());
    auto changed=std::make_shared<AV>();
    changed->parent=b.get();changed->link.value="top.tri";
    b->children[0]=changed;
    CHECK(call(.1f));CHECK(r.seen.back()==b.get());
    // No topology delta is necessary when BCNG confirms a material refresh.
    const auto confirmed=r.parts;
    CHECK(call(.1f,true,true));CHECK(r.parts==confirmed+5);
    CHECK(!call(.1f));CHECK(call(.1f,true));CHECK(r.parts==confirmed+6&&r.seen.back()==a.get());
    CHECK(!call(.1f));
    // Same slot, new wearer model. Force only the new branch.
    auto body=p.add(2,"other.tri");
    p.rig[0].objects[0].partClone=body;
    p.rig[0].bufferedObjects[5].partClone=body;
    CHECK(call(.1f,true));CHECK(r.seen.back()==body.get());
    CHECK(call(.2f));CHECK(r.full==0);
    auto old=r.parts;f.reset();
    CHECK(call(.2f));CHECK(r.parts==old+5);
    auto malformed=p.add(14,"../invalid.tri");
    CHECK(call(.3f));CHECK(r.full==1);
    malformed->link.value="absent.tri";
    CHECK(call(.4f));CHECK(r.full==2);
    malformed->link.value="leg.tri";
    CHECK(call(.5f));CHECK(r.full==2);
    malformed->parent=body.get();
    CHECK(call(.6f));CHECK(r.full==3); // nested ownership
    malformed->parent=malformed.get();
    CHECK(call(.7f));CHECK(r.full==4); // cyclic parent
    malformed->parent=p.Get3D(false);
    r.failPart=r.parts+2;
    bool threw=false;
    try{call(.8f);}catch(const std::runtime_error&){threw=true;}
    CHECK(threw&&r.render.empty());
    CHECK(call(.8f));
    r.failWrite=r.writes+1;threw=false;
    try{call(.9f);}catch(const std::runtime_error&){threw=true;}
    CHECK(threw&&r.render.empty());
    CHECK(call(.9f));CHECK(call(1.f));CHECK(!call(1.f));
    CHECK(f.stats.reused>0);
    // Verify no cross-frame part references.
    std::weak_ptr<AV> retired=d;
    d.reset();p.rig[1].objects[5].partClone.reset();
    CHECK(retired.expired());
    // A distinct session takes nothing from the first player's cache.
    Player other;auto torso=other.add(2,"baked.tri");
    auto before=r.writes;
    CHECK(f.draw(r,&other,plan,.7f,true,true,true));
    CHECK(r.writes-before==plan.channels.size()&&r.seen.back()==torso.get());
    torso->link.value=nullptr;CHECK(f.draw(r,&other,plan,.9f,false,true,true));
    CHECK(r.full==5);
    using Stream=RE::BSResourceNiBinaryStream;
    constexpr auto path="Data/meshes/PSQ/ExternalOutfits/Ageha/horns.tri";
    CHECK(fastB04::inert(path)&&!fastB04::inert("Data/meshes/ThirdParty/horns.tri"));
    Stream::ok=false;CHECK(!fastB04::inert(path));Stream::ok=true;
    Stream::last=1;CHECK(!fastB04::inert(path));Stream::last=0;
    Stream::n=600;CHECK(!fastB04::inert(path));Stream::n=8;
    Player ps;Presenter draw;API local;
    ps.add(2,"body.tri");
    auto horns=ps.add(11,"PSQ/ExternalOutfits/Ageha/horns.tri");
    ps.add(12,"PSQ/ExternalOutfits/DX/tail.tri");
    CHECK(draw.draw(local,&ps,plan,.2f,false,false)&&local.parts==3);
    CHECK(draw.draw(local,&ps,plan,.4f,false,false)&&local.parts==4&&draw.stats.emptySkipped==2);
    auto nested=std::make_shared<AV>();nested->parent=horns.get();
    nested->link.value="real.tri";horns->children.push_back(nested);
    CHECK(draw.draw(local,&ps,plan,.6f,false,false)&&local.parts==6);
    CHECK(draw.draw(local,&ps,plan,.8f,false,false)&&local.parts==8);
    CHECK(draw.draw(local,&ps,plan,1.f,false,false,false,true)&&local.parts==11);
}

int main(){
    m50::Plan plan;m50::Values values;
    for(int i=0;i<78;++i)values["delta"+std::to_string(i)]=.4f;
    CHECK(plan.prepare({},values,false)&&plan.channels.size()==78);
    coverage(plan);
    for(bool reverse:{false,true}){
        Player p;Presenter draw;API api;
        auto body=p.add(2,"body.tri");
        auto hand=p.add(4,"hands.tri",0,true);
        auto hidden=p.add(8,"hidden.tri");hidden->culled=true;
        auto old=p.add(6,"sleeve.tri");
        std::swap(p.rig[0].objects[6],p.rig[0].bufferedObjects[6]);
        CHECK(draw.draw(api,&p,plan,.25f,false,reverse,false,false,true));
        CHECK(api.parts==1&&api.seen.back()==body.get()&&api.render.empty());
        CHECK(draw.draw(api,&p,plan,1.f,false,reverse,false,false,true));
        CHECK(api.parts==5&&api.render.empty());
        for(auto* x:{body.get(),hand.get(),hidden.get(),old.get()})
            CHECK(std::find(api.seen.begin()+1,api.seen.end(),x)!=api.seen.end());
    }
    std::cout<<"PASS G018 third person, culled, buffered, endpoint, keys and aliasing\n";
}
