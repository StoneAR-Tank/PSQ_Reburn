from pathlib import Path
def replace(file,a,b):
 p=Path(file);s=p.read_text();assert a in s,a;p.write_text(s.replace(a,b))
replace('maps.py',".getchannel('A')",".convert('RGBA')")
replace('maps.py',"c=Image.new('RGBA',a.size,'white');c.putalpha(a);c.save","a.save")
replace('ritual_render.hpp','if(style)wings();','''wchar_t food[16]{};
        if(GetEnvironmentVariableW(L"INK_SATIETY",food,16)) ink.satiety=.01f*_wtoi(food);
        if(style)wings();''')
replace('studio.hlsl','shared RGB and cloth projection envelope','running seconds, satiety, accent, transformation envelope')
replace('studio.hlsl','float mask=coat.Sample(material,uv).a;','float4 dye=coat.Sample(material,uv); float mask=dye.a;')
replace('studio.hlsl','return float4(inkFrame.rgb,visible*saturate(mask*1.76));','''// Both signals follow skin UVs. Preserve RGB of authored marks, including dark strokes.
        float3 pigment=pow(saturate(dye.rgb),1./2.2);
        float y=dot(pigment,float3(.28,.58,.14));
        float phase=inkFrame.x*2.14+uv.y*12.8+abs(uv.x-.5)*4.5;
        float sweep=pow(saturate(.5+.5*cos(phase+.47*sin(phase*.71))),5);
        float breath=.5+.5*sin(inkFrame.x*2.7);
        float glint=.5+.5*cos(uv.y*69+uv.x*28-inkFrame.x*4.);
        float daily=inkFrame.y*(.035+.064*breath+sweep*(.13+.09*glint));
        float3 reflected=pigment*(.86+.17*abs(dot(normalize(f.n),normalize(eye.xyz-f.pos))));
        float3 quiet=reflected+daily*(.57* pigment+float3(.50,.055,.24)*(.49+y));
        float3 aura=float3(1.25,.145,.55)*(.87+.10*breath+.13*sweep)
                   +float3(.69,.54,.57)*inkFrame.z;
        float3 color=lerp(quiet,.42*pigment+aura,inkFrame.w);
        return float4(color,visible*saturate(mask*lerp(1.08,1.76,inkFrame.w)));''')
replace('validation.inc','720*ratio','960*ratio')
replace('validation.inc','m.cursor=double(j)/(60.*ratio);','''double wall=double(j)/(60.*ratio);
            g.ink.seconds=float(wall);
            m.cursor=wall<6.8?wall:wall<12?6.8+(wall-6.8)*1.2/5.2:wall-4;''')
replace('main.cpp','smooth(5.46f,6.29f,time)-smooth(7.04f,7.96f,time)','smooth(5.46f,6.25f,time)-smooth(7.24f,7.96f,time)')
replace('main.cpp','framing.zoom+=.75f*focus;', '''float close=smooth(6.24f,6.62f,time)-smooth(6.93f,7.32f,time);
            framing.zoom+=(.75f+1.44f*close)*focus;
            framing.pan-=24*close;''')
replace('draw.py','j*720','j*960')
replace('draw.py','range(720)','range(960)')
replace('draw.py','WING=str(i)','WING=str(i),INK_SATIETY=str([100,50,15][j])')
replace('sound.py',' out.append(x)',''' k=int(sr*7.48)
 tail=x[k:].copy()
 hold=np.zeros((sr*4,2))
 hold[:sr//3]=tail[:sr//3]*np.linspace(1,0,sr//3)[:,None]
 tail[:sr//3]*=np.linspace(0,1,sr//3)[:,None]
 t=np.arange(len(hold))/sr
 for ch in range(2):
  hold[:,ch]+=.012*np.sin(np.pi*t/4)**2*(np.sin(2*np.pi*(110+ch*.34)*t)+.48*np.sin(2*np.pi*165*t))*(.62+.36*np.cos(2.7*(t+7.48)))
 out.append(np.vstack([x[:k],hold,tail]))''')
for a,b in [('2160','2880'),('3870','2890'),('4050','3050')]:replace('encode.py',a,b)
for a,b in [('2160','2880'),('2159LL','2879LL'),('36*48000','48*48000')]:replace('decode.cpp',a,b)
