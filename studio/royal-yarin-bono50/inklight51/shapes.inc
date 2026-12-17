    inline static const V petal{1.f,.127f,.315f}, ivory{1.f,.759f,.565f},sun{1.f,.521f,.175f},gold{.96f,.583f,.335f},rose{1.f,.312f,.494f},pearl{1.f,.862f,.941f},violet{.496f,.155f,.489f};
    static float random(int i){
        u32 m=u32(i)*0xB5297A4Du+0x68e31da4u;m^=m>>9;m*=0x1b56c4e9u;m^=m>>13;
        return float(m&0x00ffffffu)/16777216.f;
    }
    static float rate(float x,float a,float b){return sat((x-a)/(b-a));}
    static float pulse(float x,float p,float d){float u=(x-p)/d;return expf(-1.61f*u*u);}
    static V polar(float a,float radius,float z){return {cosf(a)*radius,sinf(a)*radius,z};}
    static V bezier(V a,V b,V c,V d,float u){float v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);}
    void quad(V a,V b,V c,V d,V col,float opacity=0,float mode=5){
        F4 cc{col,opacity};
        Vertex p{a,cc,{-1,-1,mode}},q{b,cc,{1,-1,mode}},r{c,cc,{1,1,mode}},s{d,cc,{-1,1,mode}};
        lines.insert(lines.end(),{p,q,r,p,r,s});
    }
    void line(V a,V b,float width,V colour,float alpha=0,float end=1.f){
        V dir=b-a;float f=len(dir);if(f<.0001f||width<=.001f)return;
        float amount=min(1.f,width/.31f);
        colour=colour*(.47f+.54f*amount);
        width=max(.305f,width);
        V e=unit(cross(dir,unit(cam-a)))*width;
        V lip=dir*(min(.24f,.235f*width/f));
        a-=lip;b+=lip;
        quad(a-e,b-e*end,b+e*end,a+e,colour,alpha,0);
    }
    void arc(V a,V b,V c,V d,float w,V color,int n=12,float alpha=0){
        V last=a;for(int i=1;i<=n;i++){V p=bezier(a,b,c,d,float(i)/n);line(last,p,w,color,alpha);last=p;}
    }
    void mote(V p,V r,V v,V c,float type=1,float alpha=0){quad(p-r-v,p+r-v,p+r+v,p-r+v,c,alpha,type);}
    void glow(V p,float size,V c){mote(p,right*size,up*size,c);}
    void glimmer(V p,float r,V color,float spin=0){
        V a=right*cosf(spin)+up*sinf(spin),b=up*cosf(spin)-right*sinf(spin);
        mote(p,a*r,b*(r*1.6f),color,3);
        glow(p,r*.55f,color*.72f);
    }
    void fallingPetal(V z,float dir,float angle,float size,float gain){
        V u=right*cosf(dir)+up*sinf(dir),v=up*cosf(dir)-right*sinf(dir);
        float turn=cosf(angle);
        V r=u*(size*(.15f+.62f*abs(turn)));
        v=v*size;
        mote(z,r,v,mix(petal,ivory,.28f+.26f*turn)*gain,2,sat(.67f*gain));
        if(turn>0)line(z-r*.2f-v*.72f,z+v*.68f,size*.09f,ivory*(gain*.34f));
    }
    V at(int joint,float x=0,float y=0,float z=0)const{return pose->abs[joint].p+V{x,y,z};}
    V socket(int k,int s)const{
        switch(k){
        case 0:return at(36,5.44f*s,3.45f,7.8f);
        case 1:return at(25,6.5f*s,-6.f,5.f);
        case 2:return at(26,5.32f*s,12.8f,1.8f);
        case 3:return at(s<0?38:39,1.15f*s,1,-.7f);
        case 4:return at(5,11.5f*s,1.4f,7.8f);
        default:return mix(at(s<0?8:11),at(s<0?7:10),.43f)+V{1.64f*s,1.66f,0};
        }
    }
    float behind(V p)const{
        float face=smooth(119,135,p.z)*(1-smooth(147,165,p.z));
        float toward=smooth(-18,27,dot(V{p.x,p.y,0},front));
        float center=1-smooth(8,25,abs(dot(p,right)));
        return 1-(.40f+.51f*face*center)*toward;
    }
