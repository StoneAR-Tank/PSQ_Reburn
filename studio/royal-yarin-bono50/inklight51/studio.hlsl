// Linear-light character against a painted twilight terrace. All distances in actor units.
cbuffer Scene : register(b0) {
    float4 eye,look,right,up;            // xyz basis, w projection sx,sy in right/up
    float4 stage;                        // xy origin, z steps flag, w time
    float4 spot[4];                      // ball / heel for each shoe
    float4 ambience,ritual,flags;                     // night, lane, grid, inspection
    float4 morph;                        // raw clock, sole-based height, body range, sole Z
    float4 inkFrame; // running seconds, satiety, accent, transformation envelope
};
cbuffer Bones : register(b1) {float4 P[381];float4 N[381];};
cbuffer Fabric : register(b2) {uint kind;float3 reserved;};
Texture2D coat : register(t0);
Texture2D shade : register(t1);
SamplerState material : register(s0);
SamplerState soft : register(s1);
struct Vertex{
    float4 a:BLENDWEIGHT0;
    float4 b:BLENDWEIGHT1;
    float4 c:BLENDWEIGHT2;
    float4 d:BLENDWEIGHT3;
    uint4 j:BLENDINDICES0;
    float3 n:NORMAL;
    float2 uv:TEXCOORD0;
    float cut:TEXCOORD1;
    float4 delta:TEXCOORD2;
    float3 normalDelta:TEXCOORD3;
    float3 hi7:TEXCOORD4;
    float3 hi7n:TEXCOORD5;
    float3 loB:TEXCOORD6;
    float3 loBn:TEXCOORD7;
    float3 lo8:TEXCOORD8;
    float3 lo8n:TEXCOORD9;
    float3 lo7:TEXCOORD10;
    float3 lo7n:TEXCOORD11;
};
struct Fragment{
    float4 clipPos:SV_POSITION;
    float3 pos:POSITION0;
    float3 n:NORMAL;
    float2 uv:TEXCOORD0;
    float cut:TEXCOORD1;
};
float3 bone(float4 v,uint j){
    j*=3;
    return float3(dot(P[j],v),dot(P[j+1],v),dot(P[j+2],v));
}
float3 normal3(float3 v,uint j){
    j*=3;
    return float3(dot(N[j].xyz,v),dot(N[j+1].xyz,v),dot(N[j+2].xyz,v));
}
float4 project(float3 p){
    float3 rel=p-eye.xyz;
    float z=dot(look.xyz,rel);
    return float4(dot(right.xyz,rel)*right.w,dot(up.xyz,rel)*up.w,z-1.5,z);
}
float2 projectLight(float3 p){
    return (p.xy+float2(.56,-.35)*(p.z+8.16)-float2(24,-18))/136.;
}
float progress(float u,float delay){
    // The same smooth monotonic window on body, gauntlets and cloth, with only
    // 0.042 phases of propagation from the waist to either end of the figure.
    u=saturate(u+delay*4*u*(1-u));
    float t=min(u,1-u);
    float f=t*t*t*(10.+t*(-15.+6.*t));
    return (u>.5?1-f:f)*morph.z;
}
float3 scaleFigure(float3 p){
    return float3(p.xy*morph.y,morph.w+(p.z-morph.w)*morph.y);
}
float3 deform(Vertex v,float3 d){
    return v.a.w*normal3(d,v.j.x)+v.b.w*normal3(d,v.j.y)+v.c.w*normal3(d,v.j.z)+v.d.w*normal3(d,v.j.w);
}
Fragment mannequin(Vertex v){
    Fragment o;
    // Six BodySlide endpoints use the same bind space, triangle order and
    // bone influences. Interpolate the two weights before blending presets.
    float fbody=progress(morph.x,ambience.y>.5?0:v.delta.w);
    float w=ambience.x;
    float3 hi=flags.y>.5?v.hi7:v.delta.xyz;
    float3 hn=flags.y>.5?v.hi7n:v.normalDelta;
    float3 lo=flags.y>.5?v.lo7:v.lo8;
    float3 ln=flags.y>.5?v.lo7n:v.lo8n;
    float3 target=v.loB*(1.-w);
    float3 source=lerp(lo,hi,w);
    float3 delta=lerp(source,target,fbody);
    float3 normals=lerp(lerp(ln,hn,w),v.loBn*(1.-w),fbody);
    o.pos=bone(v.a,v.j.x)+bone(v.b,v.j.y)+bone(v.c,v.j.z)+bone(v.d,v.j.w);
    o.pos+=deform(v,delta);
    float3 n0=v.n+normals;
    o.n=deform(v,n0*rsqrt(max(1.e-10,dot(n0,n0))));
    float t=ritual.x;

    if(kind==11 && reserved.y>.5){
        float h=stage.w-.6;
        float side=sign(v.a.x);
        float3 q=v.a.xyz-float3(side*4,-9,90);
        float span=abs(q.x)/147;
        float local=h-.26*span;
        float spread=smoothstep(4.64,5.24,local)*(1.-smoothstep(7.49,8.24,h+.19*span));
        float fold=(1-spread);
        float flick=sin(4.7*local)*.038+.148*exp(-pow(abs((local-5.23)/.24),2));
        float ang=-.43*fold+flick;
        float2 xz=float2(abs(q.x),q.z);
        q.x=side*(xz.x*cos(ang)-xz.y*sin(ang));
        q.z=xz.x*sin(ang)+xz.y*cos(ang);
        q.y-=abs(q.x)*fold*.62;
        q.x*=1-.31*fold;
        q*=1-.31*fold;
        q.z+=span*4*sin(6*local-2*span);
        float3 pointPos=bone(float4(q+float3(side*4,-10,100),1),116);
        o.pos=pointPos;
        if(v.cut>4){
            float r=frac(v.cut*.618034);
            float age=h-(4.75+.75*span+.34*r);
            if(h>7.3)age=h-(7.42+.56*(1-span)+.14*r);
            float amp=smoothstep(0,.06,age)*(1-smoothstep(.09,.68,age));
            float size=amp*(.48+2.4*pow(r,4));
            o.pos+=float3(side*age*16,7,age*(43*r-28)+sin(v.cut*91)*11)+size*((v.uv.x*2-1)*right.xyz+(v.uv.y*2-1)*up.xyz);
        }
    }
    if(kind==14||kind==15){
        float h=v.cut;
        float f=saturate((78-h)/46.);
        float angle=(v.uv.x-.5)*6.28318;
        float wave=sin(t*4.+v.uv.x*18.)+sin(v.uv.x*51.-t*2.7);
        float3 hip=bone(float4(0,0,0,1),4);
        float3 knee=(bone(float4(0,0,0,1),7)+bone(float4(0,0,0,1),10))*.5;
        float radial=cos(angle*16.+v.uv.y*v.uv.y*.8)*(.31+f*1.89)+.26*sin(angle*32.-1.6*f);
        float x=9.73+5.38*smoothstep(67.,84.,166.-h)+12*f+radial;
        float y=8.27+3.48*smoothstep(0.,13.,83.-h)+16.*f+radial;
        float2 center=lerp(hip.xy,knee.xy,smoothstep(.11,.97,f));
        center.y-=1.16+2.03*smoothstep(0.,14.,83.-h)+f*1.48;
        float3 base=float3(center.x+sin(angle)*x,center.y+cos(angle)*y,hip.z+h-68.91);
        float3 waist=bone(float4(0,0,0,1),25)+float3(sin(angle)*8.26,5.1+cos(angle)*6.47,1.51);
        o.pos=lerp(base+float3(.54*wave,-.55+.45*wave,.9*wave)*f,waist,smoothstep(75.,83.,h));
        o.n=normalize(float3(sin(angle+.31*cos(16.*angle)),cos(angle+.31*cos(16.*angle)),.32));
    }
    if(kind==17){
        float3 center=bone(float4(0,0,0,1),5);
        float f=saturate((-o.pos.y+center.y-12)/44.);
        float motion=smoothstep(2.69,2.95,t);
        float3 d=o.pos-center;
        float a=.52*sin(t*2.35-2.1*f)+.26+.44*motion;
        float3 tip=float3(sin(a)*abs(d.y),-cos(a)*abs(d.y),d.z+4.9*sin(3.1*t+f*2.1));
        o.pos=center+lerp(d,tip,f*motion);
    }
    if(kind==5){
        float strand=saturate((v.uv.y-.3)*1.25)*smoothstep(.23,.86,t)*(1.-smoothstep(5.04,5.6,t));
        o.pos.x+=.15*strand*sin(3.7*t+v.uv.x*4.);
    }

    o.pos=scaleFigure(o.pos);
    o.uv=v.uv;o.cut=v.cut;
    o.clipPos=project(o.pos);
    if(kind>=50){
        float gate=inkFrame.w;
        float lift=.06+gate*(kind==50?4.6:kind==54?.06:2.45);
        o.clipPos.z-=1.5*lift/max(1.,o.clipPos.w-lift);
    }
    return o;
}
Fragment silhouette(Vertex v){
    Fragment o=mannequin(v);o.clipPos=float4(projectLight(o.pos),.5,1);return o;
}
// Rose Coronation | additions to the studio's skinned and shadow material paths.
float3 film(float3 c);
float pulse(float p,float x,float wide){
    float u=(x-p)/wide;return exp2(-u*u*2);
}
float surfaceNoise(float3 p){
    p*=.56;
    return .4*sin(1.86*p.x+1.1*p.y+sin(.53*p.z))+.44*sin(1.72*p.y+.93*p.z)+.16*sin(p.x*5.34+4.124*p.y-.5*p.z);
}
float dissolveAt(float3 p){
    return p.z + 3.9*surfaceNoise(p)+1.63*sin(p.x*1.8-p.z*1.49+p.y*3.1)-lerp(-18.,163.,saturate((ritual.x-.563)/.644));
}
float2 cue(){
    if(kind==20)return float2(2.31,4.57);
    if(kind==21)return float2(2.46,4.70);
    if(kind==22)return float2(2.69,4.43);
    if(kind==23)return float2(3.50,4.30);
    uint k=uint(reserved.x+.5);
    if(k==11)return float2(1.8,4.84);
    if(k==12)return float2(2.18,4.98);
    if(k==1)return float2(2.31,4.57);
    if(k>=6 && k<=9)return float2(2.46,4.7);
    if(k==19||k==21)return float2(2.69,4.43);
    return float2(3.50,4.30);
}
float emergence(float3 p,float z){
    float2 beat=cue();
    float noise=surfaceNoise(p);
    float offset=kind==8||kind==7||kind==12? (reserved.x>5.5 ? saturate((z-64)/41.) : saturate((61-z)/56.)) :
          kind==11?saturate(abs(p.x)/26.):kind==9?saturate(abs(z-90)/20):kind==6?saturate((z-124)/8):saturate((85-z)/27);
    return ritual.x-max(beat.x,flags.w)+.015-.095*offset+.032*noise;
}
void costumeClip(Fragment f){
 if(kind==11){
   float u=abs(f.pos.x)/(reserved.y>.5?154:39);
   clip(min(stage.w-2.83-.9*u,9.32-stage.w-.48*u)+.045*surfaceNoise(f.pos));
   return;
 }
 if(ambience.y>.5){
    if(kind==16||((kind<=5||kind==10)&&reserved.x!=5.))return;
    discard;
 }
 float t=ritual.x;bool live=ritual.w>.5;bool old=live&&t<1.24;
 bool royal=kind>=20;bool extra=kind==6||kind==11||kind==17;
 bool transition=live&&t>.59&&(t<max(3.55,flags.w+.05)||((uint)flags.x&32)==0);
 // A single unbroken body remains in both the lighting and shadow passes.
 if(kind==18)discard;
 if(kind==16){if(!transition)discard;return;}
 if(reserved.x==5. && transition)discard;
 if(kind<=5||kind==10)return;
 if(extra){if(old)discard;}
 else if(royal!=old)discard;
 if(!old){
    uint bit=royal?(kind==20?4:kind==21?8:kind==22?16:32):kind==6?1:kind==11?2:kind==9&&reserved.x<2?4:kind==17?16:reserved.x>=6?8:32;
    if(((uint)flags.x&bit)==0)discard;
 }
 if(!live)return;
 if(old)clip(dissolveAt(f.pos));else clip(emergence(f.pos,f.cut));
}
float3 velvet(float2 uv,float3 n,float diffLight,float backlight){
    float x=uv.x*16,y=uv.y;
    float fol=sin(x*6.283+uv.y*.8);
    float center=abs(frac(x+.5)-.5);
    float3 textile=lerp(float3(.041,.049,.128),float3(.175,.21,.31),saturate(.29+.29*fol+.08*sin(x*35.+y)+.45*diffLight));
    float braid=.915+.034*cos(x*6.283);
    float l=1-smoothstep(.004,.012,abs(y-braid));
    l+=1-smoothstep(.0045,.01,abs(y-.968));
    l+=1-smoothstep(.009,.026,abs(center-.26-.09*cos(y*19.)));
    l+=1-smoothstep(.002,.008,abs(y-.074));
    l+=1-smoothstep(.04,.08,abs(center*1.2+abs(y-.80)*3.-.19));
    float gold=saturate(l);
    return lerp(textile+float3(.165,.113,.119)*backlight,float3(.54,.31,.13)*(.36+saturate(diffLight)+.14*fol),gold);
}
float3 robe(Fragment f,float3 col,float3 n,float facing,float a,float c){
    float t=ritual.x;float3 p=f.pos;
    float edge=smoothstep(.26,.93,1.-facing);
    float glint=saturate(dot(n,normalize(float3(-.45,.76,.86))));
    bool old=t<1.24;
    bool veil=kind==18||kind==1&&reserved.x<6.||kind==16;
    bool intact=ritual.w<.5;
    float gap=dissolveAt(p);
    float2 timing=cue();
    if(kind==14)col=velvet(f.uv,n,a,saturate(c));
    if(kind==17)col=lerp(float3(.026,.005,.039),float3(.63,.027,.095),pow(glint,2.)*.52+edge*.48);
    if(kind==22){col=col*float3(.16,.055,.15);} if(kind>=20){col=col*1.28+float3(.29,.23,.19)*pow(saturate(glint),12.)+.077*edge;}
    if(kind==15){
        float hem=1-smoothstep(.004,.022,min(abs(f.uv.y-.932),abs(f.uv.y-.16)));
        float gold=1-smoothstep(.004,.018,abs(f.uv.y-.813-.043*cos(f.uv.x*44)));
        col=lerp(float3(.056,.005,.023),float3(.29,.012,.061),saturate(.35+a*.31+c*.29+.09*cos(101*f.uv.x)));
        col+=hem*float3(.72,.14,.15)+gold*float3(.43,.22,.08);
    }
    if(veil){
        // Reflect the passing seal without replacing skin with emission.
        if(!intact)col+=float3(.085,.018,.033)*pulse(ritual.y,p.z,11.)*ritual.z*(.42+edge);
        return film(col);
    }
    if(intact)return film(col);
    float energy=ritual.z;
    
    if(kind==2||kind==3||kind==4||kind==5||kind==10||kind==1&&!veil){
        float under=smoothstep(.20,.67,t)*(1.-smoothstep(4.72,5.3,t));
        col+=float3(.28,.023,.061)*(.3+edge)*(.27+under)*energy*(pulse(ritual.y,p.z,31.)+.72*under);
        return film(col);
    }
    float spark=saturate(2.-abs(gap)*.7);
    float rising=smoothstep(.66,.934,t+.067*edge);
    float reveal=smoothstep(-.021,.071,t-timing.y+.033*surfaceNoise(p)+.001*(93.-f.cut));
    float light=old?rising:1.-reveal;
    float3 tint=lerp(float3(.839,.587,.714),float3(1.,.976,.992),.35*glint+.65*saturate(.57*a+.43));
    float edgeFactor=pow(saturate(1.-facing),1.68);
    float3 pink=lerp(float3(1.28,.61,.84),float3(1.49,.176,.43),edge);
    float3 cloth=lerp(tint,pink,saturate(edgeFactor*1.94));
    cloth*=.86+.14*saturate(.21+.50*glint+.4*dot(col,float3(.53,.29,.18)));
    if(kind==11)cloth*=.83+.17*saturate(dot(col,float3(.78,.72,.32)));
    cloth*=.84+.16*energy;
    float em=old?spark*smoothstep(.46,.61,t):pulse(timing.y,t,.062)+.67*pulse(0,emergence(p,f.cut),.042);
    return lerp(film(col),cloth,light)+energy*(em*float3(.49,.195,.125)+edge*float3(.23,.012,.05)*light);
}

float4 sampleAlbedo(Fragment f){
    costumeClip(f);
    float4 t=coat.Sample(material,f.uv);
    if(kind==5){clip(f.cut);clip(t.a-.185);}
    if(kind==4||kind==7)clip(t.a-.235);
    return t;
}
float4 paper(Fragment f):SV_TARGET{
    float4 p=sampleAlbedo(f);return float4(1,1,1,p.a);
}
float3 film(float3 c){
    // Warm highlights, soft roll-off. Render target accepts display values.
    return pow(saturate(c*(1.12+.42*c)/(1.+.81*c)),1./2.2);
}
float4 portrait(Fragment f):SV_TARGET{
    if(kind>=50){
        float h=stage.w-.6;
        float2 uv=f.uv;
        bool core=kind==50;
        bool arms=kind==51&&uv.y<.63&&abs(uv.x-.5)>.061;
        float farPart=kind==51?abs(uv.y-.54):.39;
        float start=core?-.25:arms?.27:.79+.81*farPart;
        float close=core?9.76:arms?9.36:8.91-farPart;
        float visible=smoothstep(start,start+.22,h)*(1-smoothstep(close-.23,close,h));
        float4 dye=coat.Sample(material,uv); float mask=dye.a;
        clip(visible*mask-.013);
        clip(dot(normalize(f.n),normalize(eye.xyz-f.pos))+.04);
        // Both signals follow skin UVs. Preserve RGB of authored marks, including dark strokes.
        float3 pigment=pow(saturate(dye.rgb),1./2.2);
        float y=dot(pigment,float3(.28,.58,.14));
        float phase=inkFrame.x*2.14+uv.y*12.8+abs(uv.x-.5)*4.5;
        float sweep=pow(saturate(.5+.5*cos(phase+.47*sin(phase*.71))),5);
        float breath=.5+.5*sin(inkFrame.x*2.7);
        float glint=.5+.5*cos(uv.y*69+uv.x*28-inkFrame.x*4.);
        float daily=inkFrame.y*(.04+.085*breath+sweep*(.21+.19*glint));
        float3 reflected=pigment*(.86+.17*abs(dot(normalize(f.n),normalize(eye.xyz-f.pos))));
        float3 quiet=reflected+daily*(.38*pigment+float3(.86,.142,.49)*(.67+.29*y))*(1-.79*reflected);
        float3 aura=float3(1.29,.105,.52)*(.87+.10*breath+.13*sweep)
                   +float3(.32,.19,.29)*inkFrame.z;
        float3 color=lerp(quiet,.42*pigment+aura,inkFrame.w);
        return float4(color,visible*saturate(mask*lerp(1.08,1.76,inkFrame.w)));
    }
    float4 tex=sampleAlbedo(f);
    float3 v=normalize(eye.xyz-f.pos);
    if(kind==11){
        float h=stage.w-.6;
        float u=saturate(abs(f.pos.x)/(reserved.y>.5?151:40));
        float2 uv=saturate(f.uv);
        float d=abs(uv.x*2-1);
        float3 n=normalize(cross(ddx(f.pos),ddy(f.pos))+float3(.00001,0,0));
        float gloss=pow(abs(dot(n,normalize(v+float3(.41,.56,.72)))),12.);
        float rib=exp(-d*32);
        float rim=smoothstep(.85,1.,d);
        float wave=pulse(4.69+.84*u,h,.145)+pulse(7.44+.69*(1-u),h,.095);
        float edge=pulse(2.3+.9*u,h,.122)+pulse(8.62-.48*u,h,.133);
        float flare=wave+edge*.55;
        float3 ink=float3(.034,.023,.061)+float3(.22,.145,.33)*gloss;
        if(reserved.y<.5){
          ink=tex.rgb*1.45+float3(.085,.018,.06)+gloss*.22;
          rim=pow(saturate(1-abs(dot(n,v))),2);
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
        return float4(ink+float3(1,.093,.358)*(.112*rim+flare*(.37+rim*1.66+rib)+.33*edge)+float3(3,1.75,2.25)*(flare*(sparks+rim*.62+rib*.5)+wave*wave*.115),1);
    }
    float3 n=normalize(f.n+float3(.00001,0,0));
    if(dot(n,v)<0)n=-n;
    bool flesh=kind==1||kind==2||kind==18||kind==16;
    bool silk=kind==8||kind==9||kind==12;
    float3 sun=normalize(float3(-.51,.72,.94));
    float3 key=normalize(-look.xyz*.79-right.xyz*.58+float3(0,0,.72));
    float3 rim=normalize(look.xyz*.68+right.xyz*.83+float3(0,0,.29));
    float3 fill=normalize(right.xyz*.96-look.xyz*.16+float3(0,0,.45));
    float a=dot(n,key),b=dot(n,sun),c=dot(n,rim),d=dot(n,fill),facing=abs(dot(n,v));
    float3 albedo=tex.rgb;
    if(flesh)albedo*=float3(1.86,1.88,1.91);
    if(kind==2)albedo*=float3(1.06,1.08,1.08);
    if(kind==4)albedo*=float3(1.48,1.51,1.66);
    if(kind==5)albedo*=float3(1.56,1.82,2.09);
    if(kind==6)albedo*=1.67;
    if(kind==11)albedo*=float3(1.61,1.11,1.27);
    if(silk)albedo*=1.37;
    float3 ambient=lerp(float3(.31,.24,.34),float3(.52,.51,.72),saturate(.5+.5*n.z));
    float3 diff=ambient+float3(.86,.78,.74)*saturate(.85*a+.15)
      +float3(.76,.53,.37)*saturate(b)+float3(.26,.33,.53)*saturate(d)+float3(.84,.45,.28)*saturate(c);
    float spec=flesh?.039:kind==5?.11:silk?.24:.14;
    float shine=flesh?36:silk?60:28;
    if(kind==3){diff+=.78;spec=.48;shine=180;}
    float3 gloss=float3(1,.92,.87)*pow(saturate(dot(n,normalize(key+v))),shine)
              +float3(1,.78,.65)*pow(saturate(dot(n,normalize(sun+v))),.86*shine)
              +float3(.55,.65,1)*pow(saturate(dot(n,normalize(fill+v))),shine*.63);
    float3 border=pow(saturate(1.-facing),3.14)*
        (float3(1,.65,.46)*saturate(c+.08)+float3(.51,.59,1)*saturate(-dot(n,right.xyz)));
    float3 col=albedo*diff+spec*gloss+border*(flesh?.22:kind==5?.32:.16);
    if(kind==11)col+=float3(.057,.001,.011)*saturate(-c);
    if(silk)col+=float3(.009,.008,.014)*(.6+.4*n.z);
    if(kind==5)col+=.04*pow(saturate(n.z+.4),2);
    float3 clay=flesh?float3(.46,.418,.486):kind==5?float3(.57,.51,.47):kind==11?float3(.265,.169,.199):float3(.115,.129,.162);
    col=lerp(col,clay*diff+gloss*.05+border*.28,ambience.w);
    float opacity=1;
    if(kind==5)opacity=saturate((tex.a-.11)*2.2);
    if(kind==7||kind==4)opacity=saturate(tex.a*1.45);
    return float4(robe(f,col,n,facing,a,c),opacity);
}
struct Sheet {float4 pos:SV_POSITION;float2 plane:TEXCOORD0;};
Sheet background(uint index:SV_VertexID){
    Sheet o;float2 uv=float2((index<<1)&2,index&2);
    o.plane=uv*2-1;o.pos=float4(o.plane,.999999,1);return o;
}
float hash(float2 p){
    float3 p3=frac(p.xyx*float3(.1031,.1030,.0973));
    p3+=dot(p3,p3.yzx+33.33);
    return frac((p3.x+p3.y)*p3.z);
}
float dune(float v){
    float z=floor(v);float w=frac(v);
    return lerp(hash(float2(z,2.31)),hash(float2(z+1,2.31)),w*w*(3-2*w));
}
float3 horizon(float3 d,float2 uv){
    float h=d.z;
    float sun=length(d-normalize(float3(-.137,-.989,.026)));
    float3 sky=lerp(float3(.983,.772,.624),float3(.261,.224,.361),saturate((h+.07)*3.61));
    sky+=float3(.125,.125,.151)*exp(-8.*sun);
    sky+=float3(.11,.099,.063)*(1.-smoothstep(.0265,.0274,sun));
    float2 box=(d.xz+float2(2,1)+d.y*.5)*145.;
    float flicker=hash(floor(box));
    sky+=step(.984,flicker)*(.5+.38*sin(1.23*stage.w+flicker*1907))*saturate(h*8)*(.5-smoothstep(.0,.14,length(frac(box)-.5))*.5);
    float az=d.x*1.7+d.y*.83;
    [unroll]for(int j=0;j<4;j++){
        float u=az*(3.2+.74*j)+17.12*j;
        float ridge=.024-.026*j+.052*(dune(u)-.5)+.028*(dune(u*3.25)-.5)+.011*(dune(u*9.15)-.5)+.003*(dune(u*33.18)-.5);
        float3 tint=lerp(float3(.832,.678,.655),float3(.367,.326,.476),j*.32);
        tint+=float3(.18,.105,.084)*exp(-6.*sun);
        sky=lerp(sky,tint,1-smoothstep(ridge-.001,ridge+.001,h));
    }
    return sky;
}
float stripe(float x,float period,float size,float dx){
    float d=abs(frac(x/period+.5)-.5)*period;
    return (1.-smoothstep(size*.5-.55*dx,size*.5+.55*dx,d))*saturate(size/dx);
}
float penumbra(float3 p){
    float2 uv=.5+projectLight(p)*float2(.5,-.5);
    if(any(uv<.01)||any(uv>.99))return 0;
    float s=0;
    [unroll]for(int i=-1;i<=1;i++)[unroll]for(int j=-1;j<=1;j++){
        s+=shade.SampleLevel(soft,uv+float2(i,j)*.0028,0).r;
    }
    return s/9.;
}
float3 terrace(float3 p,float3 ray,float k,bool vertical,float2 dx,float3 distant){
    float2 v=p.xy+stage.xy;
    if(vertical)v.y=p.z;
    float2 cell=floor(v/39.);
    float tone=hash(cell);
    float3 base=lerp(float3(.356,.324,.434),float3(.435,.394,.504),.74+.18*tone);
    base+=float3(.012,.010,.012)*sin(v.y*.027+v.x*.021);
    base+=float3(.018,.015,.023)*(tone-.5);
    base+=float3(.095,.062,.068)*exp(-abs(v.x)*.011);
    float gr=ambience.z;
    float tiles=max(stripe(v.x,39,.29,dx.x),stripe(v.y,39,.29,dx.y));
    base-=.096*tiles*gr;
    float dashed=stripe(v.y,9.75,.46,dx.y);
    float inset=abs(v.x)-52.;
    float rail=max(stripe(inset,312,.47,dx.x),stripe(inset-2.65,312,.19,dx.x));
    rail=max(rail,(1.-smoothstep(.82,1.33,abs(inset-1.32)))*dashed);
    float boss=abs(inset-1.32)+abs(frac(v.y/156.+.5)-.5)*156.;
    rail=max(rail,1.-smoothstep(2.25,2.25+dx.x,boss));
    float3 gold=float3(.99,.766,.573);
    base=lerp(base,gold,.72*rail*gr);
    if(vertical)base*=.63;
    else if(v.y>=-2&&v.y<=288&&v.x>=-196){
        float pitch=v.x>196?24.:36.;
        base=lerp(base,gold,.86*stripe(v.y+1.3,pitch,.66,dx.y));
        base*=.86+.14*smoothstep(0,5,abs(frac(v.y/pitch+.5)-.5)*pitch);
    }
    float ring=length(v-float2(0,821));
    if(ring<205){
        float a=atan2(v.x,v.y-821);
        float mark=max(stripe(ring,96,1,dx.x),stripe(ring,92,.6,dx.y));
        mark=max(mark,(1.-smoothstep(.3,1.5,abs(ring-88-59*cos(a*8)))));
        base=lerp(base,gold,mark*.65);
    }
    base*=1-.17*exp(-abs(abs(v.x)-488)*.015);
    float d=length(p.xy);
    float pool=0;
    [unroll]for(int i=0;i<4;i++){
        float3 q=p-spot[i].xyz;
        float att=exp(-max(-q.z,0.)*.24-abs(q.z)*.21);
        pool+=att*(.29*exp(-dot(q.xy,q.xy)*.135)+.23*exp(-dot(q.xy,q.xy)*.009));
    }
    float dist=length(p.xy-eye.xy);
    float sh=penumbra(p);
    base*=1.-.32*sh-saturate(pool)*.71-.14*exp(-d*d*.00041);
    float haze=smoothstep(520.,2200.,dist);
    return lerp(base,distant,haze);
}
float noiseAt(float2 uv){
    float2 i=floor(uv),p=frac(uv);p=p*p*(3.-2.*p);
    return lerp(lerp(hash(i),hash(i+float2(1,0)),p.x),lerp(hash(i+float2(0,1)),hash(i+1.),p.x),p.y);
}
float air(float2 uv){
    return .55*noiseAt(uv)+.275*noiseAt(uv*2.31+2.13)+.12*noiseAt(uv*5.+13.73)+.055*noiseAt(uv*12.1+23.86);
}
float3 night(float3 c,float3 ray){
    float radius=length(ray-normalize(float3(-.299,-.950,.111)));
    float h=ray.z;
    float2 sky=float2(atan2(ray.y,ray.x),h);
    float f=air(sky*float2(9.4,35.)+float2(stage.w*.034,1.3));
    float vapor=air(sky*float2(5.8,13.)+float2(.8,.14)+f*.36);
    float mist=.44*pow(saturate(f+.6*vapor-.24),2.);
    float horizon=exp2(-max(h,0.)*18.);
    float3 veil=lerp(float3(.044,.061,.142),float3(.292,.157,.244),horizon);
    veil+=float3(.47,.315,.542)*mist;
    veil+=float3(.315,.157,.156)*exp2(-10.7*radius)+.28*float3(.46,.248,.214)*exp2(-46.*abs(radius-.033));
    float disk=1.-smoothstep(.031,.032,radius);
    float carved=1.-smoothstep(.0300,.0310,length(ray-normalize(float3(-.285,-.955,.118))));
    veil=lerp(veil,float3(1.,.733,.697)*(.95-.43*mist)*(.8+f*.33),disk);
    veil=lerp(veil,float3(.096,.055,.111)+.086*mist,carved*disk);
    float2 tiles=sky*153;
    float stars=step(.981,hash(floor(tiles)))*exp2(-82.*dot(frac(tiles)-.5,frac(tiles)-.5));
    veil+=stars*(1.-mist)*.85;
    float apparent=smoothstep(.026,.05,h);
    return lerp(c*float3(.162,.173,.314)+float3(.011,.018,.042)+vapor*.052,veil,apparent);
}
float3 nightStone(float3 c,float3 p,float dist){
    float3 s=c*float3(.297,.29,.393)+float3(.007,.009,.019);
    float nearGround=length(p.xy);
    float t=ritual.x;
    float weight=ritual.z*ritual.w*smoothstep(.1,.86,t)*(1-smoothstep(5.,5.71,t));
    float r=max(1.,nearGround);
    float a=atan2(p.y,p.x);
    float2 uv=p.xy*.029;
    float stone=air(uv*.69);
    float chips=noiseAt(uv*13.+stone);
    float veins=abs(.51-air(uv*2.1+stone))+.26*abs(chips-.55);
    float gloss=smoothstep(.047,.018,veins);
    float variance=.864+.065*chips+.56*(stone-.47)+.074*gloss;
    float floor=smoothstep(-6.,-8.1,p.z)*(1.-smoothstep(320.,570.,r));
    s*=variance;
    if(floor>.002){
        float w=max(.3,.64*fwidth(r));
        float rings=abs(r-81.5);
        float lines=1.-smoothstep(.21,.29+w,min(abs(rings-5.),abs(rings-6.68)));
        float panel=abs(frac(a*3.81972+.5)-.5)*r*.2618;
        lines+=.54*(1.-smoothstep(.23,.48+w,panel))*smoothstep(85.,90.,r);
        lines+=.69*(1.-smoothstep(.18,.19+w,abs(r-81.5-3.36*cos(a*24))));
        lines+=.62*(1.-smoothstep(.18,.19+w,abs(r-81.5+3.36*cos(a*24))));
        float band=1.-smoothstep(5.,5.+w,rings);
        s=lerp(s,float3(.041,.025,.066),band*.66);
        s+=floor*float3(.212,.121,.072)*lines*(.87+.28*chips+.32*weight);
        float darkRing=abs(frac(r/39.-.35)-.5)*39.;
        s*=1-.21*(1.-smoothstep(.11,.54+w,darkRing));
        float2 xy=normalize(eye.xy);
        float reflection=abs(dot(p.xy,xy.yx*float2(-1,1)))+7.*(air(p.xy*.27)-.36);
        float shot=max(dot(p.xy,xy),0.);
        s+=float3(.29,.038,.079)*weight*exp2(-.061*abs(reflection-40)-.009*shot)*(.43+.6*chips);
        s+=float3(.094,.087,.168)*exp2(-.014*r)*(.64+chips*.76);
    }
    s+=float3(.09,.016,.058)*weight*exp2(-nearGround*.015);
    s+=float3(.36,.035,.123)*weight*exp2(-.040*abs(ritual.y-p.z))*exp2(-.018*abs(nearGround-52));
    return s;
}

struct Back{float4 col:SV_TARGET;float depth:SV_DEPTH;};
Back painted(Sheet s){
    if(ambience.y>.5){
        // Neutral proof stage. Keep live silhouette coverage in the alpha
        // channel; there is no card, shadow or particle behind the actor.
        float2 p=s.plane;
        float fall=exp2(-dot(p*p,float2(2.3,1.8)));
        float3 sky=lerp(float3(.054,.043,.09),float3(.105,.071,.117),p.y*.5+.5);
        sky+=float3(.116,.068,.113)*fall;
        float2 axis=abs(p-float2(0,-.694))*float2(1,12.);
        sky+=float3(.08,.043,.075)*exp2(-dot(axis,axis)*4.);
        float edge=smoothstep(.715,.985,abs(p.x));
        float stepEdge=1.-smoothstep(.001,.004,abs(frac(p.y*6.+.5)-.5)/6.);
        sky+=float3(.091,.049,.083)*edge*stepEdge*(1.-smoothstep(.72,1.,abs(p.y)));
        Back o;o.col=float4(sky,0);o.depth=.99999;return o;
    }
    float3 ray=look.xyz+s.plane.x/right.w*right.xyz+s.plane.y/up.w*up.xyz;
    float3 dir=normalize(ray);
    float3 farColor=horizon(dir,s.plane);
    Back o;o.col=float4(night(farColor,dir),1);o.depth=.99999;return o;
}
struct Tile{float4 clipPos:SV_POSITION;float3 p:POSITION;float3 n:NORMAL;float3 c:COLOR;float mat:TEXCOORD0;float3 pivot:TEXCOORD1;};
Tile patio(float3 p:POSITION,float3 n:NORMAL,float3 c:COLOR,float mat:TEXCOORD0,float3 pivot:TEXCOORD1){
    Tile t;t.p=p-float3(stage.xy,0);t.clipPos=project(t.p);t.pivot=pivot;t.c=c;t.n=n;t.mat=mat;return t;
}
float4 masonry(Tile t):SV_TARGET{
    float3 ray=t.p-eye.xyz;
    float dist=length(ray);
    float2 delta=max(float2(.024,.024),fwidth(t.p.xy));
    float3 haze=float3(.842,.677,.692);
    if(t.mat>.5&&t.mat<2.5)
        return float4(nightStone(terrace(t.p,ray,dist,t.mat>1.5,delta,haze),t.p,dist),1);
    float2 towards=normalize(eye.xy);
    float2 at=t.pivot.z>.5?t.pivot.xy-stage.xy:t.p.xy;
    float behind=dot(at,towards);
    if(behind>9&&behind<length(eye.xy)+60&&abs(dot(at,towards.yx*float2(1,-1)))<65+behind*.075)discard;
    float3 col=t.c*(.85+.32*dot(t.n,normalize(float3(.42,-.65,.69))));
    if(t.mat>2.5&&t.mat<3.5)col=t.c;
    col=lerp(col,haze,.85*smoothstep(455,3270,dist));
    if(t.mat>3.5){
        float3 farSky=night(horizon(normalize(ray),0),normalize(ray));
        col=lerp(col,farSky,.34+.4*smoothstep(2400,4500,dist));
    }
    if(t.mat>3.5) return float4(.36*col+.019*noiseAt(t.p.xz*.11),1);
    if(t.mat>2.5) return float4(float3(1.77,.88,.35)*(.93+.08*cos(stage.w*9.11)),1);
    return float4(nightStone(col,t.p,dist),1);
}


// Premultiplied pigments, incandescent core and physically separated falloff.
struct Dust{float4 pos:SV_POSITION;float4 colour:COLOR;float3 uv:TEXCOORD0;};
Dust mote(float3 pointWS:POSITION,float4 tone:COLOR,float3 uv:TEXCOORD0){
    float blend=(1.-smoothstep(78.,123.,length(pointWS.xy)));
    float3 contact=scaleFigure(pointWS);
    contact.z=lerp(pointWS.z,contact.z,smoothstep(0.,50.,pointWS.z));
    Dust o;o.pos=project(lerp(pointWS,contact,blend));o.colour=tone;o.uv=uv;return o;
}
float4 fire(Dust i):SV_TARGET{
    float2 u=i.uv.xy;float k=i.uv.z;
    if(k>5.5){
        float band=floor(u.y*16.);
        float3 inks[8]={float3(1,.125,.34),float3(1,.48,.61),float3(.98,.59,.28),float3(1,.93,.87),float3(.57,.07,.34),float3(.95,.26,.47),float3(.98,.78,.66),float3(.96,.52,.78)};
        float d=2.*abs(u.x-.5);
        float alpha=band<8.?exp(-3.56*d*d)*saturate((1.-d)*11.):.18*exp(-5*d*d)+.68*exp(-65*d*d);
        return float4(i.colour.rgb*alpha*lerp(inks[(uint)band&7u],1.,.1*exp(-15*d*d)),0);
    }
    float r=dot(u,u);
    float weight=1;
    if(k<.5){
        float a=abs(u.y);
        weight=saturate(1-a)*.20+.80*exp2(-u.y*u.y*10.);
    }else if(k<1.5){
        weight=saturate(1.-sqrt(r))*exp2(-r*3.);
    }else if(k<2.5){
        float l=abs(u.x+.31*(1.-u.y*u.y));
        float d=l*l*(1.+.53*u.y)+u.y*u.y;
        weight=(1.-smoothstep(.72,.96,d))*(.57+.44*u.x+.43*d);
    }else if(k<3.5){
        float2 h=abs(u);
        weight=saturate(1-r)*(exp2(-1450*h.x*h.y)+.26*exp2(-6*r));
    }else if(k<4.5){
        weight=saturate(1.-abs(u.y))*.74+.26;
    }
    return i.colour*weight;
}
Texture2D resolved : register(t2);
Texture2D glowA : register(t3);
Texture2D glowB : register(t4);
float2 screen(Sheet s){return s.plane*float2(.5,-.5)+.5;}
float3 extractGlow(float2 uv){
    float3 c=resolved.SampleLevel(soft,uv,0).rgb;
    float b=dot(c,float3(.55,.32,.13));
    return c*smoothstep(.70,1.18,b)*min(b,1.4);
}
float4 bright(Sheet s):SV_TARGET{
    float2 uv=screen(s);float2 d=float2(ddx(uv.x),ddy(uv.y))*.24;
    return float4(.25*(extractGlow(uv+d)+extractGlow(uv-d)+extractGlow(uv+float2(d.x,-d.y))+extractGlow(uv+float2(-d.x,d.y))),1);
}
float3 buildGlow(float2 uv,float2 d){
    float3 c=0;float wt=0;
    [unroll]for(int k=-7;k<=7;k++){
        float w=exp2(-.074*k*k);
        c+=w*glowA.SampleLevel(soft,uv+d*k,0).rgb;wt+=w;
    }
    return c/wt;
}
float4 blurX(Sheet s):SV_TARGET{
    float2 uv=screen(s);return float4(buildGlow(uv,float2(1.1*ddx(uv.x),0)),1);
}
float4 blurY(Sheet s):SV_TARGET{
    float2 uv=screen(s);return float4(buildGlow(uv,float2(0,1.1*ddy(uv.y))),1);
}
float4 finish(Sheet s):SV_TARGET{
    float2 uv=screen(s);
    float3 c=resolved.SampleLevel(soft,uv,0).rgb;
    float3 glow=glowA.SampleLevel(soft,uv,0).rgb+.72*glowB.SampleLevel(soft,uv,0).rgb;
    float3 halo=float3(1,.41,.62)*glow.rrr*.32+.41*glow;
    c+=halo*ritual.z*.76;
    if(ambience.y<.5)c*=1.-.117*dot(s.plane,s.plane);
    if(ambience.y>1.5){
        // The moving panel references the exact original silhouette at left.
        // Use real viewport widths even when the window isn't divisible by 3.
        uint w,h;resolved.GetDimensions(w,h);
        float a=float(w/3),b=float((2*w)/3);
        if(s.pos.x>a+4. && s.pos.x<b-4.){
            float2 q=float2((s.pos.x-a-.5*(b-a)+.5*a)/w,uv.y);
            float2 d=max(1.,float(h)/945.)/float2(w,h);
            float2 dx=float2(d.x,0),dy=float2(0,d.y);
            float2 g=float2(resolved.SampleLevel(soft,q+dx,0).a-resolved.SampleLevel(soft,q-dx,0).a,
                            resolved.SampleLevel(soft,q+dy,0).a-resolved.SampleLevel(soft,q-dy,0).a);
            float2 h2=float2(resolved.SampleLevel(soft,uv+dx,0).a-resolved.SampleLevel(soft,uv-dx,0).a,
                             resolved.SampleLevel(soft,uv+dy,0).a-resolved.SampleLevel(soft,uv-dy,0).a);
            float dash=smoothstep(.21,.58,frac((q.y+.31*q.x)*82.));
            float diff=abs(resolved.SampleLevel(soft,q,0).a-resolved.SampleLevel(soft,uv,0).a);
            float stroke=saturate(length(g))*(1.-saturate(length(h2)))*dash*smoothstep(.035,.46,diff);
            c=lerp(c,float3(1.14,.44,.64),stroke*smoothstep(.025,.19,ambience.z));
        }
    }
    float3 hi=max(c-.814,0.);
    c=min(c,.814)+hi/(1.+hi*4.94);
    c=c*1.014-.008;
    float grain=frac(52.982*frac(dot(s.pos.xy,float2(.06711056,.00583715))));
    return float4(saturate(c+(grain-.5)*.007),1.);
}





