cbuffer Palette : register(b0){float4 m[348];}
cbuffer State : register(b1){
    float4 v0,v1,v2; // FX instance basis rows
    float4 light; // mode, alpha, fill, edge
    float4 look;  // sin yaw, cos yaw, t, sweep
    float4 cfg;   // bound, Z, cutout, projection
};
Texture2D<float4> tex : register(t0);
Texture2D<float4> transfer : register(t1);
Texture2D<float4> glow : register(t2);
SamplerState wrapTex : register(s0);
SamplerState capped : register(s1);
struct VS{float3 p:POSITION;float3 n:NORMAL;float2 uv:TEXCOORD;float4 i:BLENDINDICES;float4 w:BLENDWEIGHT;};
struct Out{float4 p:SV_Position;float3 n:NORMAL;float2 uv:TEXCOORD;float3 xyz:TEXCOORD1;};
float3 trans(float3 v){return float3(look.y*v.x-look.x*v.y,look.x*v.x+look.y*v.y,v.z);}
Out actor(VS a){
    Out o;float3 p=0,n=0;
    if(light.x>.5){
        float4 q=float4(a.p,1);
        p=float3(dot(v0,q),dot(v1,q),dot(v2,q));n=a.n;
    }else{
        [unroll] for(int j=0;j<4;j++){
            int i=(int)a.i[j]*3;
            float4 q=float4(a.p,1);
            p+=a.w[j]*float3(dot(m[i],q),dot(m[i+1],q),dot(m[i+2],q));
            n+=a.w[j]*float3(dot(m[i].xyz,a.n),dot(m[i+1].xyz,a.n),dot(m[i+2].xyz,a.n));
        }
    }
    float3 v=trans(p);
    float dz=v.z-77, y=.989*dz-.148*v.y, z=.989*v.y+.148*dz;
    o.p=float4(-v.x/117.,y/105.3,.49-z/450.,1);
    o.n=trans(n);o.xyz=p;o.uv=a.uv;
    return o;
}
float4 surface(Out i):SV_Target{
    float4 val=tex.Sample(wrapTex,i.uv);
    if(light.x>.5){
        float3 s=val.rgb;
        return float4(s*s*2.9,val.a*light.y*.87);
    }
    if(cfg.z>.5)clip(val.a-.375);
    float3 n=normalize(i.n);
    if(dot(n,float3(0,.989,.148))<0)n=-n;
    float nd=saturate(dot(n,normalize(float3(.53,.68,.68))));
    float3 v=normalize(float3(0,.99,.15));
    float rim=pow(saturate(1-dot(v,n)),1.6);
    float spec=pow(saturate(dot(n,normalize(v+float3(.38,.63,.78)))),26.);
    float3 texel=pow(abs(val.rgb),1.7);
    float3 base=texel*(.64+1.45*nd)+float3(.018,.012,.025)+.078*nd
       +float3(.91,.59,.63)*spec*.39+rim*float3(.41,.23,.29);
    float3 porcelain=float3(1.5,1.22,1.34);
    float q=(i.xyz.z-cfg.y)/max(1,cfg.x);
    float3 c=transfer.Sample(capped,float2(.5,.5+q*.48+look.w)).rgb;
    if(cfg.w>0)porcelain*=pow(abs(c),2.15);
    float3 hot=porcelain*(.7+.64*nd)+float3(.41,.13,.072)*spec;
    float3 edge=rim*light.w*float3(2.65,.032,.37);
    float3 lit=lerp(base,hot,saturate(light.z))+edge;
    return float4(lit,light.y);
}
struct UV{float4 pos:SV_Position;float2 uv:TEXCOORD;};
UV screen(uint i:SV_VertexID){
    UV o;float2 a=float2((i<<1)&2,i&2);o.pos=float4(a*float2(2,-2)+float2(-1,1),0,1);o.uv=a;return o;
}
float noise(float2 uv){
    float3 p=frac(float3(uv.xyx)*.1031);
    p+=dot(p,p.yzx+33.33);
    return frac((p.x+p.y)*p.z);
}
float4 sky(UV s):SV_Target{
    float2 p=s.uv-.5;
    float3 bg=float3(.007,.004,.014)+float3(.069,.018,.054)*exp(-4.*dot(p,p));
    bg+=exp(-28.*dot(p-float2(-.08,-.23),p-float2(-.08,-.23)))*float3(.049,.017,.014);
    float oval=length((p-float2(0,.398))*float2(1,5.8));
    bg+=float3(.56,.12,.20)*exp(-18.*oval*oval)*.15;
    bg+=float3(.37,.10,.13)*(.072*exp(-130.*abs(oval-.279))+.048*exp(-120.*abs(oval-.301)));
    [unroll]for(int a=0;a<3;a++){
        float2 uv=(p+float2(.085*a,.008*look.z+.004*float(a)*look.z))*(13+10*a);
        float h=noise(floor(uv));
        float glint=smoothstep(.89,.996,h)*(1.+sin(h*326.+look.z*1.3))*.5;
        float2 st=frac(uv)-float2(.15+.63*frac(h*176.),.19+.62*frac(h*72.2));
        bg+=float3(.72,.29,.18)*glint*exp(-dot(st,st)*1658.);
    }
    return float4(bg,1.);
}
float4 blur(UV s):SV_Target{
    float2 stepDir=light.xy;
    float3 sum=0;float w=0;
    [unroll]for(int i=-10;i<=10;++i){
        float a=exp(-.027*i*i);
        float3 sample0=tex.SampleLevel(capped,s.uv+stepDir*i,0).rgb;
        if(light.z==0)sample0=max(sample0-.32,0);
        sum+=a*sample0;w+=a;
    }
    return float4(sum/w,1);
}
float4 finishFrame(UV s):SV_Target{
    float3 bloom=glow.SampleLevel(capped,s.uv,0).rgb;
    float3 c=tex.SampleLevel(capped,s.uv,0).rgb+bloom*float3(.64,.32,.47);
    c=c*(1.-.7*dot(s.uv-.5,s.uv-.5));
    c=1.-exp(-1.50*c);
    c=pow(saturate(c),.55)+(noise(s.pos.xy)-.5)*.007;
    return float4(c,1.);
}
