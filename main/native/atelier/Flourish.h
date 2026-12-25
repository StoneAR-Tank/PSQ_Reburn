// Within psq::atelier, after Paint52. Authored paths use actor-space units.
// These vertices only live in the private seal page for the current frame.
struct Flourish54 {
    Paint52& fx;
    float time, gain;
    bool enter;
    static constexpr float seed(unsigned i,unsigned s=0){
        uint32_t h=i*314159269u+s*2654435761u+1u;
        h=(h^(h>>16u))*2246822519u;h=(h^(h>>13u))*3266489917u;
        return float(h^(h>>16u))*(1.f/4294967296.f);
    }
    static float cycle(float x){return x-std::floor(x);}
    void chip(Vec p,float size,Vec c,float energy,float a){
        if(energy<.004f)return;
        Vec x=fx.cam.right*std::cos(a)+fx.cam.up*std::sin(a);
        fx.s.diamond(p,x*(.56f*size),cross(x,fx.cam.eye)*size,tint52(c,energy));
    }
    // Follow wrist bones independently of the gloves that are being replaced.
    void palms(const Pair& hands){
        float a=gain*(enter?window(.03f,.68f,1.28f,1.89f,time):window(8,8.23f,8.55f,8.94f,time));
        if(a<.002f)return;
        for(auto palm:hands){
            fx.glow(palm,12,rose,.37f*a);fx.glint(palm,7,pearl,a);
            for(unsigned k=0;k<21;k++){
                float u=cycle(time*1.92f+seed(k,62));
                Vec p=palm+radial(seed(k,42)*tau+3*u)*(2+4*u)+axisZ*(16*u);
                chip(p,.62f,honey,a*(1-u)*.85f,u*tau);
            }
        }
    }
    void ascent(float bottom,float top){
        float start=enter?.91f:8.1f, end=enter?1.96f:9.48f;
        float a=gain*window(start,start+.34f,end,end+.23f,time);
        if(a<.002f)return;
        for(int side:{-1,1}){
            float base=(time-start)*7.69f+.39f+float(side)*pi*.5f;
            auto point=[&](float v){
                float u=Span{start,end}.linear(time-.44f*(1-v));
                float radius=18+6*std::sin(u*pi)+23*ease(.821f,1.f,u);
                return radial(base+3.52f*(v-1))*radius+axisZ*mix(bottom+1,top+17,u);
            };
            fx.ribbon(54,.39f,pearl,point,[&](float v){return a*v*1.25f;});
            fx.ribbon(54,1.46f,rose,point,[&](float v){return a*v*.21f;});
            fx.glint(point(1),8,pearl,a*1.5f);
            for(unsigned k=0;k<65;k++){
                float v=cycle(seed(k,1)+time*1.47f);
                Vec p=point(v)+radial(seed(k,44)*tau)*(5*(1-v));
                p.z+=2.8f*(seed(k,128)-.5f);
                fx.glow(p,.95f,blush,a*.51f*seed(k,5),5);
            }
        }
    }
    void transition(float bottom,float top){
        float a=gain*(enter?window(1.79f,1.99f,2.28f,2.59f,time):window(9.39f,9.55f,9.78f,9.93f,time));
        if(a<.002f)return;
        for(unsigned k=0;k<120;k++){
            float u=cycle(seed(k,20)+.82f*time);
            Vec p=radial(1.5f*time+tau*seed(k,15))*(12+13*seed(k,160))+axisZ*mix(bottom,top,u);
            fx.glint(p,.93f+1.42f*seed(k,55),mix(honey,blush,seed(k,7)),a*std::sin(pi*u)*.91f,u*2);
        }
    }
    void lift(){
        float a=gain*(enter?window(4.48f,4.94f,6.05f,6.64f,time):window(8.04f,8.19f,8.43f,8.72f,time));
        if(a<.002f)return;
        for(unsigned k=0;k<164;k++){
            float u=cycle(seed(k,8)+.79f*time);
            Vec p=radial(seed(k)*tau+1.47f*u)*((19+seed(k,34)*40)*(1-.68f*u))+axisZ*(1+93*u);
            chip(p,1.08f,mix(blush,honey,seed(k,179)),a*(1-u)*.7f,-.2f-.18f*std::sin(time*4+float(k)));
        }
    }
    // Local petals only. The landscape, lighting and camera remain the player's.
    void wind(float fade){
        if(fade<.002f)return;
        for(unsigned k=0;k<136;k++){
            float r=48+seed(k,8)*183;
            float a=tau*seed(k,94)+time*(.08f+seed(k,71)*.16f);
            float v=cycle(seed(k,21)-time*(.054f+seed(k,11)*.047f));
            Vec p=radial(a)*(r+8*std::sin(2.4f*time+k))+axisZ*(245*v-6+4*std::sin(1.3f*time+2*k));
            float f=fade*window(.05f,.19f,.89f,1,v);
            if(dot(fx.cam.eye,p-axisZ*78)>0)f*=ease(12,40,std::abs(dot(fx.cam.right,p)));
            if(f<.015f)continue;
            float size=(.77f+1.17f*seed(k,2))*f,w=1.91f*time+k*.894f;
            Vec x=radial(w),y=unit(cross(x,axisZ)+axisZ*(.57f*std::sin(3.52f*time+k*.916f)));
            Vec normal=unit(cross(x,y));
            // Curled petals in three dimensions, with a soft darker tip.
            Vec tip=p+y*(.81f*size)+normal*(.44f*size),base=p-y*(.81f*size);
            Vec mid=p+normal*(.345f*size);
            auto edge=tint52(rose,.16f*f*gain),center=tint52(blush,.59f*f*gain);
            for(int side:{-1,1}){
                auto rim=mid+(x*(.71f*side)+normal*.26f)*size;
                fx.s.quad(rim,tip,mid,base,edge,center);
            }
        }
    }
};
