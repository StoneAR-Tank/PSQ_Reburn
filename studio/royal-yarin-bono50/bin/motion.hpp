#pragma once
// Helena Studio | Local animation bank and pose sampling. Angles are in degrees.
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include <map>
#include <deque>
#include <limits>
#include <memory>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <stdexcept>
#include <utility>
#include <cassert>
using Microsoft::WRL::ComPtr;
using namespace std;
using u32=uint32_t;
namespace fs=std::filesystem;
constexpr float pi=3.141592654f, rad=pi/180.f, ground=-8.16f;
constexpr int N=116, M=127;
inline void require(bool ok,const char* reason){if(!ok) throw runtime_error(reason);}
inline void hr(HRESULT h,const char* why="Direct3D"){
    if(FAILED(h)){ostringstream s;s<<why<<" (0x"<<hex<<unsigned(h)<<")";throw runtime_error(s.str());}
}
inline float sat(float a){return clamp(a,0.f,1.f);}
inline float mix(float a,float b,float u){return a+(b-a)*u;}
inline float smooth01(float u){u=sat(u);return u*u*(3.f-2.f*u);}
inline float smooth(float a,float b,float u){return smooth01((u-a)/(b-a));}
inline float sgn(float v){return v>=0?1.f:-1.f;}
inline float shortArc(float v){return remainderf(v,360.f);}
struct V{
    float x=0,y=0,z=0;
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(float f)const{return {x*f,y*f,z*f};}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
};
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){float l=len(a);return l>1.e-9f?a*(1.f/l):V{};}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V yaw(V v,float a){float c=cosf(a*rad),s=sinf(a*rad);return {c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
struct Q{
    float x=0,y=0,z=0,w=1;
    V v()const{return {x,y,z};}
    Q operator*(float f)const{return {x*f,y*f,z*f,w*f};}
    Q operator+(Q b)const{return {x+b.x,y+b.y,z+b.z,w+b.w};}
    Q operator*(Q b)const{
        V c=b.v()*w+v()*b.w+cross(v(),b.v());
        return {c.x,c.y,c.z,w*b.w-dot(v(),b.v())};
    }
    Q inv()const{return {-x,-y,-z,w};}
    V rot(V p)const{V a=cross(v(),p);return p+(a*w+cross(v(),a))*2.f;}
};
inline float dot(Q a,Q b){return a.w*b.w+dot(a.v(),b.v());}
inline Q unit(Q a){return a*(1.f/sqrtf(max(1.e-16f,dot(a,a))));}
inline Q mix(Q a,Q b,float u){return unit(a*(1-u)+b*(u*sgn(dot(a,b))));}
inline Q turn(V n,float a){V u=n*sinf(a*rad*.5f);return {u.x,u.y,u.z,cosf(a*rad*.5f)};}
inline Q spun(float a){return turn({0,0,1},a);}
inline Q between(V a,V b){
    a=unit(a);b=unit(b);V c=cross(a,b);float w=1+dot(a,b);
    if(w<1.e-6f)return turn(unit(cross(a,abs(a.z)<.85?V{0,0,1}:V{1,0,0})),180);
    return unit(Q{c.x,c.y,c.z,w});
}
struct T{
    V p;
    Q q;
    V apply(V v)const{return p+q.rot(v);}
    T operator*(T b)const{return {apply(b.p),unit(q*b.q)};}
};
inline T mix(T a,T b,float u){return {mix(a.p,b.p,u),mix(a.q,b.q,u)};}
struct F4{
    float x=0,y=0,z=0,w=0;
    F4()=default;
    F4(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
    F4(V v,float d):x(v.x),y(v.y),z(v.z),w(d){}
};
struct Rows{
    F4 a,b,c;
    T rigid()const{
        // Stable conversion of row-major rest matrices, including near half turns.
        Q q{};float trace=a.x+b.y+c.z;
        if(trace>0){float s=2*sqrtf(1+trace);q={(c.y-b.z)/s,(a.z-c.x)/s,(b.x-a.y)/s,.25f*s};}
        else if(a.x>b.y && a.x>c.z){float s=2*sqrtf(1+a.x-b.y-c.z);q={.25f*s,(a.y+b.x)/s,(a.z+c.x)/s,(c.y-b.z)/s};}
        else if(b.y>c.z){float s=2*sqrtf(1-a.x+b.y-c.z);q={(a.y+b.x)/s,.25f*s,(b.z+c.y)/s,(a.z-c.x)/s};}
        else {float s=2*sqrtf(1-a.x-b.y+c.z);q={(a.z+c.x)/s,(b.z+c.y)/s,.25f*s,(b.x-a.y)/s};}
        return {{a.w,b.w,c.w},unit(q)};
    }
};
inline Rows rows(T t){
    V i=t.q.rot({1,0,0}),j=t.q.rot({0,1,0}),k=t.q.rot({0,0,1});
    return {{i.x,j.x,k.x,t.p.x},{i.y,j.y,k.y,t.p.y},{i.z,j.z,k.z,t.p.z}};
}
struct Reader{
    const uint8_t *p,*end;
    Reader(int id){
        HMODULE mod=GetModuleHandleW(nullptr);
        HRSRC r=FindResourceW(mod,MAKEINTRESOURCEW(id),RT_RCDATA);
        require(r,"Missing embedded resource");
        p=(const uint8_t*)LockResource(LoadResource(mod,r));
        require(p,"Loading resource");
        end=p+SizeofResource(mod,r);
    }
    size_t size()const{return size_t(end-p);}
    const void* take(size_t n){
        require(n<=size(),"Incomplete resource");
        auto data=p;p+=n;return data;
    }
    template<class U> U get(){
        U a;memcpy(&a,take(sizeof(U)),sizeof(U));return a;
    }
    void tag(const char* magic){require(memcmp(take(4),magic,4)==0,"Resource format");}
};
using Pose=array<T,N>;
struct Frame{
    V root;
    float heading,contact;
    Pose local;
};
static_assert(sizeof(Frame)==3268&&sizeof(Rows)==48);
struct Clip{
    string name;
    int n=0;
    const Frame* data=nullptr;
    const Frame& operator[](int k)const{return data[clamp(k,0,n-1)];}
    void sample(float f,Pose& result,V& root,float& ang)const{
        int k=clamp(int(f),0,n-1);
        float u=sat(f-k);
        const auto&a=(*this)[k];const auto&b=(*this)[k+1];
        if(u<.00001f){result=a.local;root=a.root;ang=a.heading;return;}
        root=mix(a.root,b.root,u);ang=a.heading+shortArc(b.heading-a.heading)*u;
        for(int i=0;i<N;i++)result[i]=mix(a.local[i],b.local[i],u);
    }
};
struct BoneRef{int j;float w;V p;};
struct Surface{
    u32 kind,tex,n,idx;
    const void* vertices;
    const void* indices;
};
struct Bank{
    array<T,N> rest;
    array<int,N> parent;
    vector<BoneRef> points[2][5];
    vector<pair<const void*,u32>> png;
    vector<Surface> meshes;
    map<string,Clip> clips;
    float worstFK=0;
    int nframes=0;
    void compose(const Pose& l,Pose& abs)const{
        for(int i=0;i<N;i++)abs[i]=parent[i]<0?l[i]:abs[parent[i]]*l[i];
    }
    V mark(const Pose& abs,int side,int point=0)const{
        V z;for(const auto&b:points[side][point])z+=abs[b.j].apply(b.p)*b.w;return z;
    }
    const Clip& at(const string& k)const{return clips.at(k);}
    Bank(){
        Reader r(101);r.tag("MUSE");
        int ntex=r.get<u32>(),nmesh=r.get<u32>();
        for(auto& t:rest)t=r.get<Rows>().rigid();
        for(int i=0;i<N;i++){parent[i]=r.get<int>();require(parent[i]<i,"Skeleton order");}
        for(int t=0;t<ntex;t++){u32 l=r.get<u32>();png.push_back({r.take(l),l});}
        for(int i=0;i<nmesh;i++){
            Surface s;s.kind=r.get<u32>();s.tex=r.get<u32>();s.n=r.get<u32>();s.idx=r.get<u32>();
            require(s.tex<png.size()&&s.n<65536&&s.idx%3==0,"Surface header");
            s.vertices=r.take(216*s.n);s.indices=r.take(2*s.idx);meshes.push_back(s);
        }
        require(!r.size(),"Mesh length");
        Reader d(102);d.tag("HE55");int count=d.get<int>();
        require(d.get<int>()==N,"Bone count");
        for(auto& side:points)for(auto&pt:side){
            int n=d.get<int>();require(n>0&&n<6,"Sole");
            for(int i=0;i<n;i++){auto b=d.get<BoneRef>();require(b.j>=0&&b.j<N,"Heel");pt.push_back(b);}
        }
        for(int c=0;c<count;c++){
            Clip k;k.name=static_cast<const char*>(d.take(32));k.n=d.get<int>();require(k.n>=2&&k.n<10000,"Clip length");
            k.data=static_cast<const Frame*>(d.take(sizeof(Frame)*k.n));nframes+=k.n;
            for(int h:{0,k.n/2,k.n-1}){
                Pose g;compose(k[h].local,g);
                for(int j:{5,36,38,39,8,11,109,114})worstFK=max(worstFK,len(g[j].p-d.get<V>()));
                for(int j:{0,1})worstFK=max(worstFK,len(mark(g,j)-d.get<V>()));
            }
            clips.emplace(k.name,k);
        }
        require(!d.size()&&int(clips.size())==count&&worstFK<.002f,"Local pose validation");
    }
    void skin(const Pose& pose,T carrier,Rows* pos,Rows* normals)const{
        Q relative[N];
        for(int i=0;i<N;i++){
            relative[i]=unit(pose[i].q*rest[i].q.inv());
            pos[i]=rows(carrier*pose[i]);normals[i]=rows({{},carrier.q*relative[i]});
        }
        V mount{0,-8.8f,87};
        V socket=pose[25].p+relative[25].rot(mount-rest[25].p);
        Q orient=mix(relative[25],relative[5],.68f);
        T parentWing{socket-orient.rot(mount),orient};
        pos[116]=rows(carrier*parentWing);normals[116]=rows({{},carrier.q*orient});
        const V joints[5]={{4,-8,88},{9,-15,89},{14,-19,99},{20,-22,92},{26,-26,84}};
        for(int s=0;s<2;s++){
            T anchor=parentWing;
            for(int i=0;i<5;i++){
                int k=117+s*5+i;V v=joints[i];if(!s)v.x=-v.x;
                Q q=unit(orient*relative[26].inv()*relative[105+s*5+i]);
                anchor={anchor.apply(v)-q.rot(v),q};
                pos[k]=rows(carrier*anchor);normals[k]=rows({{},carrier.q*q});
            }
        }
    }
};
