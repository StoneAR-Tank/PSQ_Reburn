    void scatter(){
        // Seeds are evaluated directly in local time so exact seeks never replay events.
        const float t=time;
        float white=smooth(.08f,.4f,t)*(1-smooth(.68f,1.15f,t));
        float spin=t*.68f;
        for(int j=0;j<196;j++){
            float h=random(j+110),az=random(j+274)*tau;
            float start=.50f+h*.604f+random(672+j)*.092f,finish=1.30f+.34f*random(84+j);
            if(t<start||t>finish)continue;
            float u=rate(t,start,finish),smoothU=smooth01(u);
            float dex=(j&1?1.f:-1.f);
            float r0=10.f+14.f*(1-h);
            float end=23.6f+((j%3)?27.f:0);
            V a=polar(az,r0,14.f+122*h);
            V b=polar(az+dex*.82f,28.f+33*random(831+j),a.z+19);
            V c=polar(az+dex*1.48f,74.f,146+random(491+j)*43);
            V d=polar(az+dex*2.24f,end,165.f);
            float g=scale*smooth(0,.12f,u)*(1-smooth(.72f,1.f,u));
            V z=bezier(a,b,c,d,u);
            V pigment=mix(petal,gold,random(j+176));
            if(j%4==0)fallingPetal(z,az+u*6,u*9,1.05f+1.03f*h,g);
            else if(j%5==0)glimmer(z,2.23f,gold*g,az+spin);
            else glow(z,1.16f+1.6f*random(j+333),pigment*(g*1.62f));
            if(j%3==0){
                V prev=z;
                for(int i=1;i<=8;i++){
                    float q=1-i/9.f;V p=bezier(a,b,c,d,max(0.f,u-.014f*i));
                    line(prev,p,.15f+.18f*q,pigment*(1.17f*q*g));prev=p;
                }
            }
        }
        // Two silk streamers spiral from the old hem. Both terminate in the moving crown.
        for(float s:{-1.f,1.f}){
            for(int i=0;i<84;i++){
                float u=i/84.f,v=(i+1)/84.f;
                float w=smooth(u-.155f,u+.1f,(t-.39f)/.79f)*(1.f-smooth(u+.34f,u+.52f,(t-.39f)/.79f));
                if(w<.01f)continue;
                auto path=[&](float d){
                    float phi=tau*(d*.91f+t*.19f)+(s<0?pi:0);
                    return polar(phi,23+12*d+7*cosf(d*tau),mix(3,166,d));
                };
                V a=path(u),b=path(v);
                float y=sin(pi*u);
                line(a,b,.74f*y,rose*(scale*w*.57f));
                line(a,b,.27f*y,ivory*(w*scale));
            }
        }
        if(t<1.24f){
            V mid=mix(at(38),at(39),.5f)+V{0,4,4};
            glow(mid,16.f,rose*(.26f*white));
            if(t>.49f)glimmer(mid,4.f*white,ivory*(white*scale),.2f);
        }
    }
    void glyph(int k,V pos,int sign,float turn,float a,float size){
        // Travelling seals are recognizable line profiles: crown, wing, bodice, cuff, belt and a heeled boot.
        auto glyphPoint=[&](float x,float y){
            x*=sign;return pos+right*(size*(x*cosf(turn)-y*sinf(turn)))+up*(size*(x*sinf(turn)+y*cosf(turn)));
        };
        struct Point{float x,y;};
        auto stroke=[&](initializer_list<Point> outline){
            V last{};bool ok=false;
            for(auto [u,v]:outline){
                V p=glyphPoint(u,v);
                if(ok){line(last,p,.51f,petal*(a*.91f));line(last,p,.243f,pearl*(a*1.55f));}
                last=p;ok=true;
            }
        };
        glow(pos,size*1.61f,petal*(a*.64f));
        switch(k){
        case 0:stroke({{-.44f,-.74f},{-.13f,.04f},{.11f,.67f},{.91f,1},{.48f,.23f},{.60f,-.37f},{.13f,-.74f},{-.44f,-.74f}});break;
        case 1:stroke({{-.91f,-.54f},{-.56f,.27f},{-.43f,.9f},{.35f,.66f},{1.18f,-.28f},{.47f,-.06f},{.33f,-.63f},{-.32f,-.22f},{-.91f,-.54f}});
                stroke({{-.43f,.9f},{.33f,-.63f}});break;
        case 2:stroke({{-.64f,.94f},{0,.61f},{.72f,.91f},{.43f,-.23f},{.60f,-.62f},{0,-.98f},{-.63f,-.62f},{-.42f,-.23f},{-.64f,.94f}});
                stroke({{-.35f,.51f},{.33f,-.32f},{-.29f,-.32f},{.31f,.51f}});break;
        case 3:stroke({{-.62f,.94f},{0,.64f},{.56f,.89f},{.37f,-.81f},{-.04f,-1},{-.43f,-.87f},{-.62f,.94f}});stroke({{-.38f,.23f},{0,-.21f},{.45f,.23f}});break;
        case 4:stroke({{-.93f,.51f},{.97f,.51f},{.78f,-.11f},{.16f,-.16f},{0,-.87f},{-.21f,-.16f},{-.78f,-.11f},{-.93f,.51f}});stroke({{-.29f,.49f},{0,.81f},{.29f,.49f},{0,.12f},{-.29f,.49f}});break;
        default:stroke({{-.46f,1},{.35f,1},{.04f,-.14f},{.69f,-.58f},{.73f,-.86f},{.12f,-.88f},{-.39f,-.42f},{-.52f,-.93f},{-.57f,-.14f},{-.46f,1}});
        }
    }
    void weave(int k,int sign){
        float hit=strikes[k],start=hit-.208f;
        float t=time,u=rate(t,start,hit);
        if(t<start||t>hit+.244f)return;
        float a0=(sign==1?0.f:pi)+sign*(k==1?-.46f:.26f);
        V p0=polar(a0,51.5f,level(start)+.6f);
        V aim=socket(k,sign);
        V mid=polar(a0+.33f*sign,45.f,mix(p0.z,aim.z,.45f)+15);
        V guide=polar(a0+.58f*sign,26.f,aim.z+(k%2?-6.f:8.f));
        auto path=[&](float x){return bezier(p0,mid,guide,aim,smooth01(x));};
        float g=smooth(start,start+.043f,t)*(1-smooth(hit,hit+.092f,t))*scale;
        V p=path(u);
        for(int j=0;j<28&&g>.005f;j++){
            float q=u*(28-j)/28.f;
            V b=path(q),c=path(q-u/28.f);
            float gain=(1-j/34.f)*g;
            line(b,c,1.35f,petal*(gain*.73f));
            line(b,c,.395f,ivory*(gain*1.79f));
            for(int s:{-1,1}){
                auto silk=[&](float w){float d=t*21.f+w*13;return path(w)+V{.83f*cosf(d),sinf(d),1.9f*sinf(d)}*(s*1.1f*sinf(w*pi));};
                line(silk(q),silk(q-u/28),.163f,rose*(gain*1.16f));
            }
        }
        glimmer(p0,5.f,rose*(g*1.36f),.5f);
        if(g>.02f&&t<hit)glyph(k,p,sign,sign*(1-u)*.59f,g,3.62f+1.4f*u);
        float impact=pulse(t,hit+.013f,.103f)*scale;
        glimmer(aim,6.5f,ivory*(1.64f*impact),t*1.86f);
        glow(aim,12.f,rose*(impact*.84f));
        if(t>hit){
            float d=rate(t,hit,hit+.22f);
            for(int j=0;j<20;j++){
                float a=tau*j/20.f;
                V origin=aim+(right*cosf(a)+up*sinf(a))*((2+11*(1-(1-d)*(1-d)))*(.61f+random(j+k*34)));
                glow(origin,.84f+random(j*10),mix(rose,gold,random(j+159))*(1.43f*scale*(1-d)));
            }
        }
    }
    void shed(int k,int sign){
        float atTime=breaks[k];
        float d=time-atTime;
        if(d<-.064f||d>1.36f)return;
        float flash=pulse(d,.031f,.092f)*scale;
        V center=d<0?socket(k,sign):origins[k][sign>0?1:0];
        if(k==1)center+=V{14.f*sign,-5.f,4.f};
        glow(center,k==1?30.f:17.f,rose*(flash*.68f));
        glimmer(center,(k==1?11.f:7.9f),ivory*flash,.051f);
        if(d<0)return;
        int count=k==1?67:30;
        for(int j=0;j<count;j++){
            int seed=j*23+k*866+sign*13;
            float side=random(seed+2),u=d/(.55f+.70f*random(seed));
            if(u>=1)continue;
            float q=1-powf(1-u,3),a=tau*random(seed+5);
            float r=(12.f+side*24.f)*(k==1?1.64f:1);
            auto track=[&](float v){
                float wind=sin(a+v*6);
                V out=polar(a,r*(.25f+v*.75f),r*(.77f*random(seed+4)-.22f)*v);
                return center+out+V{sign*(r*.68f+wind*2.5f)*v,.14f*r*v,6*wind*(.13f+v*.84f)-u*u*18};
            };
            V p=track(q);
            float gain=(1-smooth(.28f,1,u))*scale*(.39f+.61f*random(seed+9));
            V col=mix(ivory,rose,side);
            if(j%4==0)fallingPetal(p,a+u*6,side*tau+7*u,(1.31f+side*1.55f)*(.8f+.2f*gain),gain*.96f);
            else if(j%6==1&&u<.68f)glimmer(p,2.f,col*gain,side+u);
            else glow(p,.77f+side*1.68f,col*(gain*1.38f));
            if(u<.39f&&j%3==0)line(p,track(max(0.f,q-.28f*(1-u))),.217f,col*(gain*(1-u*2.f)),0,.05f);
        }
    }
    void atmosphere(){
        // Depth separated gold flecks and burgundy petals at the courtyard perimeter.
        for(int j=0;j<205;j++){
            float seed=random(300+j),a=tau*random(j+247);
            V p=polar(a+time*.043f*(j%2?1.f:-1.f),66+211*random(j+478),-3+185*seed+time*3.f);
            float bright=.32f+.28f*sinf(1.31f*time+seed*13);
            if(abs(dot(p,right))<28&&dot(p,front)>0)continue;
            float size=.52f+random(j+142)*1.9f;
            glow(p,size,mix(gold,rose,seed)*bright);
            if(j%15==0)fallingPetal(p,seed*7+time,seed+time,2.f,.35f);
        }
        for(int i=0;i<72;i++){
            V p=polar(tau*i/72,286.f+68.f*random(i),21.f+random(i+9)*36.f);
            if(dot(p,front)>-20)continue;
            float k=.18f+.21f*random(i*4);
            glow(p,19.f,sun*(.41f*k));glow(p,3.35f,sun*(2.7f*k));
        }
    }
