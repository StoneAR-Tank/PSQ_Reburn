#include "atelier/Fabric.h"
#include "atelier/Capacity.h"
#include "atelier/Panels.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include <iomanip>
using namespace psq::atelier;
struct Part{
    Mesh m;
    std::vector<Transform> joints;
    std::string name;
    bool old,lace;
    unsigned group;
};
std::vector<Part> load(){
    std::ifstream file("garments.dat",std::ios::binary);
    assert(file.good());
    auto num=[&](){unsigned x=0;file.read((char*)&x,4);assert(file);return x;};
    auto read=[&]<typename T>(std::vector<T>& v,unsigned n){
        v.resize(n);file.read((char*)v.data(),sizeof(T)*n);assert(file);
    };
    std::vector<Part> out;
    int nz=0,total=0;float maxErr=0;
    for(auto cnt=num();cnt;--cnt){
        auto& g=out.emplace_back();
        g.old=bool(num());g.group=num();unsigned nb=num();g.lace=bool(num());
        g.name.resize(num());file.read(g.name.data(),g.name.size());
        g.joints.resize(nb);
        for(unsigned i=0;i<nb;++i)g.joints[i].p.y=(float(i%7)-3.f)*.5f;
        auto np=num(),size=num(),stride=num(),uv=num(),skin=num(),color=num();
        std::vector<uint8_t> source;
        read(source,size);
        Raw r{source.data(),size/stride,stride,uv,skin,color};
        assert(r.valid());
        Mesh mirror;
        std::vector<std::pair<unsigned,unsigned>> check;
        for(unsigned j=0;j<np;++j){
            auto nv=num(),nt=num(),n=num();
            std::vector<uint16_t> pal,remap,local,full;
            read(pal,n);read(remap,nv);read(local,nt*3);read(full,nt*3);
            if(!g.m.append(r,full,pal,nb)){
                std::cerr<<"cannot decode "<<g.name<<' '<<stride<<' '<<skin<<' '<<n<<'\n';
                std::abort();
            }
            auto ids=local==full?std::span<const uint16_t>{}:std::span<const uint16_t>{remap};
            assert(mirror.append(r,local,pal,nb,ids));
            assert(mirror.tri.size()==g.m.tri.size());
            for(unsigned i=0;i<r.n;i++)if(g.m.remap[i]!=UINT32_MAX)check.emplace_back(i,g.m.remap[i]);
        }
        std::vector<float> offsets;read(offsets,r.n);
        for(auto [x,i]:check){
            auto& b=g.m.points[i];
            auto p=pose(b,g.joints.data());
            assert(!r.color || std::abs(b.alpha*255.f-source[x*stride+r.color+3])<.001f);
            float error=std::abs(p.y-b.p.y-offsets[x]);
            if(error>.005f)++nz;
            maxErr=std::max(maxErr,error);++total;
        }
        // Malformed geometry may not leave a partial part behind.
        auto checkpoint=g.m.tri.size();auto first=r.skin;r.skin=r.stride+4;
        std::array<uint16_t,3> bad{1,0,0};
        assert(!g.m.append(r,bad,{},1)&&g.m.tri.size()==checkpoint);
        r.skin=first;
        assert(!g.m.append(r,bad,{},0)&&g.m.tri.size()==checkpoint);
    }
    std::cout<<"parts "<<out.size()<<" vertices "<<total<<" weight deviation max "<<maxErr<<" outliers "<<nz<<std::endl;
    assert(nz==0);
    return out;
}
static double area(const std::vector<run::Vertex>& v,const std::vector<uint32_t>& tri){
    double sum=0;
    for(size_t i=0;i<tri.size();i+=3){
        auto a=v.at(tri[i]).p,b=v.at(tri[i+1]).p,c=v.at(tri[i+2]).p;
        sum+=.5f*length(cross(b-a,c-a));
    }
    return sum;
}
void stress(){
    std::array<Packed,3> data{Packed{{0,1,0},0,1,0x33ffffffu},Packed{{1,1,0},1,1,0xffffffffu},Packed{{2,1,0},.5f,1,0}};
    Raw raw{reinterpret_cast<const uint8_t*>(data.data()),3,32,16,0,28};
    Mesh mesh;
    std::array<uint16_t,3> indices{0,1,2};
    assert(mesh.append(raw,indices,{},1));
    assert(std::abs(mesh.points[0].alpha-.2f)<.0001f&&mesh.points[2].alpha==0.f);
    for(unsigned offset:{1u,14u,29u,32u,UINT_MAX-1,UINT_MAX}){
        auto b=raw;b.uv=offset;assert(!b.valid());
        b=raw;b.color=offset;assert(!b.valid());
        b=raw;b.skin=offset;assert(!b.valid());
    }
    indices[2]=3;assert(!mesh.append(raw,indices,{},1));
    indices[2]=2;data[2].u=0x7e00;assert(!mesh.append(raw,indices,{},1));
    assert(mesh.tri.size()==3&&mesh.points.size()==3);
    Fabric s;
    // Preview a target without allocating a temporary draw buffer. The next
    // real pass must select exactly the same two anchors.
    std::array<Transform,1> pose{};
    Placement preview,actual;
    Phase weave{Pass::Weave,.5f,1.f};
    assert(s.trace(mesh,pose,2,preview,weave,true)==Fabric::Plain);
    assert(s.posed.empty());
    assert(s.trace(mesh,pose,2,actual,weave)!=Fabric::Invalid);
    for(int side=0;side<2;++side){
        auto a=preview.found[2][side],b=actual.found[2][side];
        assert(a.d2==b.d2&&a.p.x==b.p.x&&a.p.y==b.p.y&&a.p.z==b.p.z);
    }
    // Edges exactly on the clipping plane still have to emit a segment.
    std::array<run::Vertex,3> vertices{};
    std::array<uint32_t,3> tri{0,1,2};
    for(float sign:{-1.f,0.f,1.f}){
        for(auto& v:vertices)v.field=sign;
        unsigned emitted=0;
        assert(s.clipper.cut(vertices,tri,s.cut,[&](Vec,Vec){++emitted;}));
        assert(s.cut.indices.size()==(sign<0?0:3)&&emitted==(sign==0?1u:0u));
    }
    s.cut.clear();
    constexpr int n=126003;
    for(int i=0;i<n;++i){
        run::Vertex v{};v.p.x=float(i);
        s.cut.vertices.push_back(v);s.cut.indices.push_back(i);
    }
    PageBudget cap;
    size_t pos=0;unsigned chunks=0;
    while(pos<n){
        int page=cap.next(n-pos,(n-pos)/3);assert(page>=0);
        cap.used|=1ull<<page;
        auto lim=cap.limits(page);
        auto end=s.batch({Pass::Weave,.46f},true,1,pos,lim.v,lim.t);
        assert(end>pos&&s.upload.indices.size()==end-pos);
        for(auto k:s.upload.indices)assert(s.upload.vertices.at(k).pos.x==float(pos++));
        assert(pos==end);++chunks;
    }
    assert(chunks>=3);
    std::cout<<"invalid inputs rejected; "<<n<<" sparse vertices in "<<chunks<<" pages, exact ordering"<<std::endl;
}
int main(){
    stress();
#ifndef PSQ_REAL_OUTFITS
    return 0;
#endif
    auto pieces=load();
    Fabric f;
    Placement at;
    at.top=132;
    constexpr float z[]{128,91,85,82,72,22};
    constexpr float x[]{6,12,8,27,8,6};
    for(int k=0;k<6;k++)at.goal[k]={Vec{-x[k],k==1?-7.f:7.f,z[k]},Vec{x[k],k==1?-7.f:7.f,z[k]}};
    unsigned paired=0;
    for(auto& g:pieces)if(!g.old&&g.group==2){
        Panels panels;
        if(!panels.build(g.m,1))continue;
        ++paired;
        auto& a=panels.pieces[0];auto& b=panels.pieces[1];
        assert(a.tri.size()+b.tri.size()==g.m.tri.size());
        std::cout<<"upper="<<a.tri.size()/3<<" lower="<<b.tri.size()/3
                 <<" original="<<g.m.tri.size()/3<<" triangles\n";
        auto band=[&](Mesh& m,unsigned index){
            float last=-1.f;
            for(unsigned frame=0;frame<80;++frame){
                auto state=Phase{Pass::Weave,frame/79.f,1};
                auto result=f.trace(m,g.joints,index,at,state,false,true);
                assert(!frame?result==Fabric::Empty:result==Fabric::Cut);
                if(frame){
                    float present=float(area(f.cut.vertices,f.cut.indices)/area(f.posed,m.tri));
                    assert(present+1.e-5f>=last);last=present;
                }
            }
            assert(std::abs(last-1)<1.e-5f);
        };
        band(a,2);band(b,4);
    }
    assert(paired==1);
    for(int rep=0;rep<2;++rep)for(auto dir:{Direction::Enter,Direction::Restore}){
        constexpr int fps=120;
        std::vector<double> cost;
        std::vector<double> last(pieces.size(),-1);
        size_t peak=0,worst=0,cuts=0;
        unsigned unstable=0;
        for(unsigned frame=0;frame<=unsigned(cue::length(dir)*fps);++frame){
            const float t=float(frame)/fps;
            auto now=sample(dir,t);
            auto start=std::chrono::steady_clock::now();
            PageBudget cap{};
            size_t bytes=0;
            unsigned pages=0;
            at.clear();f.reset();
            for(size_t m=0;m<pieces.size();++m){
                auto& g=pieces[m];unsigned k=g.group;
                bool old=g.old==(dir==Direction::Enter);
                auto c=cue::beats[k];
                auto phase=Phase::at(now,old,k,c.strike,c.shatter,k==1);
                if(!phase.needsMesh())continue;
                const auto state=f.trace(g.m,g.joints,k,at,phase);
                assert(state!=Fabric::Invalid);
                double raw=rep?0:area(f.posed,g.m.tri);
                double value=state==Fabric::Empty?0:1;
                if(state==Fabric::Cut){
                    ++cuts;
                    if(!rep&&raw>1.e-7)value=area(f.cut.vertices,f.cut.indices)/raw;
                    size_t head=0;
                    while(head<f.cut.indices.size()){
                        int page=cap.next(f.cut.vertices.size(),(f.cut.indices.size()-head)/3);
                        assert(page>=0);
                        cap.used|=1ull<<page;
                        ++pages;
                        auto lim=cap.limits(page);
                        auto n=f.batch(phase,g.lace,1,head,lim.v,lim.t);
                        assert(n>head);
                        assert(f.upload.vertices.size()<=lim.v&&f.upload.indices.size()/3<=lim.t);
                        if(!rep)for(unsigned i:f.upload.indices)assert(i<f.upload.vertices.size());
                        head=n;bytes+=32*f.upload.vertices.size()+2*f.upload.indices.size();
                    }
                }
                if(!rep&&k!=1&&phase.pass!=Pass::Flake&&last[m]>=0){
                    if(old?value>last[m]+.001:value<last[m]-.001)++unstable;
                }
                last[m]=value;
            }
            if(pages)cost.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
            peak=(std::max)(peak,bytes);worst=(std::max)(worst,size_t(pages));
        }
        std::sort(cost.begin(),cost.end());
        std::cout<<(dir==Direction::Enter?"entry":"return")<<" active "<<cost.size()<<" cuts "<<cuts
            <<" peak pages "<<worst<<" peak bytes "<<peak<<" regressed areas "<<unstable;
        if(rep)std::cout<<" ms median "<<cost.at(cost.size()/2)<<" p95 "<<cost.at(95*cost.size()/100)<<" worst "<<cost.back();
        std::cout<<std::endl;
        assert(cuts&&unstable==0);
    }
}
