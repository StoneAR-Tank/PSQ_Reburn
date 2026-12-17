#pragma once
#include "motion.hpp"
constexpr float west=-545,east=545,south=-1280,north=1510;
inline float height(float x,float y){
    if(y<0)return 0;
    if(y>=288)return -64;
    if(x<-196)return -64*y/288;
    int n=x>196?12:8;
    return -(floorf(y*n/288)+1)*64/n;
}
inline V planar(V a){return {a.x,a.y,0};}
inline float terrain(V p){
    float z=0;for(int i=-5;i<=5;i++)z+=height(p.x,p.y+3.6f*i);
    return z/11;
}
struct Block{float x,y,r;};
inline const vector<Block> columns=[](){
    vector<Block> a;
    for(float sg:{-1.f,1.f}){
        for(float y:{-1100.f,-828.f,-556.f,-284.f,-50.f,345.f,660.f,975.f,1290.f})
            a.push_back({sg*488,y,30});
        for(float y:{-1100.f,-828.f,-556.f})a.push_back({sg*209,y,24});
        a.push_back({sg*318,825,53});
    }
    return a;
}();
inline void collide(V& p,float radius){
    p.x=clamp(p.x,west+radius,east-radius);p.y=clamp(p.y,south+radius,north-radius);
    for(int pass=0;pass<4;pass++){
    for(auto b:columns){
        V a={p.x-b.x,p.y-b.y,0};float u=len(a);
        if(u<b.r+radius)p+=(u<.001f?V{-sgn(b.x),0,0}:unit(a))*(b.r+radius-u);
    }
    for(float x:{-196.f,196.f}){
        V d={p.x-x,p.y-clamp(p.y,-18.f,306.f),0};
        if(len(d)<radius+6)p+=(len(d)<.001f?V{1,0,0}:unit(d))*(radius+6-len(d));
    }
    p.x=clamp(p.x,west+radius,east-radius);p.y=clamp(p.y,south+radius,north-radius);
    }
}
struct Foot{
    V ball,initial,target;
    float angle=0,first=0,last=0,pitch=0,elevation=0;V ankle;
    bool swing=false;
};
struct Input{
    bool w=false,a=false,s=false,d=false,shift=false,alt=false;
    bool moving()const{return (w!=s)||(a!=d);}
};
enum class Mode{Idle,Move,Jump,Pose};
struct Actor{
    Pose abs{},local{},neutral{};
    V pos{0,-385,0},vel{},lastVel{};
    float heading=0,ph=1,weight=0,run=0,sprint=0,crouch=0,steer=0;
    float airtime=0,vz=0,bounce=0,land=0,stance=0,impulse=0,look=0;
    int closing=-1,closeFrame=0;
    int age=0,action=0,rest=0,count=0,hits=0,wind=0;
    int jumps=0,collisions=0;
    int jumpFade=0;bool airborne=false,old=false;
    Foot feet[2]; Q flat[2];Q toe[2];
    float authentic=0;Pose lastPose{};float cadence=40,distance=0;
    V global(V p)const{return pos+yaw(p,heading);}
    V foot(const Bank& b,int s,int k=0)const{return global(b.mark(abs,s,k));}
    void init(const Bank& b,bool prior){
        old=prior;local=b.at("stand")[0].local;b.compose(local,abs);neutral=abs;
        for(int s=0;s<2;s++){
            feet[s].ankle=abs[8+s*3].p;feet[s].ball=foot(b,s);flat[s]=abs[8+s*3].q;toe[s]=abs[50+s].q;
        }
    }
    void branch(const Bank& b,int joint,Q q){
        bool part[N]={};part[joint]=true;V p=abs[joint].p;
        for(int j=joint;j<N;j++){
            if(b.parent[j]>=0&&part[b.parent[j]])part[j]=true;
            if(part[j])abs[j]={p+q.rot(abs[j].p-p),unit(q*abs[j].q)};
        }
    }
    static const char* gesture(int i){return i==1?"brush":i==2?"rest":"turnhead";}
    void poseKey(int k){if(!airborne&&weight<.1f&&!action){action=k;age=0;rest=0;}}
    void jump(){if(!airborne&&wind==0&&land<.22f){wind=6;action=0;rest=0;}}
    void blend(const Clip& clip,float f,float alpha){
        if(alpha<=0)return;
        Pose sample;V p;float ha;clip.sample(f,sample,p,ha);
        for(int j=0;j<N;j++)local[j]=mix(local[j],sample[j],alpha);
    }
    void arms(const Bank& b,int frame,float side,float forward,float stair,float power){
        local=b.at("stand")[frame%480].local;
        int clock=old?30:40;
        float base=old?220.f:288.f;
        blend(b.at(old?"stride":"gait"),base+ph*clock,weight);
        if(stair>.001f){
            Pose low;V p;float h;
            b.at("steps").sample(102+fmodf(ph,2)*29,low,p,h);
            for(int j=24;j<N;j++)if(j!=35&&j!=36)local[j]=mix(local[j],low[j],.38f*weight*stair);
        }
        float p=fmodf(ph,2);
        blend(b.at("runforward"),fmodf(40+p*24,48.f),run*weight);
        blend(b.at("sprintforward"),fmodf(30+p*18,36.f),sprint*weight);
        float hair=0;
        if(action){
            auto &k=b.at(gesture(action));age++;

            float a=smooth(0,10,float(age))*smooth(float(k.n),float(k.n-12),float(age));
            for(int j=0;j<N;j++){
                float release=smooth(j<24?.0f:.06f,j<24?.88f:1.f,weight);
                local[j]=mix(local[j],k[age].local[j],a*(1-release));
            }
            if(action==1)hair=a*sinf(weight*pi);
            if(age>=k.n||weight>.999f){action=age=rest=0;}
        }
        float jumping=airborne?smooth(0,7,airtime):land;
        if(jumping>.001f)blend(b.at("jump"),airborne?clamp(60-vz*6,42.f,81.f):85+16*(1-land),jumping*(1-.36f*weight));
        b.compose(local,abs);
        float beat=ph*pi;
        if(!old){
            float arc=weight*(1-run)*(power-1);
            branch(b,26,spun(5.1f*arc*cosf(beat-.33f)));
            for(int s=0;s<2;s++){
                float sg=s?1.f:-1.f;
                branch(b,28+s*3,turn({1,0,0},7*sg*arc*cosf(beat-.43f)));
                branch(b,29+s*3,turn({1,0,0},10*arc*(.5f+sg*.5f*cosf(beat-.86f))));
            }
        }
        if(hair>0){
            branch(b,31,turn({1,0,0},12*hair));
            branch(b,32,turn({0,1,0},14*hair));
        }
        branch(b,24,turn({1,0,0},-11*crouch-3*stair-3*impulse)*turn({0,1,0},-steer*4));
        branch(b,26,spun(-side*9+steer*5));
        branch(b,35,turn({1,0,0},6*crouch-5*stair+2*impulse)*spun(steer*10-side*6+look));
        for(int s=0;s<2;s++)branch(b,28+3*s,turn({0,1,0},(s?-1.f:1.f)*(3*crouch+3*fabsf(side)+2*stair+3*fabsf(steer))));
    }
    V station(const Bank& b,int s,V direction,float rate,float width,float step,float remaining){
        float sg=s?1.f:-1.f;
        V idle=b.mark(neutral,s);
        V rail{sg*width,8.1f,0};
        V stride=rail+direction*(step*.48f);
        V position=pos+vel*remaining+yaw(mix(planar(idle),stride,rate),heading);
        if(position.y>-12&&position.y<304&&position.x>=-196){
            float d=position.x>196?24.f:36.f;
            float off=yaw({0,-5,0},heading).y;
            float center=floorf((position.y+off)/d)*d+d*.5f;
            position.y=clamp(position.y+off,center-d*.5f+9.f,center+d*.5f-9.f)-off;
        }
        position.z=height(position.x,position.y+yaw({0,-5,0},heading).y)+ground;
        return position;
    }
    void animateFeet(const Bank& b,float rate,float step,V dir,float stairs,float elapsed,bool stopping);
    void tick(const Bank& b,const Input& in,float target,bool walk,bool sneak,int frame,float power);
};
struct Stage{
    Actor lane[2];
    int ticks=0;bool walk=true,sneak=false;
    float power=1;
    void reset(const Bank& b){*this=Stage{};lane[0].init(b,true);lane[1].init(b,false);}
    void tick(const Bank& b,Input k,float yaw){
        ++ticks;for(auto& a:lane)a.tick(b,k,yaw,walk,sneak,ticks,power);
    }
};


inline void Actor::animateFeet(const Bank& b,float rate,float step,V dir,float stairs,float motion,bool stopping){
    float width=3.55f+fabsf(dir.x)*min(14.f,step*.53f+1.2f)+3*crouch+1.2f*stairs;
    V target[2];float lift[2]{},toePitch[2]{};
    int support=int(ph)%2;
    if(stopping&&!airborne&&closing<0){
        float error=1.1f;
        for(int s=0;s<2;s++){
            V d=station(b,s,dir,0,width,step,0)-feet[s].ball;
            if(len(d)>error||feet[s].swing){
                closing=s;error=len(d);if(feet[s].swing)break;
            }
        }
        if(closing>=0){closeFrame=0;feet[closing].initial=feet[closing].ball;}
    }
    if(!stopping&&closing>=0){feet[closing].swing=false;closing=-1;}
    for(int s=0;s<2;s++){
        auto& k=feet[s];float sg=s?1.f:-1.f;
        float since=fmodf(ph+4-s,2.f);
        float launch=1.05f-.52f*run;
        bool swing=since>=launch;
        float u=sat((since-launch)/(2-launch));
        if(stopping){swing=s==closing;u=sat((closeFrame+1)/20.f);}
        if(airborne){k.swing=false;continue;}
        if(!stopping&&k.swing&&!swing){
            k.ball=k.target;k.angle=k.last;++count;
        }
        if(swing){
            if(!k.swing){k.initial=k.ball;k.first=k.angle;}
            float remain=stopping?0:cadence*(2-since);
            V predict=station(b,s,dir,stopping?0:rate,width,step,remain);
            if(!k.swing||stopping||u<.82f){
                k.target=predict;k.last=heading;
            }
            float travel=smooth01(u-.019f*sinf(pi*u));
            float arc=sinf(pi*u);arc*=arc;
            float dz=k.target.z-k.initial.z;
            float strideScale=sat(len(planar(k.target-k.initial))/32.f);
            k.ball=mix(k.initial,k.target,travel);
            float wiggle=(4.95f-3.4f*fabsf(dir.x))*strideScale;
            k.ball+=yaw({sg*wiggle*arc,0,0},heading);
            float base=mix(k.initial.z,k.target.z,dz>0?smooth(.01f,.64f,u):smooth(.36f,.99f,u));
            k.ball.z=base;
            lift[s]=(3.4f+3.2f*stairs+run*18.f)*(.55f*arc+.45f*powf(sinf(pi*powf(u,.8f)),2.f))*strideScale;
            if(stopping)lift[s]=max(lift[s],2.f*arc);
            k.angle=k.first+shortArc(k.last-k.first)*smooth(.14f,.87f,u);
            toePitch[s]=-(10+run*23)*sinf(pi*smooth(0,.75f,u))*strideScale;
            if(stopping&&u>=1){k.ball=k.target;k.angle=k.last;swing=false;closing=-1;++count;}
        }
        k.swing=swing;
        float yawDiff=shortArc(k.angle-heading);
        if(fabsf(yawDiff)>32){k.angle=heading+32*sgn(yawDiff);yawDiff=shortArc(k.angle-heading);}
        V at=yaw(k.ball-pos,-heading);
        float reach=len(planar(at)-V{sg*4,7,0});
        if(reach>33){
            V v=planar(at)-V{sg*4,7,0};at-=v*(1-33.f/reach);
            k.ball=global(at);
        }
        k.pitch+=clamp(toePitch[s]-k.pitch,-4.f,4.f);
        k.elevation+=clamp(lift[s]-k.elevation,-2.85f,3.25f);
        float slope=(k.ball.x<-196&&k.ball.y>0&&k.ball.y<288)?-12.53f:0;
        Q q=spun(-heading)*turn({1,0,0},slope)*spun(k.angle)*turn({1,0,0},k.pitch);
        int j=8+3*s,o=50+s;
        abs[o].p=abs[j].p+q.rot(neutral[o].p-neutral[j].p);
        abs[j].q=q*flat[s];abs[o].q=q*toe[s];
        V ball=b.mark(abs,s);
        at.z+=k.elevation;
        float raise=0;
        for(int k0=0;k0<5;k0++){
            V test=global(at+b.mark(abs,s,k0)-ball);
            float z=height(test.x,test.y);
            if(test.x>-196&&test.y>=0&&test.y<=303&&swing){
                float size=test.x>196?24.f:36.f;
                float edge=floorf(test.y/size)*size;
                if(edge<288)z+=size*(64.f/288.f)*smooth(min(12.f,.44f*size),0,test.y-edge);
            }
            raise=max(raise,z+ground-test.z);
        }
        at.z+=raise;target[s]=at+abs[j].p-ball;
        V diff=target[s]-k.ankle;
        float speedLimit=mix(3.5f,6.85f,run);
        if(len(diff)>speedLimit&&!jumpFade){
            target[s]=k.ankle+unit(diff)*speedLimit;
            float liftOff=0;
            for(int corner=0;corner<5;corner++){
                V p=global(target[s]-abs[j].p+b.mark(abs,s,corner));
                liftOff=max(liftOff,height(p.x,p.y)+ground-p.z);
            }
            target[s].z+=liftOff;
        }
        k.ankle=target[s];
    }
    if(airborne)return;
    if(closing>=0)++closeFrame;
    float drop=9.7f*crouch+wind*.68f+1.45f*land;
    for(int s=0;s<2;s++){
        int i=6+3*s;
        float a=len(abs[i+1].p-abs[i].p),c=len(abs[i+2].p-abs[i+1].p);
        V r=abs[i].p-target[s];
        drop=max(drop,r.z-sqrtf(max(0.f,a*a+c*c+2*a*c*cosf(10*rad)-r.x*r.x-r.y*r.y)));
    }
    stance=max(drop,mix(stance,drop,.34f));
    for(int i=4;i<N;i++)abs[i].p.z-=stance;
    for(int s=0;s<2;s++){
        int i=6+3*s,j=i+1,k=j+1,o=50+s;
        V hip=abs[i].p,knee=abs[j].p,ankle=abs[k].p;
        float a=len(knee-hip),c=len(ankle-knee),d=len(target[s]-hip);
        V axis=unit(target[s]-hip);
        V forward=yaw({0,1,0},shortArc(feet[s].angle-heading)*.65f+(s?-1:1)*5.f);
        V pole=unit(forward-axis*dot(forward,axis));
        float y=(a*a-c*c+d*d)/(2*d);
        V mid=hip+axis*y+pole*sqrtf(max(0.f,a*a-y*y));
        abs[i].q=unit(between(knee-hip,mid-hip)*abs[i].q);
        abs[j]={mid,unit(between(ankle-knee,target[s]-mid)*abs[j].q)};
        abs[o].p+=target[s]-ankle;abs[k].p=target[s];
    }
}
inline void Actor::tick(const Bank& b,const Input& in,float target,bool walk,bool sneak,int frame,float power){
    V dir=unit(V{float(in.d)-in.a,float(in.w)-in.s,0});
    bool moving=in.moving();
    float diff=shortArc(target-heading);
    float yawStep=moving?clamp(.14f*diff,-5.8f,5.8f):0;
    heading+=yawStep;steer=mix(steer,yawStep/5.8f,.16f);
    look=mix(look,(!moving&&fabsf(diff)<85&&action==0)?diff*.23f:0,.07f);
    if(!moving&&!airborne&&!action&&++rest>=465){poseKey(1+(frame/460)%3);}
    if(moving)rest=0;
    crouch=mix(crouch,sneak&&!airborne?1.f:0.f,.12f);
    float grade=smooth(-105,-14,pos.y)*smooth(395,302,pos.y);
    float strafe=fabsf(dir.x),back=max(0.f,-dir.y);
    bool dash=in.alt&&dir.y>.4f&&!sneak;
    float fast=((walk==in.shift||dash)&&!sneak&&moving)?1.f:0.f;
    fast*=1-grade;
    run=mix(run,fast,.135f);sprint=mix(sprint,dash?fast:0,.14f);
    float pace=mix(old?30.f:40.f,34.f,grade);
    float stride=mix(old?43.6f:46.2f,pos.x>196?24.f:pos.x<-196?32.f:36.f,grade);
    float base=stride/pace;
    float speed=mix(base,mix(3.86f,5.4f,sprint),run)*(1-.53f*strafe-.27f*back)*(1-.36f*crouch);
    cadence=mix(pace-6*strafe,23-5*sprint,run);
    V goal=yaw(dir,heading)*speed;
    Pose previous=abs;
    V prior=pos;
    vel=mix(vel,goal,airborne?.036f:moving?.24f:.184f);
    if(!moving&&len(vel)<.041f)vel={};
    pos+=vel;collide(pos,18);
    V actual=planar(pos-prior);
    if(len(actual-vel)>.01f)++collisions;
    vel=actual;distance+=len(actual);
    float z=terrain(pos);
    if(wind&&!--wind){jumpFade=7;lastPose=previous;vz=3.8f;airborne=true;airtime=0;++jumps;}
    land=max(0.f,land-.045f);
    if(airborne){
        ++airtime;pos.z+=vz;vz-=.174f;
        if(pos.z<=z&&vz<0){
            jumpFade=8;lastPose=previous;airborne=false;pos.z=z;land=1;vz=0;
            for(int s=0;s<2;s++){
                auto& k=feet[s];k.angle=heading;k.swing=false;k.pitch=0;k.elevation=0;
                k.ball=station(b,s,dir,0,4,0,0);k.initial=k.ball;
            }
            ph=1;
        }
    }else pos.z=z;
    float rate=sat(len(actual)/max(.15f,speed));
    bool active=len(actual)>.038f;
    weight=clamp(weight+(active?(action?.033f:.055f):-.043f),0.f,1.f);
    if(active&&!airborne){
        ph=fmodf(ph+max(.45f,rate)/cadence,4.f);
        lastVel=unit(actual);
    }
    if(!active&&weight==0&&closing<0)ph=1;
    impulse=mix(impulse,(moving?1.f:0.f)-weight,.17f);
    V travel=yaw(lastVel,-heading);
    arms(b,frame,travel.x*weight,travel.y,grade,power);
    bool direct=active&&dir.y>.999f&&rate>.994f&&run<.01f&&fabsf(steer)<.01f&&crouch<.01f&&grade<.001f&&weight>.999f&&!airborne&&!wind&&!jumpFade&&!action;
    authentic=clamp(authentic+(direct?.042f:-.091f),0.f,1.f);
    Pose clean=abs;
    animateFeet(b,rate,min(stride,len(vel)*cadence),travel,grade,weight,!active);
    if(authentic>0&&!airborne){
        for(int i=4;i<N;i++)abs[i]=mix(abs[i],clean[i],smooth01(authentic));
    }
    if(!airborne&&!jumpFade&&authentic>0&&authentic<1){
        // After crossfading from a captured stride to free locomotion, resolve the sole again.
        for(int s=0;s<2;s++){
            float correction=0;
            for(int point=0;point<5;point++){
                V p=foot(b,s,point);correction=max(correction,height(p.x,p.y)+ground-p.z);
            }
            if(correction>.012f){
                int i=6+s*3,j=i+1,k=i+2;
                V h=abs[i].p,m=abs[j].p,e=abs[k].p;
                float l=len(m-h),r=len(e-m);
                V goal=e+V{0,0,correction},n=unit(goal-h);
                float d=len(goal-h),u=(l*l-r*r+d*d)/(2*d);
                V pole=unit(m-h-n*dot(m-h,n));
                V knee=h+n*u+pole*sqrtf(max(0.f,l*l-u*u));
                abs[i].q=unit(between(m-h,knee-h)*abs[i].q);
                abs[j]={knee,unit(between(e-m,goal-knee)*abs[j].q)};
                abs[k].p=goal;abs[50+s].p.z+=correction;
            }
        }
    }
    if(jumpFade){
        float amount=smooth(8,0,float(--jumpFade));
        for(int i=4;i<N;i++)abs[i]=mix(lastPose[i],abs[i],amount);
    }
}
