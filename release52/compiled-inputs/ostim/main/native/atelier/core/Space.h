#pragma once
#include <cmath>
#include <algorithm>
namespace psq::ritual {
constexpr float pi=3.14159265358979323846f, tau=2*pi;
struct Vec {
    float x=0,y=0,z=0;
    constexpr Vec operator+(Vec b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr Vec operator-(Vec b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr Vec operator*(float a)const{return {x*a,y*a,z*a};}
    constexpr Vec operator/(float a)const{return {x/a,y/a,z/a};}
    constexpr Vec operator-()const{return {-x,-y,-z};}
    Vec& operator+=(Vec b){return *this=*this+b;}
};
constexpr Vec axisZ{0,0,1};
constexpr float dot(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
constexpr Vec cross(Vec a,Vec b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(Vec a){return std::sqrt(dot(a,a));}
inline Vec unit(Vec a){return a/(std::max)(.00001f,length(a));}
template<class V> constexpr V mix(V a,V b,float t){return a+(b-a)*t;}
inline Vec radial(float a){return {std::cos(a),std::sin(a),0};}
struct alignas(16) Quad{
    float x=0,y=0,z=0,w=0;
    constexpr Quad()=default;
    constexpr Quad(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
    constexpr Quad(Vec a,float d):x(a.x),y(a.y),z(a.z),w(d){}
    constexpr Vec xyz()const{return {x,y,z};}
};
struct Matrix {
    Quad row[3]{};
    Vec offset()const{return {row[0].w,row[1].w,row[2].w};}
    Vec vector(Vec p)const{return {dot(row[0].xyz(),p),dot(row[1].xyz(),p),dot(row[2].xyz(),p)};}
    Vec operator()(Vec p)const{return offset()+vector(p);}
};
}
