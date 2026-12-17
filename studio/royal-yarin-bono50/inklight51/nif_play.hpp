#pragma once
#include "Rosette.h"
namespace rc=psq::coronation;
struct Etching{
    struct Raw{rc::P p;float u,v;};
    struct Mesh{vector<Raw> verts;vector<unsigned short> indices;};
    std::array<Mesh,rc::count> parts;
    bool actual=false;
    int delayProfile=0;
    float arrival()const{return !actual?0:delayProfile==1?3.25f:delayProfile==2?4.45f:0.f;}
    void read(){
        Reader r(130);r.tag("RCFX");
        require(r.get<u32>()==rc::count,"NIF shape count");
        for(unsigned j=0;j<rc::count;j++){
            auto name=r.get<std::array<char,24>>();
            require(std::string("RC")+name.data()==rc::nodeNames[j],"NIF name");
            auto& m=parts[j];auto n=r.get<u32>(),c=r.get<u32>();
            require(n<=65535&&c<=3*65535&&c%3==0,"NIF sizes");
            m.verts.resize(n);m.indices.resize(c);
            memcpy(m.verts.data(),r.take(sizeof(Raw)*n),sizeof(Raw)*n);
            memcpy(m.indices.data(),r.take(c*2u),c*2u);
            for(auto i:m.indices)require(i<n,"NIF bounds");
        }
        require(!r.size(),"NIF tail");
    }
    // Read back the SE file's triangle positions, winding and UVs. Keep the stage's physical camera and depth buffer.
    void draw(Fire& fire,const Body& body,float time,unsigned mask,float amount){
        fire.lines.clear();fire.pose=&body;
        rc::Targets targets{};
        for(int k=0;k<6;k++)for(int j=0;j<2;j++){
            V p=fire.socket(k,j*2-1);targets[k][j]={p.x,p.y,p.z};
        }
        rc::Frame frame{};
        rc::sample(frame,time,mask,targets,-8.16f,amount,10,time<arrival()?0u:mask);
        for(unsigned j=0;j<rc::count;j++){
            auto& d=frame[j];if(!d.enabled())continue;
            auto& m=parts[j];float a=d.alpha*.97f*1.55f;
            for(auto i:m.indices){
                const auto& v=m.verts[i];rc::P q=d.apply(v.p);
                fire.lines.push_back({{q.x,q.y,q.z},{{a,a,a},0},{v.u,v.v,6}});
            }
        }
    }
};
