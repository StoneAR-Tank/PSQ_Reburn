#pragma once
#include "controls51.hpp"
namespace prior50 {
#include "crouch50.hpp"
}
using prior50::height;using prior50::terrain;using prior50::planar;
using prior50::columns;using prior50::collide;
using prior50::west;using prior50::east;using prior50::south;using prior50::north;
constexpr int HZ=120;
inline float wrap55(float x,float n){return x-floorf(x/n)*n;}
inline float approach(float a,float b,float d){return a+clamp(b-a,-d,d);}
inline float tread(V p){return p.x>196?24.f:36.f;}
inline float floorBase(V p){
    // Continuous carrier under the treads. The visible surfaces stay discrete.
    float pitch=p.x<-196?0.f:tread(p);
    return -64*sat((p.y+pitch*.5f)/288);
}
struct Gait{
    const char* id;
    float contact,period,step;
    int steps;
    float speed()const{return HZ*step/period;}
    float at(float phase)const{return wrap55(contact+phase*period,steps*period);}
    float pose(const Bank& b,float phase,Pose& out)const{
        V r;float a;b.at(id).sample(at(phase),out,r,a);
        return id[0]=='s'&&id[1]!='p'?0.f:r.z;
    }
};
constexpr Gait cycle[]={
    {"cata",114,72,47.8f,2},{"rev50",0,80,46.2f,4},{"stride55",0,72,46.2f,4},
    {"run",78,48,124,2},{"sprint",58,36,124,2},
    {"stairDown",0,68,36,4},{"stairUp",0,70,36,4},{"smallDown",0,54,24,4},{"smallUp",0,56,24,4}};
constexpr int gaitCount=sizeof(cycle)/sizeof(*cycle);
struct Body{
    Pose abs{};
    V pos{0,-935,0};float heading=0,camHeight=0,viewDrop=0;
    V global(V p)const{return pos+yaw(p,heading);}
    V foot(const Bank& b,int side,int point=0)const{return global(b.mark(abs,side,point));}
};
struct Stage{
    Body lane[3];int ticks=0;
};
