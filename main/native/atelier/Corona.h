#pragma once
#include "Fabric.h"
#include "core/Beam.h"
namespace psq::atelier {
// All points live in the same fitted actor frame. No world emitters or forms.
struct ViewAxes {
    Vec eye{0,1,0},right{1,0,0},up{0,0,1};
    void face(Vec toward){
        if(!(dot(toward,toward)>.1f&&std::isfinite(dot(toward,toward))))return;
        eye=unit(toward);
        right=unit(cross(eye,std::abs(eye.z)<.97f?axisZ:Vec{0,1,0}));
        up=cross(right,eye);
    }
};
inline float window(float a,float b,float c,float d,float t){
    return ease(a,b,t)*(1-ease(c,d,t));
}
inline float seed52(unsigned i,unsigned j){
    unsigned k=(i+2341u)*(j+23497u)*0x85ebca6b;
    k=(k^(k>>16))*0xc2b2ae35;
    return float((k^(k>>13))&65535)/65535.f;
}
constexpr Vec rose{1,.09f,.34f},blush{1,.31f,.61f},honey{1,.70f,.31f},pearl{1,.83f,.67f};
inline uint32_t tint52(Vec c,float a){return rgba(c.x,c.y,c.z,a);}
struct Paint52 {
    Stream& s;
    const ViewAxes& cam;
    // Ribbons face the actual camera. One continuous strip per path, two
    // vertices per station. This keeps the rings soft at very oblique angles.
    template<class Point,class Alpha>
    void ribbon(int sections,float width,Vec color,Point path,Alpha alpha){
        if(!s.room((sections+1)*2,sections*2))return;
        auto p=path(0.f);
        Vec previous{},axis{};
        for(int j=0;j<=sections;++j){
            auto u=float(j)/sections;
            auto next=j<sections?path(float(j+1)/sections):p;
            Vec dir=j?next-previous:next-p;
            Vec across=cross(cam.eye,dir);
            if(dot(across,across)<.000001f)across=j?axis:cam.up;
            if(j&&dot(across,axis)<0)across=-across;
            axis=unit(across);
            auto col=tint52(color,alpha(u));
            auto id=unsigned(s.vertices.size());
            s.vertices.emplace_back(p-axis*width,u,0.f,col);
            s.vertices.emplace_back(p+axis*width,u,1.f,col);
            if(j){s.tri(id-2,id-1,id);s.tri(id,id-1,id+1);}
            previous=p;p=next;
        }
    }
    void ray(Vec p,Vec u,Vec v,Vec color,float a){
        uint32_t center=tint52(color,a),end=tint52(color,0);
        s.quad(p-v,p+v,p+u,p+u,center,end);
        s.quad(p-v,p+v,p-u,p-u,center,end);
    }
    void glow(Vec p,float r,Vec c,float a,int petals=9){
        if(a<.002f||!s.room(petals+1,petals))return;
        auto id=unsigned(s.vertices.size());
        s.vertices.emplace_back(p,.5f,.5f,tint52(c,a));
        auto edge=tint52(c,0);
        for(int j=0;j<petals;++j){
            float phi=tau*j/petals;
            s.vertices.emplace_back(p+(cam.right*std::cos(phi)+cam.up*std::sin(phi))*r,.5f,.5f,edge);
            s.tri(id,id+1+j,id+1+(j+1)%petals);
        }
    }
    void glint(Vec p,float r,Vec c,float a,float rotation=0){
        Vec x=cam.right*std::cos(rotation)+cam.up*std::sin(rotation);
        auto y=cross(x,cam.eye);
        ray(p,x*r,y*(r*.073f),c,a);
        ray(p,y*(r*.74f),x*(r*.069f),c,a);
        glow(p,r*.56f,c,.44f*a,8);
    }
};
#include "Flourish.h"
#include "FloorSeal.h"
struct Shower {
    struct Dot{Vec p,v;float born{-10},life{},energy{};unsigned key{};};
    std::array<Dot,264> pool{};
    unsigned cursor{},epoch{};
    float last=-1.f;
    void spawn(Vec p,Vec v,float t,float life,float energy){
        const auto tag=cursor++;
        pool[tag%pool.size()]={p,v,t,life,energy,tag};
    }
    void pick(const Fabric& surface,float t,bool reverse){
        if(t==last||t<last+.011f)return;
        if(t<.01f&&last>=0)return;
        const auto n=surface.edgeCount;
        const float dt=std::clamp(t-last,.01f,.05f);
        last=t;++epoch;
        if(!n)return;
        const bool split=!reverse&&t>=cue::seal.end;
        const unsigned sampleCount=(std::min)(n,unsigned(dt*(split?850:530)+.7f));
        for(unsigned j=0;j<sampleCount;++j){
            auto i=((j*n/sampleCount)+epoch*13)%n;
            auto& edge=surface.edge[i];
            unsigned seed=epoch*17+j;
            Vec away=unit(Vec{edge.p.x,edge.p.y,0}+radial(seed52(seed,2)*tau)*6);
            auto v=away*(10+30*seed52(seed,17))+radial(seed52(seed,9)*tau)*8+
                axisZ*(split?9+42*seed52(seed,23):18+29*seed52(seed,23));
            if(reverse&&t>=cue::redress.start)v=-v;
            spawn(edge.p,v,t,(split?.34f:.21f)+.21f*seed52(seed,4),edge.energy);
        }
    }
    void draw(Paint52& fx,float t,float fade){
        for(auto& p:pool){
            float age=t-p.born;
            if(age<0||age>=p.life||!(p.life>.001f))continue;
            auto u=age/p.life;
            auto center=p.p+p.v*age-axisZ*(31.f*age*age);
            const float spin=p.key*2.39996f+age*9;
            const float w=(1-u)*(.45f+p.energy*.66f)*(.63f+seed52(p.key,6));
            Vec a=fx.cam.right*std::cos(spin)+fx.cam.up*std::sin(spin);
            Vec b=cross(a,fx.cam.eye);
            Vec color=p.key%3?blush:pearl;
            float power=fade*(1-ease(.21f,1.f,u));
            fx.s.diamond(center,a*w,b*(w*.37f),tint52(color,power));
            if(p.key%5==0)fx.glow(center,w*2.8f,color,.26f*power,6);
        }
    }
};
struct Coronation52 {
    Stream seal,motes;
    ViewAxes camera;
    Shower shards;
    unsigned drawn{},contacts{},acknowledged{};
    PerSlot<float> pulse{};
    float lastTime=-1;
    float z{},r{},power{},time{};
    static float turn(float t){return .94f*.92f*t;}
    Vec circle(float a,float offset=0,float h=0)const{
        return radial(a)*(r+offset)+axisZ*(z+h);
    }
    Vec rune(int n)const{return circle(tau*float(n)/12-turn(time),1,1.1f);}
    Vec socket(unsigned i,int side,float authored)const{
        const int j=int(std::round((turn(authored+.60f)+(i==1?-.48f:.05f))*12/tau));
        return rune((j+(side>0?0:6))%12);
    }
    void rings(Paint52& fx,bool enter){
        const float rotation=time*.94f;
        const float hover=enter?1-ease(4.2f,4.68f,time):1;
        const float waist=enter?window(2.65f,3.12f,4.01f,4.52f,time):0;
        for(int k=-1;k<=1;k++){
            auto path=[&](float u){
                float a=tau*u;
                return circle(a,k*1.7f,k*(1.42f+.36f*std::cos(12*(a+rotation)))+.68f*std::sin(a*3-rotation));
            };
            auto gain=[&](float u){
                float facing=dot(radial(tau*u),camera.eye);
                float w=.76f+.23f*std::sin(u*12*tau+time*4);
                return (1-.56f*waist*ease(.78f,.98f,facing))*power*w*(k?.71f:1.f);
            };
            fx.ribbon(168,k?.25f:.52f,k?blush:rose,path,gain);
            if(!k)fx.ribbon(168,1.66f,rose,path,[&](float u){return .18f*gain(u);});
        }
        for(int k:{-1,1})fx.ribbon(180,.23f,honey,[&](float u){
            float a=tau*u;
            return circle(a,.82f*std::cos((a+rotation)*12),k*2.73f*std::sin((a+rotation)*6));
        },[&](float){return power*.61f;});
        for(int j=0;j<12;++j){
            float a=tau*float(j)/12-turn(time);
            auto bright=power*(.61f+.16f*std::sin(j*1.93f+5*time));
            auto high=hover*((j%2)?6.8f:9.25f)+1.f;
            auto p=rune(j);
            fx.glow(p,6,rose,.38f*bright);fx.glint(p,6.4f,pearl,1.8f*bright,.23f);
            fx.s.diamond(p,radial(a+pi*.5f)*1.1f,axisZ*1.63f,tint52(honey,1.42f*bright));
            fx.glint(circle(a,1,high),2.95f,blush,1.56f*bright);
            for(int h:{-1,1}){
                fx.ribbon(12,.25f,blush,[&](float u){
                    return circle(a+h*.255f*u,1+.85f*std::sin(pi*u),1.3f+(high-1.3f)*sq(1-u));
                },[&](float){return .9f*bright;});
                fx.ribbon(9,.22f,pearl,[&](float u){
                    return circle(a+h*.075f*std::sin(pi*u),1.14f,mix(-2.92f,high*.77f,u));
                },[&](float){return bright*.84f;});
            }
            for(int m=1;m<=7;m++){
                auto q=circle(a+m*tau/96,1,-1.16f);
                fx.s.diamond(q,camera.up*.41f,camera.right*.37f,tint52(honey,bright));
            }
        }
    }
    void bolt(Paint52& fx,const Frame& f,unsigned i,int side,Vec hit,
              float origin,float gain){
        auto src=socket(i,side,origin);
        auto ray=beam(f,Slot(i),side,src,hit,1);
        if(!ray.on)return;
        drawn|=1u<<i;
        const auto a=ray.gain*gain;
        auto path=[&](float u){return ray.point(u*ray.head);};
        fx.ribbon(30,2.08f,rose,path,[&](float){return a*.46f;});
        fx.ribbon(30,.66f,honey,path,[&](float){return a;});
        fx.ribbon(30,.27f,pearl,path,[&](float){return a*1.84f;});
        for(int k:{-1,1})fx.ribbon(32,.33f,k>0?honey:blush,[&](float u){
            float v=u*ray.head,q=v*15-time*13;
            return ray.point(v)+(axisZ*std::sin(q)+camera.right*std::cos(q))*(k*1.71f*std::sin(pi*v));
        },[&](float){return .87f*a;});
        auto tip=path(1);
        fx.glow(tip,6.7f,rose,.64f*a);fx.glint(tip,8,pearl,1.71f*a);
        fx.glint(src,11.7f,pearl,a*1.47f,.3f);
    }
    static void impact(Paint52& dust,const ViewAxes& camera,Vec hit,unsigned i,float age,float gain){
        const auto energy=(1-ease(.02f,.28f,age))*gain;
        if(energy<=0)return;
        auto nearSide=hit+camera.eye*1.52f;
        dust.glow(nearSide,11.8f,rose,.71f*energy);
        dust.glint(nearSide,11.9f,honey,1.74f*energy,.36f);
        for(int k=0;k<15;k++){
            auto d=radial(seed52(k,i)*tau)*(4+seed52(k,73)*9)+axisZ*(15*seed52(k,24)-4);
            auto p=hit+d*(1-std::exp(-age*12.6f));
            dust.s.diamond(p,radial(seed52(k,4)*pi+age*4)*.51f,axisZ*.83f,tint52(pearl,energy));
        }
    }
    struct Cues {
        unsigned aim{},receipt{};
        PerSlot<float> hit{},shatter{};
        Pins ends{};
        bool reverse{},low{};
        float t{},height{},sole{1.f};
    };
    void run(const Cues& c,const Placement& where,const Fabric& fabric){
        seal.clear();motes.clear();drawn=0;
        if(c.t<lastTime||c.reverse){contacts=acknowledged=0;pulse={};}
        lastTime=c.t;
        bool enter=!c.reverse;
        auto f=sample(enter?Direction::Enter:Direction::Restore,c.t,Mask(c.aim));
        float gain=c.low?.54f:1.f;
        time=c.t+(enter?.60f:8.f);
        power=gain*(enter?window(1.68f,2.16f,4.77f,5.23f,time):window(8.10f,8.43f,9.44f,9.78f,time));
        z=(std::max)(1.f,c.height);
        r=46+3*std::sin(c.t*2.1f);
        Paint52 fx{seal,camera},dust{motes,camera};
        if(power>.002f)rings(fx,enter);
        if(enter)for(unsigned i=0;i<count;++i){
            if(!(c.aim&(1u<<i)))continue;
            // Flight is pinned to the authored beat. A late mesh can add
            // one surface impact but cannot wind the moving seal back.
            const auto bit=1u<<i;
            const float strike=cue::beats[i].strike,age=c.t-strike;
            if(age<=-cue::flight)continue;
            if(age<.18f){
                auto& k=f.layer[i];
                k.flight=saturate(1+age/cue::flight);k.age=age;k.active=age>=0;
                for(int j=0;j<2;++j)bolt(fx,f,i,j?1:-1,c.ends[i][j],strike,gain);
            }
            if(age<0)continue;
            if(!(acknowledged&bit)&&(c.receipt&bit)&&c.t>=c.hit[i]&&c.t<=cue::duration-.34f){
                acknowledged|=bit;pulse[i]=c.t;
            }
            if(acknowledged&bit){
                const auto since=c.t-pulse[i];
                if(since>=.28f)continue;
                contacts|=bit;
                for(auto hit:c.ends[i])impact(dust,camera,hit,i,since,gain);
            }else if(age<.46f){
                float hold=(1-ease(.09f,.46f,age))*.56f*gain;
                for(auto hit:c.ends[i])dust.glow(hit+camera.eye*.52f,4.f,blush,hold);
            }
        }
        // Use the same actor-local zero points as the two authored clips.
        // No additional task, emitter, rendered node or render-target allocation.
        const float envelope=enter?window(.38f,1.8f,6.36f,6.80f,time):window(8,8.42f,9.97f,10.50f,time);
        const float base=std::clamp(c.sole,1.f,50.f);
        Flourish54 flourish{fx,time,gain,enter};
        flourish.palms(where.goal[unsigned(Slot::Sleeves)]);
        flourish.ascent(base,where.top);
        flourish.transition(base,where.top);
        flourish.lift();
        static const FloorSeal54 floorSeal;
        float bloom=.4f*envelope+power*bell((z-3)/9);
        floorSeal.draw(seal,-time*.146f,gain*(.765f*bloom+.325f*envelope),
                       enter?(c.t-4.10f)*89:c.t*53);
        flourish.wind(enter?window(0,.42f,5.77f,6.20f,c.t):window(0,.25f,2.06f,2.5f,c.t));
        shards.pick(fabric,c.t,!enter);
        shards.draw(dust,c.t,gain*(1-(enter?cue::landing:cue::cooldown).smooth(c.t)));
        auto countV=(10000u-(std::min)(unsigned(motes.vertices.size()),10000u))/4;
        auto countT=(8600u-(std::min)(unsigned(motes.indices.size()/3),8600u))/2;
        auto budget=(std::min)(countV,countT);
        // The boundary is generated by exactly the same triangle cuts as
        // the garment. Even dark diffuse maps get a continuous luminous rim.
        for(int pass=0;pass<2&&budget>0;++pass){
            float width=pass?.66f:.22f;
            auto color=tint52(pass?rose:pearl,gain*(pass?.43f:1.f));
            for(unsigned j=0;j<fabric.strokeCount&&budget;++j){
                auto& line=fabric.strokes[j];
                auto delta=line.b-line.a;
                auto across=unit(cross(camera.eye,delta))*width;
                auto tip=unit(delta)*.12f;
                auto a=line.a+camera.eye*.088f-tip,b=line.b+camera.eye*.088f+tip;
                motes.quad(a-across,a+across,b+across,b-across,color,color);
                --budget;
            }
        }
        for(auto* s:{&seal,&motes})for(auto& v:s->vertices)v.pos=where.root(v.pos);
    }
};
}
