#pragma once
#include "SurfaceData.h"
namespace psq::atelier {

enum class Pass { Plain, Dim, Empty, Release, Weave, Shell, Flake, Fold, Gather };
struct Phase {
    Pass pass{};
    float progress{}, spread{1}, age{};
    bool unweave{};
    bool needsMesh() const{return pass==Pass::Release||pass==Pass::Weave||pass==Pass::Gather||
                                  pass==Pass::Flake||pass==Pass::Fold;}
    bool textured() const{return pass==Pass::Release||pass==Pass::Gather||pass==Pass::Fold;}
    static Phase at(const Frame& f,bool outgoing,unsigned k,float arrival,float off,bool fold){
        const auto t=f.time;
        if(k>=count)return {};
        const bool back=f.direction==Direction::Restore;
        if(outgoing){
            if(f.strip>=1)return {Pass::Empty};
            if(f.strip>0)return {Pass::Release,f.strip,back&&fold?f.spread:1.f,0,back};
            if(back&&fold&&f.spread<1)return {Pass::Fold,0,f.spread,cue::returnLight.smooth(t)};
            return {Pass::Dim};
        }
        if(back){
            if(f.redress<=0)return {Pass::Empty};
            if(f.redress>=1)return {};
            return {Pass::Gather,f.redress};
        }
        auto c=cue::beats[k];
        if(t<arrival)return {Pass::Empty};
        const float local=t-arrival;
        const float build=(std::min)(c.weave,(std::max)(.08f,off-arrival-.048f));
        if(local<build)return {Pass::Weave,local/build,fold?f.spread:1,local};
        if(t<off){
            if(fold&&f.spread<1)return {Pass::Weave,1,f.spread,local};
            return {Pass::Shell,1,1,local};
        }
        if(t<off+c.crackTime)return {Pass::Flake,saturate((t-off)/c.crackTime),fold?f.spread:1,local};
        if(fold&&f.spread<1)return {Pass::Fold,1,f.spread};
        return {};
    }
};
using Pair=std::array<Vec,2>;
using Pins=PerSlot<Pair>;
struct Hit {
    Vec p{};
    float d2=1.e10f;
    void offer(Vec x,Vec anchor){
        auto d=x-anchor;const float r=dot(d,d);
        if(r<d2){p=x;d2=r;}
    }
    bool found()const{return d2<95*95;}
};
struct Placement {
    Pins goal{};
    PerSlot<std::array<Hit,2>> found{};
    float floor{},fit=1,top=148,sole=1;
    Vec normal(Vec p)const{return (p-axisZ*floor)/fit;}
    Vec root(Vec p)const{return p*fit+axisZ*floor;}
    void clear(){found={};}
    void adopt(unsigned k,const std::array<Hit,2>& best){
        for(int i=0;i<2;++i)if(best[i].d2<found[k][i].d2)found[k][i]=best[i];
    }
};
// Fold the already posed halves, around the wing roots. Spine translations
// stay in live actor space. Animated wings and spell art do their own motion.
struct Hinge {
    struct Side {
        Vec x,y,z,p;
        void start(Vec pivot,float side,float spread){
            float yaw=-side*.323f*(1-spread),pitch=-side*.182f*(1-spread);
            float a=std::cos(yaw),b=std::sin(yaw),c=std::cos(pitch),d=std::sin(pitch);
            x={a*c,b*c,d};y={-b,a,0};z={-a*d,-b*d,c};
            p=pivot-x*pivot.x-y*pivot.y-z*pivot.z;
        }
        Vec operator()(Vec w)const{return x*w.x+y*w.y+z*w.z+p;}
    };
    std::array<Side,2> side;
    float center{};
    void setup(const Pair& roots,float spread){
        auto pivot=(roots[0]+roots[1])*.5f;
        center=pivot.x;
        for(int j=0;j<2;++j){
            float sign=j?1.f:-1.f;
            side[j].start(pivot+Vec{5.35f*sign,0,-5.f},sign,spread);
        }
    }
    Vec operator()(Vec p)const{
        return mix(p,side[p.x>center](p),ease(0,6,std::abs(p.x-center)));
    }
};
struct Fleck {
    Vec p{};
    unsigned k{};
    float energy{};
};
// Scratch reused for all meshes. Distances are in the measured skeleton's
// canonical units. Uploaded positions are in the current actor's coordinates.
struct Fabric {
    std::vector<run::Vertex> posed;
    run::Cutter clipper;
    run::Slice cut;
    Stream upload;
    std::vector<uint32_t> map,reverse;
    std::array<Fleck,160> edge{};
    unsigned edgeCount{};
    struct Stroke {Vec a,b;};
    std::array<Stroke,1820> strokes{};
    unsigned strokeCount{};
    static constexpr PerSlot<float> reach{11,46,36,33,18,56};
    static constexpr float worldRange=530;
    enum Result { Invalid, Empty, Plain, Shell, Cut };
    void reset(){edgeCount=strokeCount=0;}
    Result trace(const Mesh& mesh,std::span<const Transform> poseTable,unsigned k,Placement& at,
                 Phase mode,bool findOnly=false,bool requireCopy=false){
        if(k>=count||poseTable.empty()||mesh.points.empty()||mesh.tri.empty()||
           !(at.fit>.18f&&at.fit<6))return Invalid;
        const auto n=mesh.points.size();
        const auto& goal=at.goal[k];
        std::array<Hit,2> best{};
        if(!findOnly)posed.resize(n);
        const bool fold=mode.spread<1.f&&k==1;
        Hinge hinge{};
        if(fold)hinge.setup(goal,mode.spread);
        const bool target=findOnly||mode.pass==Pass::Weave||mode.pass==Pass::Flake;
        for(size_t i=0;i<n;++i){
            auto& src=mesh.points[i];
            auto w=at.normal(pose(src,poseTable.data()));
            if(!usable(w)||dot(w,w)>sq(worldRange))return Invalid;
            if(fold)w=hinge(w);
            if(target)for(int j=0;j<2;++j)best[j].offer(w,goal[j]);
            if(!findOnly)posed[i]={w,{},src.u,src.v,1,src.alpha};
        }
        if(target)at.adopt(k,best);
        if(findOnly)return Plain;
        if(!mode.needsMesh())return Invalid;
        const bool enter=mode.pass==Pass::Weave,fracture=mode.pass==Pass::Flake;
        const bool sweep=mode.pass==Pass::Release||mode.pass==Pass::Gather;
        const float margin=mode.unweave?22.f:9.f;
        const float level=mix(at.sole-margin,at.top+margin,mode.pass==Pass::Gather?1-mode.progress:mode.progress);
        const float growth=mode.progress;
        bool inside=false,outside=false;
        const auto u=best[0].p,v=best[1].p;
        float far2=0;
        if((enter||fracture)&&growth<1.f){
            // A long skirt, cape or staff can be wider than the authored
            // focus. Scale the wave instead of popping the far hem on frame 1.
            for(auto& x:posed){
                auto a=x.p-u,b=x.p-v;
                x.field=(std::min)(dot(a,a),dot(b,b));
                far2=(std::max)(far2,x.field);
            }
        }
        // The film's radii for regular pieces, extended only for oversized gear.
        const float radius=(std::max)(reach[k],std::sqrt(far2)*1.025f);
        for(size_t i=0;i<n;++i){
            auto& x=posed[i];
            auto w=x.p;
            float value=100,grain=mesh.points[i].grain;
            if(sweep){
                value=w.z-level+grain;
                if(!mode.unweave&&std::abs(value)<8.f)value+=.94f*std::sin(w.x*.24f+w.z*.20f);
            }else if((enter||fracture)&&growth<1){
                const float d=std::sqrt(x.field)/radius;
                const float arrival=std::clamp(d+grain*.025f*ease(0,.21f,d),.001f,.97f);
                if(enter)value=(growth-arrival)*radius;
                else{
                    // Wardrobe.hlsli uses rest-space cells, so no frame-dependent
                    // random seeds and no crawling when the character moves.
                    auto p=mesh.points[i].p;
                    float cell=run::Visibility::hash(std::floor((p.x+.53f*p.y)*1.14f),
                                                     std::floor((p.z+.53f*p.y)*1.14f));
                    value=(.22f+.41f*cell+.57f*arrival-1.46f*growth)*17.f;
                }
            }
            inside|=value>=0; outside|=value<0;
            x.field=value;x.p=at.root(w);
        }
        if(!inside)return Empty;
        if(!outside&&sweep&&!fold)return Plain;
        if(!outside&&enter&&!fold&&!requireCopy&&growth>=.995f)return Shell;
        cut.clear();
        if(!outside){
            cut.vertices.assign(posed.begin(),posed.end());
            cut.indices.assign(mesh.tri.begin(),mesh.tri.end());
        }else if(!clipper.cut(posed,mesh.tri,cut,[&](Vec a,Vec b){
            if(strokeCount<strokes.size()&&dot(a-b,a-b)>.0002f)
                strokes[strokeCount++]={at.normal(a),at.normal(b)};
        }))return Invalid;
        if(cut.indices.empty())return Empty;
        unsigned issued=0;
        const auto step=(std::max)(size_t(1),cut.vertices.size()/2800u);
        for(size_t i=0;i<cut.vertices.size()&&edgeCount<edge.size()&&issued<24;i+=step){
            const auto& x=cut.vertices[i];
            if(x.field>.19f||((i*2654435761ull)>>5)%4!=0)continue;
            edge[edgeCount++]={at.normal(x.p),k,fracture?1.f:enter?.7f:.54f};++issued;
        }
        return Cut;
    }
    static uint32_t color(const run::Vertex& x,Phase mode,bool lace,float gain){
        float f=bell(x.field*.55f);
        if(mode.textured()){
            const float heat=mode.pass==Pass::Fold?mode.age:0.f;
            const float c=.535f+.35f*heat;
            return rgba(c+f+heat*.18f,c+.33f*f-.20f*heat,c+.44f*f-.08f*heat,lace?x.alpha:1.f);
        }
        const float fleck=.5f+.5f*std::sin(x.p.z*.22f+x.p.x*.073f-x.p.y*.04f);
        const float rim=.17f*fleck+.36f*f;
        float a=mode.pass==Pass::Flake?1-ease(.90f,1.f,mode.progress):1.f;
        float m=lace?.95f*x.alpha:1.f;
        return rgba((.96f+.04f*f)*gain,(.39f+rim)*gain,(.52f+rim*.68f)*gain,m*a);
    }
    // Feed bounded 16-bit pages, retaining UVs at cut vertices. A page
    // boundary may duplicate a vertex but never drops or splits a triangle.
    size_t batch(Phase mode,bool lace,float gain,size_t start,size_t maxV,size_t maxT){
        upload.clear();
        const auto total=cut.indices.size();
        if(start>=total||maxV<3||maxT==0)return start;
        if(start==0&&cut.vertices.size()<=maxV&&total/3<=maxT){
            upload.vertices.reserve(cut.vertices.size());upload.indices.reserve(total);
            for(auto& v:cut.vertices)upload.vertices.emplace_back(v.p,v.u,v.v,color(v,mode,lace,gain));
            for(auto i:cut.indices)upload.indices.push_back(uint16_t(i));
            return total;
        }
        if(!start)map.assign(cut.vertices.size(),UINT32_MAX);
        reverse.clear();
        for(;start<total&&upload.indices.size()<maxT*3;start+=3){
            if(upload.vertices.size()+3>maxV)break;
            for(size_t j=start;j<start+3;++j){
                auto id=cut.indices[j];
                auto& dst=map[id];
                if(dst==UINT32_MAX){
                    auto& v=cut.vertices[id];
                    reverse.push_back(id);
                    dst=uint32_t(upload.vertices.size());
                    upload.vertices.emplace_back(v.p,v.u,v.v,color(v,mode,lace,gain));
                }
                upload.indices.push_back(uint16_t(dst));
            }
        }
        for(auto i:reverse)map[i]=UINT32_MAX;
        return start;
    }
};
}
