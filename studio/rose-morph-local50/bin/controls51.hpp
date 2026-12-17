#pragma once
#include "motion.hpp"

// Angles are positive counterclockwise. Heading zero looks along the gallery (+Y).
// Each command is relative to the view at the moment of input. No camera function
// knows the character heading, even while she reverses direction.
constexpr float dt55=1.f/120;
struct Input{
    bool w=false,a=false,s=false,d=false,shift=false,alt=false;
    bool walk=false,low=false,orbit=false;
    float view=0,held=0;
    V stick{};
    V vector2()const{
        V v{float(d)-a,float(w)-s,0};
        return len(v)>.1f?unit(v):stick;
    }
    bool moving()const{return len(vector2())>.05f;}
    void setOrbit(bool enabled){
        if(enabled&&!orbit)held=view;
        orbit=enabled;
    }
    void moveCamera(float angle){view=shortArc(view+angle);}
    V direction()const{return yaw(unit(vector2()),orbit?held:view);}
    float heading(float current)const{
        V v=direction();
        return moving()?shortArc(atan2f(-v.x,v.y)/rad):current;
    }
    bool sprint()const{return alt&&!low&&moving();}
    bool walking()const{return (walk!=shift||(!w&&!s&&!d&&!a&&len(stick)>.05f&&len(stick)<.65f))&&!sprint();}
    void release(){bool pace=walk,crouch=low;float current=view;*this={};walk=pace;low=crouch;view=current;}
};
struct Facing{
    float angle=0,omega=0,remaining=0;
    int preferred=-1;
    float tick(const Input& in,bool flying=false){
        float target=in.heading(angle);
        float delta=shortArc(target-angle);
        if(abs(delta)>176)delta=abs(delta)*preferred;
        if(abs(delta)>1.f)preferred=delta>0?1:-1;
        float limit=(in.low?417.f:in.walking()?485.f:665.f)*(flying?.44f:1.f);
        float desired=clamp(delta*18.f,-limit,limit);
        // Ease in, decelerate before alignment, never force movement when there is no input.
        omega=mix(omega,desired,1-expf(-dt55*(abs(desired)>abs(omega)?28.f:38.f)));
        float step=omega*dt55;
        if(!in.moving()){omega=0;step=0;}
        if(step*delta>=0&&abs(step)>=abs(delta)){step=delta;omega=0;}
        else if(abs(delta)<.08f){step=delta;omega=0;}
        angle=shortArc(angle+step);
        remaining=shortArc(target-angle);
        return step;
    }
};
