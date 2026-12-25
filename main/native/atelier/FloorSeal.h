// Actor-space equivalent of the film's Seal.hlsli. The stencil is immutable
// across casts. Draw horizontal strokes, even under an edge-on camera.
struct FloorSeal54 {
    struct Station{Vec a,b;float power;bool next;};
    std::vector<Station> stencil;
    FloorSeal54(){
        stencil.reserve(2600);
        auto line=[&](Vec a,Vec b,float w,float power=1.f){
            Vec edge=unit(cross(axisZ,b-a))*w;
            stencil.push_back({a-edge,a+edge,power,true});
            stencil.push_back({b-edge,b+edge,power,false});
        };
        auto loop=[&](int count,float width,auto at,float strength=1.f){
            // One shared vertex pair per join. Keep every etched line inside
            // the fixed private page when a bolt and the ascent overlap.
            for(int i=0;i<=count;i++){
                float u=tau*i/count,dt=tau/count;
                Vec p=at(u),edge=unit(cross(axisZ,at(u+dt)-at(u-dt)))*width;
                stencil.push_back({p-edge,p+edge,strength,i<count});
            }
        };
        for(float r:{49.f,48.f,57.f,58.f,40.f,38.6f})
            loop(96,r==49?.23f:r==57||r==40?.14f:.083f,[&](float a){return radial(a)*r;});
        for(float p:{0.f,.98f})loop(144,p==0?.13f:.078f,
            [&](float a){return radial(a)*(29+8*std::cos(8*a+p));},.65f);
        loop(84,.17f,[](float a){return radial(a)*(14+2*std::sin(6*a));},.45f);
        loop(64,.094f,[](float a){return radial(a)*18;},.66f);
        for(int i=0;i<12;i++){
            Vec u=radial(i*tau/12),v=cross(axisZ,u);
            for(float h:{7.5f,2.7f})for(float side:{-1.f,1.f}){
                Vec p=u*42.5f+v*(side*h);
                line(u*(42.5f-h/2.28f),p,.19f);line(p,u*(42.5f+h/2.28f),.19f);
            }
            for(float r:{11.f,10.2f})loop(32,.102f,[&](float a){return u*31+radial(a)*r;},r==11?1.f:.62f);
        }
        for(unsigned i=0;i<56;i++){
            unsigned code=unsigned(Flourish54::seed(i,44)*32);
            Vec y=radial(tau*(i+.5f)/56),x=cross(axisZ,y),p=y*53;
            auto pen=[&](float u,float v){return p+(x*u+y*v)*3.28f;};
            Vec side=x*((code&1)?-1.7056f:1.7056f);
            line(pen(0,-.75f),pen(0,.74f),.112f);
            line(pen(0,.64f),p+side,.112f);
            if(code&2)line(pen(0,-.5f),p-side,.112f);
            if(code&4)line(pen(0,.64f),p-side,.112f);
            if(code&8)line(pen(-.42f,.03f),pen(.42f,-.36f),.112f);
            if(code&16)line(p+side,pen(0,-.5f),.112f);
        }
    }
    void draw(Stream& out,float angle,float a,float ripple)const{
        if(a<.002f)return;
        Vec x=radial(angle),y=cross(axisZ,x);
        auto place=[&](Vec p){return x*p.x+y*p.y+axisZ*.65f;};
        for(auto& u:stencil){
            auto c=tint52(rose,a*u.power);
            auto i=unsigned(out.vertices.size());
            out.vertices.emplace_back(place(u.a),.5f,.5f,c);
            out.vertices.emplace_back(place(u.b),.5f,.5f,c);
            if(u.next){out.tri(i,i+1,i+2);out.tri(i+2,i+1,i+3);}
        }
        if(ripple<=0||ripple>=64)return;
        auto c=tint52(rose,.42f*a*window(0,6,54,64,ripple));
        for(int i=0;i<96;i++){
            Vec u=radial(tau*i/96),v=radial(tau*(i+1)/96),z=axisZ*.74f;
            out.quad(z+u*ripple,z+v*ripple,z+v*(ripple+1.64f),z+u*(ripple+1.64f),c,tint52(rose,0));
        }
    }
};
