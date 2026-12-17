from pathlib import Path
import json, re, struct,sys
w=Path(__file__).resolve().parent
sys.path[:0]=[str(w.parent/'psq-panel-resolutions/layout'),str(w.parent/'psq-panel48')]
from build import BASE,ff,unpack,pack,records,tag
from panel_font import make_font
inputs=w.parent/'spell-jewels040/variants'
native=Path.home()/'Documents/Codex/psq04-build/source/native'
languages=['sc','en','ja','tw']
labels=[
 ['关闭菜单','Close','閉じる','關閉'],
 ['法术学习','Spell Learning','呪文習得','法術學習'],
 ['吸收龙魂','Absorb Souls','ドラゴンソウル吸収','吸收龍魂'],
 ['吸取龙魂','Absorb Souls','ドラゴンソウル吸収','吸取龍魂'],
 ['累计强化','Total upgrades','累計強化','累計強化'],
 ['消耗魅魔能量','Energy cost','消費エネルギー','消耗魅魔能量'],
 ['强化后剩余','Energy after upgrade','強化後の残量','強化後剩餘'],
 ['尚缺能量','Energy needed','不足エネルギー','尚缺能量'],
 ['确认强化','Confirm','強化する','確認強化'],
 ['能量不足','Insufficient energy','エネルギー不足','能量不足'],
 ['取消','Cancel','キャンセル','取消'],
 ['强化生命上限','Increase max health','最大体力を強化','強化生命上限'],
 ['强化法力上限','Increase max magicka','最大マジカを強化','強化法力上限'],
 ['强化耐力上限','Increase max stamina','最大スタミナを強化','強化耐力上限'],
 ['强化负重上限','Increase carry weight','所持重量を強化','強化負重上限'],
 ['强化天赋点','Gain a perk point','パークポイントを獲得','強化天賦點'],
 ['方向键选择　Enter 确认　Q / E 切换标签　Esc 返回','Arrows: select   Enter: confirm   Q / E: tabs   Esc: back','矢印：選択　Enter：決定　Q / E：タブ　Esc：戻る','方向鍵選擇　Enter 確認　Q / E 切換標籤　Esc 返回'],
 ['方向键选择　A 确认　LB / RB 切换标签　B 返回','D-pad: select   A: confirm   LB / RB: tabs   B: back','方向キー：選択　A：決定　LB / RB：タブ　B：戻る','方向鍵選擇　A 確認　LB / RB 切換標籤　B 返回'],
]
js=lambda x:json.dumps(x,ensure_ascii=False)
def var(name,text):
    push=b'\0'+name.encode()+b'\0\0'+text.encode()+b'\0'
    return b'\x96'+struct.pack('<H',len(push))+push+b'\x1d'
codes=set(range(32,127))|set(map(ord,'…'))
for movie in inputs.rglob('2560x1600/interface/*.swf'):
    codes.update(map(int,re.findall(rb'g([0-9]{2,5})\x00',unpack(movie.read_bytes()))))
for p in [*native.glob('Panel*.inc'),*native.glob('Transform*04.inc'),native/'Panel46.h',native/'TransformView47.inc']:
    codes.update(map(ord,p.read_text('utf8')))
codes.update(map(ord,js(labels)))
font,chars=make_font(codes)
chars=''.join(map(chr,chars))
init='var cellsBuilt=0;var cellsKept=0;var uxGlyph={};\nfor(var gi=0;gi<uxChars.length;gi++)uxGlyph["_"+uxChars.charCodeAt(gi)]=1;\nvar uxIndex=uxLang=="en"?1:uxLang=="ja"?2:uxLang=="tw"?3:0;\nif(labels==undefined)labels={};\n'
for row in labels:init+='labels["_"+'+js(row[0])+']='+js(row)+'[uxIndex];\n'
init+='var uxClose=labels["_"+'+js(labels[0][0])+'];var uxKeys=labels["_"+'+js(labels[-2][0])+'];var uxPad=labels["_"+'+js(labels[-1][0])+'];\n'
src=init+(w/'renderer.as').read_text('utf-8-sig')+(w/'widgets.as').read_text('utf-8-sig').replace('uxChars.indexOf(str.charAt(i))<0','uxGlyph["_"+str.charCodeAt(i)]!=1')
p=w/'as/scripts/frame_1/DoAction.as';p.parent.mkdir(parents=True,exist_ok=True);p.write_text(src,'utf8')
ff('-importScript',BASE/'test/aux.swf',w/'renderer.swf',w/'as')
action,=[v for _,k,v in records(unpack((w/'renderer.swf').read_bytes())) if k==12]
defs={2,6,7,10,11,14,20,21,22,32,33,34,35,36,37,39,46,48,60,75,83,84,87,90,91}
files=list(inputs.rglob('*.swf'));assert len(files)==16
for p in files:
    rel=p.relative_to(inputs);lang=rel.parts[2] if rel.parts[1]=='91-Languages' else 'sc'
    size=p.parents[1].name
    stage,scale={'1920x1080':(1.5,24/25.5),'2560x1440':(2,31/34),'3840x2160':(3,48/51),'2560x1600':(1,1)}[size]
    old=p.read_bytes();raw=unpack(old);tags=list(records(raw))
    # Use the authored stage width even when an install size uses a scaled base stage.
    n=raw[0]>>3;rect=''.join(format(b,'08b') for b in raw[:12]);stage=int(rect[5+n:5+2*n],2)/20/1280
    fid=max(int.from_bytes(v[:2],'little') for _,k,v in tags if k in defs)+1
    insert=next(o for o,k,v in tags if k==12);frame,=[o for o,k,v in tags if k==1]
    config=var('uxStage',str(stage))+var('uxFontScale',str(scale))+var('uxChars',chars)+var('uxLang',lang)+b'\0'
    raw=raw[:insert]+tag(48,struct.pack('<H',fid)+font)+raw[insert:frame]+tag(12,config)+tag(12,action)+raw[frame:]
    out=w/'variants'/rel;out.parent.mkdir(parents=True,exist_ok=True);out.write_bytes(pack(old[3],raw))
    if True:
        auxscript=w/'test/scripts/frame_1/DoAction.as'
        if not (w/'test.swf').exists():
            auxscript.parent.mkdir(parents=True,exist_ok=True)
            auxscript.write_text((BASE/'test/scripts/frame_1/DoAction.as').read_text('utf-8-sig')+'\nfunction stats(){return cellsBuilt+"|"+cellsKept+"|"+liquidGoal+"|"+liquidValue+"|"+meters[1].ink._width;} api.addCallback("stats",_root,stats);','utf8')
            ff('-importScript',BASE/'test/aux.swf',w/'test.swf',w/'test')
        aux,=[v for _,k,v in records(unpack((w/'test.swf').read_bytes())) if k==12]
        f=next(o for o,k,v in records(raw) if k==1)
        (w/(lang+({'3840x2160':'-4k','2560x1600':'','2560x1440':'-1440','1920x1080':'-1080'}[size])+'-fixture.swf')).write_bytes(pack(old[3],raw[:f]+tag(12,aux)+raw[f:]))
print('Built 16 panel movies.',len(chars),'embedded glyphs')
