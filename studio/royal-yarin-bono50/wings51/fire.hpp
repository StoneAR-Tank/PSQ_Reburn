#pragma once
struct Fire{
    struct Vertex{ V p;F4 c;V uv;};
    vector<Vertex> lines;
    V cam,right,up,front;
    const Body* pose=nullptr;
    float time,scale;
    unsigned selected=63;
    static constexpr float tau=2*pi;
    static constexpr float strikes[]={1.80f,2.18f,2.31f,2.46f,2.69f,3.5f};
    static constexpr float breaks[]={4.84f,4.98f,4.57f,4.70f,4.43f,4.3f};
    static float level(float t){
        struct Key{float t,z;};
        static constexpr Key keys[]={{1.28f,169},{1.60f,163},{1.80f,150},{2.18f,118},{2.31f,112},{2.46f,104},{2.69f,90},{3.5f,32},{3.90f,-6.6f},{4.1f,-7.78f}};
        if(t<=keys[0].t)return keys[0].z;
        for(int i=1;i<int(size(keys));++i){
            auto [a,z]=keys[i-1];auto [b,y]=keys[i];
            if(t<=b){
                auto slope=[](int j){
                    if(j==0||j==int(size(keys))-1)return 0.f;
                    float left=(keys[j].z-keys[j-1].z)/(keys[j].t-keys[j-1].t);
                    float right=(keys[j+1].z-keys[j].z)/(keys[j+1].t-keys[j].t);
                    return left*right>0?2*left*right/(left+right):0.f;
                };
                float s=sat((t-a)/(b-a)), r=1-s;
                return mix(z,y,s*s*(3-2*s))+(b-a)*s*r*(r*slope(i-1)-s*slope(i));
            }
        }
        return -7.78f;
    }
    #include "shapes.inc"
    #include "crown.inc"
    #include "weave.inc"
    V origins[6][2]{};
    void prepare(const Bank& b){
        Body sample;pose=&sample;
        for(int i=0;i<6;i++){
            Pose z;float angle; V root;
            b.at("ritual").sample(breaks[i]*30,z,root,angle);b.compose(z,sample.abs);
            for(int j=0;j<2;j++)origins[i][j]=socket(i,j?1:-1);
        }
        pose=nullptr;lines.reserve(75000);
    }
    void draw(const Body& a,float t,unsigned mask,float strength,V e,V r,V u){
        lines.clear();pose=&a;cam=e;right=r;up=u;time=t;scale=strength;selected=mask;front=unit(e-V{0,0,80});
        #include "sequence.inc"
    }
};
