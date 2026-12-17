        atmosphere();
        if(false){
            const float fade=smooth(-.60f,-.48f,t)*(1.f-smooth(.05f,.34f,t));
            for(int sign:{-1,1}){
                V p=socket(3,sign)+V{1.7f*sign,2.1f,.7f};
                float amplitude=scale*fade;
                glow(p,8.f,rose*(amplitude*.36f));
                glyph(3,p,sign,.17f*sign*sinf(t*3.2f),.92f*amplitude,3.51f);
                for(int j=0;j<6;j++){
                    float q=sign*(float(j)*tau/6+t);
                    glimmer(p+right*(5.4f*cosf(q))+up*(3.9f*sinf(q)),1.27f,gold*(.67f*amplitude),q);
                }
            }
        }
        if(t<1.74f)scatter();
        float forming=smooth(1.17f,1.60f,t),land=smooth(3.87f,4.35f,t);
        float appear=smooth(1.20f,1.49f,t)*(1-smooth(5.04f,5.62f,t));
        if(appear>.001f){
            float size=forming*(1+.062f*pulse(t,1.56f,.135f)+.20f*land);
            coronet(t,level(t),appear*(1-.50f*land),size,1-land,1-land);
        }
        for(int k=0;k<6;k++)if(selected&(1u<<k))for(int sign:{-1,1}){
            weave(k,sign);shed(k,sign);
        }
        if(t>3.8f&&t<4.42f){
            float q=rate(t,3.8f,4.42f);float w=sinf(q*pi);
            for(int i=0;i<192;i++){
                float r=24+79*q;
                V a=polar(i*tau/192,r,-7.69f),b=polar((i+1)*tau/192,r,-7.69f);
                line(a,b,1.35f,rose*(w*scale*.68f));
            }
        }

