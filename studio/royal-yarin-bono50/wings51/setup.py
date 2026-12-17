from pathlib import Path
def sub(file,a,b):
 p=Path(file);s=p.read_text('utf8');assert a in s,a;p.write_text(s.replace(a,b),'utf8')
sub('studio.rc','../../rose-morph-local50/motion.bin','motion.bin')
sub('ritual_render.hpp','    GPU(const Bank&','    #include "wings.inc"\n    GPU(const Bank&')
sub('ritual_render.hpp','for(auto& s:b.meshes){','wchar_t ws[8]{};GetEnvironmentVariableW(L"WING",ws,8);style=_wtoi(ws);for(auto& s:b.meshes){')
sub('ritual_render.hpp','draws.push_back(d);','if(s.kind==11&&style)d.n=0;draws.push_back(d);')
sub('ritual_render.hpp','palette=buffer','if(style)wings();palette=buffer')
sub('ritual_render.hpp','world.ticks/120.f','clock')
sub('main.cpp','gpu->frame(bank','''framing.az=76-23*smooth(0.f,2.6f,time)+44*smooth(2.6f,5.6f,time)+24*smooth(5.7f,7.9f,time)-46*smooth(8.1f,10.6f,time);
        framing.alt=4+5*smooth(.4f,3.f,time)-7*smooth(3.6f,5.4f,time);
        framing.zoom=.99f-.15f*smooth(.2f,2.f,time)-.06f*smooth(3.7f,4.7f,time)+.16f*smooth(5.5f,6.4f,time)-.134f*smooth(7.3f,8.1f,time)+.19f*smooth(9.1f,10.4f,time);
        framing.pan=12+10*smooth(.1f,2.f,time)-15*smooth(5.f,6.2f,time)+13*smooth(7.4f,8.f,time)-12*smooth(9.f,10.f,time);
        gpu->frame(bank''')
p=Path('studio.hlsl')
s=p.read_text();a=s.index('    if(kind==11){');b=s.index('    if(kind==14',a)
s=s[:a]+"""
    if(kind==11 && reserved.y>.5){
        float h=stage.w;
        float side=sign(v.a.x);
        float3 q=v.a.xyz-float3(side*4,-9,90);
        float span=abs(q.x)/147;
        float local=h-.26*span;
        float spread=smoothstep(4.16,4.95,local)*(1.-smoothstep(7.49,8.24,h+.19*span));
        float fold=(1-spread);
        float flick=sin(4.7*local)*.038+.148*exp(-pow(abs((local-4.93)/.24),2));
        float ang=-.83*fold+flick;
        float2 xz=float2(abs(q.x),q.z);
        q.x=side*(xz.x*cos(ang)-xz.y*sin(ang));
        q.z=xz.x*sin(ang)+xz.y*cos(ang);
        q.y-=abs(q.x)*fold*.62;
        q.x*=1-.52*fold;
        q*=1-.46*fold;
        q.z+=span*4*sin(6*local-2*span);
        float3 pointPos=bone(float4(q+float3(side*4,-9,90),1),116);
        o.pos=pointPos;
        if(v.cut>4){
            float r=frac(v.cut*.618034);
            float age=h-(4.34+.75*span+.34*r);
            if(h>7.3)age=h-(7.42+.56*(1-span)+.14*r);
            float amp=smoothstep(0,.06,age)*(1-smoothstep(.09,.68,age));
            float size=amp*(.48+2.4*pow(r,4));
            o.pos+=float3(side*age*16,7,age*(43*r-28)+sin(v.cut*91)*11)+size*((v.uv.x*2-1)*right.xyz+(v.uv.y*2-1)*up.xyz);
        }
    }
"""+s[b:]
p.write_text(s)
sub('studio.hlsl','void costumeClip(Fragment f){','''void costumeClip(Fragment f){
 if(kind==11){
   float u=abs(f.pos.x)/(reserved.y>.5?154:39);
   clip(min(stage.w-2.23-.9*u,8.72-stage.w-.48*u)+.045*surfaceNoise(f.pos));
   return;
 }''')
sub('studio.hlsl','float3 v=normalize(eye.xyz-f.pos);','''float3 v=normalize(eye.xyz-f.pos);
    if(kind==11){
        float h=stage.w;
        float u=saturate(abs(f.pos.x)/(reserved.y>.5?151:40));
        float2 uv=f.uv;
        float d=abs(uv.x*2-1);
        float3 n=normalize(cross(ddx(f.pos),ddy(f.pos)));
        float gloss=pow(abs(dot(n,normalize(v+float3(.41,.56,.72)))),12.);
        float rib=exp(-d*32);
        float rim=smoothstep(.85,1.,d);
        float wave=pulse(4.26+.84*u,h,.17)+pulse(7.44+.69*(1-u),h,.123);
        float edge=pulse(2.3+.9*u,h,.122)+pulse(8.62-.48*u,h,.133);
        float flare=wave+edge*.55;
        float3 ink=float3(.034,.023,.061)+float3(.22,.145,.33)*gloss;
        if(reserved.y<.5){
          ink=tex.rgb*1.45+float3(.085,.018,.06)+gloss*.22;
          rim=pow(1-abs(dot(n,v)),2);
          rib=.3*gloss;
        }else if(f.cut>4.){
          float2 xy=abs(uv*2-1);
          clip(.99-xy.x-xy.y);
          return float4(float3(5,1.25,2.8)*pow(1-xy.x-xy.y,2),1);
        }else if(f.cut<1){
          float barbs=.5+.5*sin(uv.y*254-d*29+3*sin(d*2));
          ink+=float3(.062,.041,.082)*(d*.45+barbs*.43+rib+f.cut);
          ink+=float3(.17,.016,.058)*pow(uv.y,5);
          rim*=.44;
        }else if(f.cut<2.5){
          float venation=sin(uv.x*65+5*sin(uv.y*7)+3*sin(uv.x*16));
          ink=float3(.067,.008,.045)+float3(.27,.018,.057)*(uv.y*uv.y+.3*pow(d,3)+.05*venation)+gloss*.1;
          rib=0;rim=pow(uv.y,19)+.42*pow(d,13);
        }else{ink+=float3(.11,.04,.057);rim=abs(dot(n,v));rib=.32;}
        float sparks=pow(saturate(sin(f.pos.x*1.35+f.pos.z*1.8+h*15)*sin(f.pos.z*1.92-h*4)),8);
        return float4(ink+float3(1,.093,.358)*(.112*rim+flare*(.52+rim*2+rib)+.33*edge)+float3(3,1.75,2.25)*(flare*(sparks+rim*.62+rib*.5)+wave*wave*.26),1);
    }''')
