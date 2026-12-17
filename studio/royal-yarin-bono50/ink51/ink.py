from pathlib import Path
def edit(name,src,dst):
 p=Path(name);s=p.read_text('utf8');assert src in s;p.write_text(s.replace(src,dst),'utf8')
edit('studio.rc','1 VERSIONINFO',''.join(f'{230+i} RCDATA "ink{i}.png"\n' for i in range(5))+'1 VERSIONINFO')
edit('ritual_render.hpp','palette=buffer','''        for(int i=0;i<5;i++){
            Reader r(230+i);
            views.push_back(texture(r.p,UINT(r.size())));
            Draw d=draws[array<int,5>{0,0,10,18,16}[i]];
            Material m{u32(50+i),{0,0,0}};
            d.info=buffer(sizeof(m),D3D11_BIND_CONSTANT_BUFFER,&m);
            d.tex=views.back().Get();
            draws.push_back(d);
        }
        palette=buffer''')
edit('ritual_render.hpp','if(&d==&draws[20])continue;', 'if(&d==&draws[20] || (cast && &d>=&draws[draws.size()-5]))continue;')
edit('studio.hlsl','o.clipPos=project(o.pos);return o;','''o.clipPos=project(o.pos);
    if(kind>=50){
        float h=stage.w-.6;
        float gate=max(1-smoothstep(1.02,1.43,h),smoothstep(4.82,5.24,h)*(1-smoothstep(6.36,6.88,h))+smoothstep(7.36,7.66,h)*(1-smoothstep(9.45,9.89,h)));
        float lift=.06+gate*(kind==50?4.6:kind==54?.06:2.45);
        o.clipPos.z-=1.5*lift/max(1.,o.clipPos.w-lift);
    }
    return o;''')
edit('studio.hlsl','    float4 tex=sampleAlbedo(f);','''    if(kind>=50){
        float h=stage.w-.6;
        float2 uv=f.uv;
        bool core=kind==50;
        bool arms=kind==51&&uv.y<.63&&abs(uv.x-.5)>.061;
        float farPart=kind==51?abs(uv.y-.54):.39;
        float start=core?-.25:arms?.27:.79+.81*farPart;
        float close=core?9.76:arms?9.36:8.91-farPart;
        float visible=smoothstep(start,start+.22,h)*(1-smoothstep(close-.23,close,h));
        float mask=coat.Sample(material,uv).a;
        clip(visible*mask-.013);
        clip(dot(normalize(f.n),normalize(eye.xyz-f.pos))+.04);
        float triad=pulse(.51,h,.119)+pulse(5.91,h,.157)+pulse(9.06,h,.122);
        float surge=core||arms?triad:pulse(start+.21,h,.186)+pulse(6.17+farPart*.39,h,.155)+pulse(8.27+farPart*.5,h,.21);
        float light=core?1.34*pulse(.06,h,.237):0;
        light+=surge*2.55+.62*pulse(start+.17,h,.136)+.19*(1.+cos(5*h))*.45;
        float3 pigment=lerp(float3(.27,.004,.076),float3(.65,.014,.17),core?1:.18);
        float3 col=pigment+light*float3(1.23,.054,.44)+max(light-1.1,0)*float3(.44,.76,.51);
        return float4(col,visible*saturate(mask*1.76));
    }
    float4 tex=sampleAlbedo(f);''')
edit('main.cpp','gpu->frame(bank,stage,framing,grid);','''
        float closeUp=1-smooth(.63f,1.68f,time);
        framing.az=mix(framing.az,90.f,closeUp);
        framing.zoom=mix(framing.zoom,2.60f,closeUp);
        framing.pan=mix(framing.pan,-32.f+19*smooth(.01f,.75f,time),closeUp);
        if(gpu->style){
            float focus=smooth(5.46f,6.29f,time)-smooth(7.04f,7.96f,time);
            framing.zoom+=.75f*focus;
            framing.az=mix(framing.az,87.f,focus);
            framing.pan-=10*focus;
        }
        gpu->frame(bank,stage,framing,grid);''')
edit('sound.py',' x[:960]', ''' for tick,loud in [(.44,.11),(1.11,.14),(1.76,.075),(6.51,.123),(9.66,.094)]:
  sweep(tick,.66,169,54,loud,0)
  for side in [-1,1]:
   air(tick-.071,.223,1780,.012,side*.68,2)
   for k,f in enumerate([587,880,1174]):
    sweep(tick+.022*k,.61,1.006*f,f,.014/(1+k),side*.57)
 x[:960]''')

