"""Build the local study from live PSQ and WeiLong records without loading either mod."""
from pathlib import Path
import re,sys,ast,json,struct,zlib,hashlib
W=Path(__file__).resolve().parent
WORK=next(p for p in W.parents if p.name=='work')
N=WORK/'scarlet-live50/sexlab/native'
MOD=Path('MO2_ROOT/mods')
PSQ=MOD/'PSQ Reburn v0.48 - SexLab'
ESM=PSQ/'PSQ PlayerSuccubusQuest.esm'
ESP=MOD/'為龍之奥秘石 3BA/WeiLong.esp'
def read(name):return (N/name).read_text('utf-8-sig')
tree=ast.parse((WORK/'claude-ui05/live_chars.py').read_text('utf-8-sig'))
tree.body=[n for n in tree.body if isinstance(n,ast.FunctionDef) and n.name in ['records','fields']]
exec(compile(tree,'live_chars.py','exec'))
def collect(path):
    data=path.read_bytes()
    for k,form,body in records(data,0,len(data)):
        if k not in [b'ARMO',b'ALCH',b'SPEL',b'ARMA',b'MISC']:continue
        f=dict(fields(body))
        def txt(key):return f.get(key,b'').rstrip(b'\0').decode('utf8','replace')
        flags=f.get(b'BOD2',f.get(b'BODT',b'\0'*4))
        mask=int.from_bytes(flags[:4],'little')
        yield k.decode(),form&0xffffff,txt(b'EDID'),txt(b'FULL'),[i+30 for i in range(32) if mask>>i&1]
wl={i:(ed,name,s) for k,i,ed,name,s in collect(ESP) if k=='ARMO'}
psq=list(collect(ESM))
ss=re.findall(r'\{"(\w+)",(destruction|illusion|alteration|restoration),(\d+),(\d+),(\d+),(\d+),(\d+)\}',read('PanelSpellTree.h'))
if '--inspect' in sys.argv:
    for i,(ed,name,s) in wl.items():
        if any(x in s for x in [42,43,44,48]) or i in (0x87c,0x8d8):print(hex(i),name,ed,s)
    for k,i,ed,name,s in psq:
        if k=='ALCH' and (0xE1B<=i<=0xE1D or 0xE2F<=i<=0xE36 or 0xF18<=i<=0xF1F):print(hex(i),name)
        if k=='SPEL' and any(id.lower() in ed.lower() for id,*_ in ss):print(ed,name)
        if k=='ARMO' and ('horn' in ed.lower() or 'crown' in ed.lower()):print(ed,name,s)
    sys.exit()

def make():
    cosplay={'blindfold':[], 'earring':[]}
    for series,group,slot,pattern in [('Basics','blindfold',55,'aCPL_Blindfold'),('Pack Casual','earring',43,'aCPCasualEarring'),('Pack Gala','earring',43,'aCPGala.*Earring')]:
        filename='[Caenarvon] Cosplay '+series+'.esp'
        plugin,=[p for p in MOD.glob('*Cosplay*/*.esp') if p.name==filename]
        for k,i,ed,name,slots in collect(plugin):
            if k!='ARMO' or not re.match(pattern,ed):continue
            assert slots==[slot] and name
            label=name.replace('角色扮演','').replace('变装盛典耳环 ','').replace('变装盛典','').replace("'","")
            cosplay[group].append(dict(plugin=filename,form=i,slot=slot,label=series.split()[-1]+' · '+label))
    assert [len(group) for group in cosplay.values()]==[8,19]
    src=read('WeiLongData.inc')
    slots=list(map(int,re.search(r'slots\[\]=\{([^}]+)',src)[1].split(',')))
    groups=list(map(int,re.search(r'groups\[\]=\{([^}]+)',src)[1].split(',')))
    items=json.loads(re.search(r'items\[\]=(.+);',src)[1].replace('{','[').replace('}',']'))
    bundles=[[(name,[int(x,16) for x in ids.split(',')]) for name,ids in re.findall(r'\{"([^"]+)",\{([^}]+)\}\}',line)] for line in read('WeiLongBundles.inc').splitlines()[2:]]
    assert [len(a) for a in bundles]==[12,10,7,15,3]
    pieces={}
    for slot,g,ids in zip(slots,groups,items,strict=True):
        for i in ids:
            ed,name,mask=wl[i]
            assert mask==[slot] and i not in pieces and name
            short=re.sub(r'^為龍(的)?|（女）','',name).replace('比基尼 比基尼','比基尼').replace('套装 ',' · ').replace('比基尼 ',' · ').replace('诱惑面纱','面纱')
            pieces[i]=dict(name=short,slot=slot,group=g,mask=mask+([32] if i==0x87c else []))
    for g,batch in enumerate(bundles):
        for title,ids in batch:
            assert all(pieces[i]['group']==g for i in ids)
            combined=[x for i in ids for x in pieces[i]['mask']]
            assert len(set(combined))==len(combined)
    assert {i for batch in bundles for _,ids in batch for i in ids}==set(pieces)
    spells=[]
    byEd={ed.lower():name for k,i,ed,name,s in psq if k=='SPEL'}
    for ed,school,*vals in ss:
        name=byEd[('PSQSuccuRoseStorm' if ed=='RoseStorm' else ed).lower()]
        name=re.sub(r'^魅魔之[术術][:：]\s*','',name)
        spells.append([name,['destruction','illusion','alteration','restoration'].index(school),*map(int,vals)])
    assert len(spells)==34 and all(row[0] for row in spells)
    pots={i:name for k,i,ed,name,s in psq if k=='ALCH' and (0xE1B<=i<=0xE1D or 0xE2F<=i<=0xE36 or 0xF18<=i<=0xF1F)}
    assert len(pots)==19
    def storage(key):return json.loads((PSQ/'SKSE/Plugins/StorageUtilData/PSQ'/(key+'.json')).read_bytes())['stringList']
    eyes=storage('eyematerials')
    assert len(eyes['names'])==len(eyes['displaynames'])==69
    traits=storage('racialtraitsvanilla')
    horns=storage('hornoptions/peistylehorns')['names']
    menu=(WORK/'psq-apropos-optional-20261107/stage-source/playersuccubusmenu.psc').read_text('utf-8-sig')
    strings=dict(re.findall(r'\{"(\$[^"]+)","([^"]+)"\}',read('PanelStrings47.inc')))
    tattoos=[strings.get(key,key) for key in re.findall(r'Options\[\d+\] = "([^"]+)"',menu.split('Function GetSuccubusTattooNames()')[1].split('EndFunction')[0])]
    assert len(tattoos)==19 and tattoos[0]=='进化淫纹'
    boost=[float(v) for v in re.findall(r'([\d.]+)f',read('DrainPolicy.h').split(' kBoost{')[1].split('}')[0])]
    assert len(boost)==10
    masks={ed[11:]:s for k,i,ed,name,s in psq if k=='ARMO' and ed.lower().startswith('psqoutfit02')}
    assert masks['horns']==[44]
    obj=dict(cosplay=cosplay,groups=groups,slots=slots,items=items,pieces=pieces,bundles=bundles,spells=spells,potions=pots,eyeNames=eyes['displaynames'],eyeIds=eyes['names'],traits=list(zip(traits['name'],traits['race'])),wings=storage('awuwings')['names'],horns=horns,tattoos=tattoos,boost=boost,masks=masks)
    (W/'catalog.js').write_text('const catalog='+json.dumps(obj,ensure_ascii=False,separators=(',',':'))+';\n','utf8')
    print('records',len(pieces),'pieces',len(spells),'spells',len(eyes['names']),'eye materials',len(obj['wings']),'AWU')
if __name__=='__main__':make()

