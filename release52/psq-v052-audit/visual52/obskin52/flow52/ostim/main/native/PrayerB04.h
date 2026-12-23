// Included in coronation, before MorphPerformance50. Pure FK / inverse-kinematics
// arithmetic, also compiled by the offline HKX/NIF regression harness.
#pragma once
namespace prayer04 {
struct V {
    float x{},y{},z{};
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(float s)const{return {x*s,y*s,z*s};}
    float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
    V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
    float length()const{return std::sqrt(dot(*this));}
    bool valid()const{return std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z);}
    bool operator==(const V&)const=default;
};
struct R {
    V a{1,0,0},b{0,1,0},c{0,0,1}; // columns
    V operator*(V v)const{return a*v.x+b*v.y+c*v.z;}
    R operator*(const R& r)const{return {(*this)*r.a,(*this)*r.b,(*this)*r.c};}
    R inv()const{return {{a.x,b.x,c.x},{a.y,b.y,c.y},{a.z,b.z,c.z}};}
    bool valid()const{
        return std::abs(a.dot(a)-1.f)<.002f && std::abs(b.dot(b)-1.f)<.002f &&
               std::abs(c.dot(c)-1.f)<.002f && std::abs(a.dot(b))<.002f &&
               std::abs(a.dot(c))<.002f && std::abs(b.dot(c))<.002f && a.cross(b).dot(c)>.997f;
    }
    bool operator==(const R&)const=default;
};
// No trigonometry or Euler axes. Apply the shortest swing and keep the
// authored twist; a pole reversal or a fully extended arm is not a prayer.
inline bool swing(V from,V to,R& out){
    const float len=from.length()*to.length();
    if(!(len>1.f))return false;
    const float dot=from.dot(to)/len;
    if(!(dot>.5f))return false;
    const V k=from.cross(to)*(1.f/len);
    const auto move=[&](V v){return v+k.cross(v)+k.cross(k.cross(v))*(1.f/(1.f+dot));};
    out={move({1,0,0}),move({0,1,0}),move({0,0,1})};
    return out.valid();
}
struct Arm { V a,b,c; };
struct Fix { R upper,lower; };
inline float smooth(float t){
    const float x=std::clamp(t,0.f,1.f);
    return x*x*(3.f-2.f*x);
}
// Estimate sagittal reach in rig units, not a second body morph. Ignore
// unrecognized keys. Names may be lowercased by the cosave/Body Change.
inline float slope(std::string_view name){
    if(name.size()<7||name.size()>16)return 0.f;
    char text[16]{};
    for(std::size_t i=0;i<name.size();++i){
        char c=name[i];
        text[i]=c>='A'&&c<='Z'?char(c+32):c;
    }
    const std::string_view key{text,name.size()};
    if(key=="breasts")return 4.f;
    if(key=="breastsnewsh")return 1.8f;
    if(key=="breastsfantasy")return 1.4f;
    if(key=="breastsgone")return -3.f;
    if(key=="breastssmall"||key=="breastssmall2")return -1.5f;
    return 0.f;
}
template<class Values> float chest(const Values& values){
    float result=0;
    for(const auto& [name,value]:values)if(std::isfinite(value))result+=slope(name)*value;
    return result;
}
inline bool bend(const Arm& arm,V shift,float pole,float gate,Fix& fix){
    const V ab=arm.b-arm.a,bc=arm.c-arm.b,goal=arm.c+shift-arm.a;
    const float len=goal.length(),a=ab.length(),b=bc.length();
    if(!(len>std::abs(a-b)+1.f && len<a+b-1.f))return false;
    const V ray=goal*(1.f/len);
    const float along=(a*a-b*b+len*len)/(2.f*len);
    const V prefer=ab+V{pole,0,0};
    // Interpolate directions, not the length of the pole. A long pole
    // would otherwise dominate the elbow on the first moving frame.
    const V rest=ab-ray*ab.dot(ray);
    const V reach=prefer-ray*prefer.dot(ray);
    const float r=rest.length(),p=reach.length();
    if(!(r>1.f&&p>1.f))return false;
    const V radial=rest*((1.f-gate)/r)+reach*(gate/p);
    const float extent=a*a-along*along;
    if(!(extent>1.f&&radial.dot(radial)>.25f))return false;
    const V elbow=ray*along+radial*std::sqrt(extent/radial.dot(radial));
    return swing(ab,elbow,fix.upper)&&swing(bc,goal-elbow,fix.lower);
}
// Solve both arms in Spine2 coordinates. The exact same wrist offset on
// both sides plus inverse wrist swings preserve finger orientation and contact.
// The wrist-gap envelope is measured from the actual pose, never the clock.
inline bool solve(const Arm (&arms)[2],float projection,float scale,Fix (&out)[2],float& amount){
    if(!std::isfinite(projection)||!std::isfinite(scale)||scale<.2f||scale>5.f)return false;
    const auto& l=arms[0];const auto& r=arms[1];
    const float width=(r.a-l.a).length();
    if(!(width>18.f&&width<40.f&&r.a.x-l.a.x>.85f*width))return false;
    const float unit=width/27.38f;
    for(unsigned i=0;i<2;++i){
        const auto& arm=arms[i];
        const auto a=(arm.b-arm.a).length()/unit,b=(arm.c-arm.b).length()/unit;
        const float side=i?1.f:-1.f;
        if(!(a>17.f&&a<30.f&&b>12.f&&b<22.f&&arm.b.y>5.f*unit&&
             arm.b.x*side>7.f*unit&&arm.b.z<arm.a.z&&arm.c.z>arm.b.z&&
             arm.c.y>10.f*unit&&arm.c.x*side>0.f))return false;
    }
    const V center=(l.c+r.c)*(.5f/unit);
    if(!center.valid()||std::abs(center.x)>6.f||std::abs(l.c.z-r.c.z)>7.f*unit)return false;
    const float gap=(l.c-r.c).length()/width;
    const float gate=smooth((1.58f-gap)/1.23f)*smooth((center.z+5.f)/9.f)*smooth((34.f-center.y)/16.f);
    if(!(gate>.0001f))return false;
    // Calibrated on three 3BA BodySlide pairs. A bounded offset for baked
    // garments covers sliders absent from the ledger. Never change the body.
    const float size=std::clamp((projection-2.96f)/3.11f+2.f*(scale-1.f),0.f,1.25f);
    const float distance=std::clamp(23.1f+4.55f*size-center.y,0.f,12.5f);
    const V shift{0,unit*gate*distance,unit*gate*(2.8f+1.4f*size)};
    const float pole=unit*(49.f-9.f*size);
    amount=shift.length();
    return bend(l,shift,-pole,gate,out[0])&&bend(r,shift,pole,gate,out[1]);
}
}
