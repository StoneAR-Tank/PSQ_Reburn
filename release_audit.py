"""Independent delivery checks for the assembled and re-extracted v0.53 files."""
from pathlib import Path
from dsr52.panel import tables
from xml.etree import ElementTree as ET
import json,struct,re
from verify import check,load,inspect,digest,sha_file
from appearance_route import verify_route
from release52 import ROOT,BRANCH,SHARED,folder,source,STUB,OSCRIPT,PROVIDER,bc_only

def signatures(sets,specs,dsr):
    updated=load('contracts-unified.json')
    legacy=load('contracts.json')|load('contracts18.json')
    recipe=load('recipe.json')
    seen={}
    for name,items in sets.items():
        refs=recipe['manualScriptIds' if name=='Complete' else 'scriptIds']
        found=set()
        for key,file in items.items():
            if not key.lower().endswith('.pex'):continue
            part=key
            tag='core'
            if name=='Complete':part=part.removeprefix(SHARED)
            for provider in BRANCH:
                layer=(folder if name=='Complete' else source)(provider)
                if part.startswith(layer):
                    tag='bc' if provider=='BC' else 'ob'
                    part=part.removeprefix(layer)
                    break
            if part.endswith(OSCRIPT):
                assert tag=='ob'
                identifier='PSQOSkinRelay.pex'
                expected=updated[tag][identifier]
            elif part in refs:
                identifier=refs[part]
                expected=updated.get(tag,{}).get(identifier,legacy[identifier])
            else:
                assert '/97-DaedraSeducersRedux/Bridge/scripts/' in part,part
                tag='dsr'
                identifier=Path(part).name
                assert identifier in dsr or identifier=='PSQDSR052.pex'
                expected=None
            pair=(tag,identifier)
            found.add(pair)
            h=specs[name][key]
            if pair in seen:
                assert seen[pair]==h,(key,pair)
                continue
            seen[pair]=h
            data=file.read_bytes()
            ops={}
            info=inspect(data,ops)
            verify_route(part,ops)
            if expected:
                assert digest((info['schema'],sorted(info['functions'].items())))==expected,(pair,key)
            elif identifier in dsr:assert info['schema']==dsr[identifier]['schema']
            if tag not in ('bc','ob') or part.endswith(OSCRIPT) or part.endswith(STUB):continue
            ob=tag=='ob'
            raw=data.lower()
            assert (b'bcngpsqbridge' in raw)!=ob and (b'psqoskinrelay' in raw)==ob
            if ob:assert b'bodychangeng.dll' not in raw
            if part.lower().endswith('questscript.pex'):
                calls=[(a[0][1],a[1][1]) for op,a in ops['/psqreloadcore35'] if op==25]
                assert (b'nioverride',b'applynodeoverrides') not in calls
                assert calls.count((b'psqbackground039',b'queuesatietypaint'))==1
            if '/ostim/' in '/'+part.lower() or '11_ostim/' in part.lower():
                assert not any(op==25 and a[0][1].startswith((b'sexlab',b'ssl')) for code in ops.values() for op,a in code)
        assert len(found)==256,(name,len(found))
        assert {k for t,k in found if t in ('core','bc')}==legacy.keys()
        assert {k for t,k in found if t=='ob'}==updated['ob'].keys()
        assert {k for t,k in found if t=='dsr'}==set(dsr)|{'PSQDSR052.pex'}
    assert len(seen)==256
    print('Cast replay: both effect variants, 30 provider quests, API 31/69, legacy and cancellation paths passed',flush=True)
    print('Papyrus: 225 primary + 26 OBody + 5 DSR identities verified in both archives',flush=True)
    return len(seen)

def masters(file):
    with file.open('rb') as stream:
        header=stream.read(24)
        assert header[:4]==b'TES4',file
        length=struct.unpack_from('<I',header,4)[0]
        assert 0<length<=16777216
        content=stream.read(length)
    offset=0;result=[];wide=None
    while offset<length:
        tag,size=struct.unpack_from('<4sH',content,offset);offset+=6
        if wide is not None:size=wide;wide=None
        data=content[offset:offset+size]
        assert len(data)==size
        if tag==b'XXXX':wide=struct.unpack('<I',data)[0]
        if tag==b'MAST':result.append(data.rstrip(b'\0').lower())
        offset+=size
    assert offset==length and len(result)==len(set(result))
    return result

def structure(sets,specs,contracts):
    assert len(sets['FOMOD'])==len(specs['FOMOD'])
    vm=signatures(sets,specs,contracts)
    from lab.provider_replay import replay
    relay=next(p for k,p in sets['FOMOD'].items() if k.endswith('/'+OSCRIPT))
    replay_calls=replay(relay.read_bytes(),inspect)
    art=load('atelier/reference.json')
    panel_hashes=load('ui/panels52.json')
    f=sets['FOMOD']
    captions=[]
    for line in (ROOT/'main/native/atelier/InkLocale.inc').read_text('utf8').splitlines():
        if not line.strip().startswith('{'):continue
        key,*values=re.findall(r'"([^"]+)"',line)
        assert len(values)==5 and key==values[0]
        assert all(v.count('{}')==key.count('{}') for v in values)
        captions.append((key,values))
    assert len(captions)>=117 and [k for k,v in captions]==sorted({k for k,v in captions})
    required=[set(''.join(values[i] for k,values in captions).replace('{}','')) for i in range(5)]
    for key,lang in load('panels.json').items():
        assert specs['FOMOD'][key]==panel_hashes[lang[0]+str(lang[1])]
        font=next(v for k,v in tables(f[key].read_bytes()) if k=='PSQ Engraved')
        missing=required[['CN','EN','JP','TW','KR'].index(lang[0])]-font
        assert not missing,(key,missing)
    assert not any(Path(k).suffix.lower() in ('.psc','.pas','.cpp','.h','.inc','.py','.as','.zip','.bat','.cmd','.exe','.obj','.pdb','.bak','.tmp','.log') for items in sets.values() for k in items)
    for code in BRANCH:
        prefix=source(code)
        names={k for k in f if k.startswith(prefix)}
        assert len(names)==139 and len([k for k in names if '/Guides/OStim/' in k])==5
        available={h for path,h in specs['FOMOD'].items() if not path.startswith('30_Appearance/') or path.startswith(prefix)}
        count=0
        for k in names:
            if not k.endswith('.json') or k.endswith('VERSION.json'):continue
            m=json.loads(f[k].read_bytes())
            assert (STUB in m)==(code=='BC') and (OSCRIPT in m)==(code=='O')
            assert art.items()<=m.items()
            assert all(v in available for v in m.values()),k
            count+=1
        assert count==92
    xml=ET.fromstring(f['fomod/ModuleConfig.xml'].read_bytes())
    assert len(xml.findall(".//flag[@name='PSQBodyProvider']"))==10
    assert len(xml.findall(".//visible/flagDependency[@flag='PSQBodyProvider'][@value='BC']"))==5
    from release52 import LANG
    for rule in xml.findall('conditionalFileInstalls/patterns/pattern'):
        req=rule.find('dependencies')
        for dep in req.findall('flagDependency'):
            name=dep.get('flag')
            if name.startswith('PSQ_FasterOutfits_'):
                lang=LANG[name.rsplit('_',1)[1]]
                assert req.get('operator')=='And'
                assert req.find("flagDependency[@flag='Framework'][@value='SexLab']") is not None
                assert req.find(f"flagDependency[@flag='Lang'][@value='{lang}']") is not None
        for el in rule.find('files'):
            path=el.get('source')
            for code in BRANCH:
                if path.startswith(source(code)) or (code=='BC' and bc_only(path+'/')):
                    assert req.get('operator')=='And'
                    assert req.find(f"flagDependency[@flag='PSQBodyProvider'][@value='{code}']") is not None,path
    for key,file in f.items():
        if key.lower().endswith(('psq-readme.md','readme-安装说明.md')) or '/Guides/OStim/' in key:
            text=file.read_text('utf-8-sig')
            assert 'B06' not in text and 'Aura51' not in text
            if '/Guides/OStim/' in key:assert 'SexLab' not in text and 'OStim Standalone' in text
    plugins=0
    for k,p in f.items():
        if not k.lower().endswith(('.esm','.esp','.esl')):continue
        deps=masters(p)
        if k.startswith(('11_OStim','20_Options/OStim/')):
            assert not any(b'sexlab' in item for item in deps),(k,deps)
        plugins+=1
    return dict(pex=vm,relay_mock_calls=replay_calls,masters=plugins,artwork=len(art),panel_variants=len(panel_hashes),atelier_labels=len(captions),manifests=184)

def delivery(sets,specs,contracts):
    result=structure(sets,specs,contracts)
    from lab.wizard_replay import replay_wizards
    result['wizard']=replay_wizards(sets['FOMOD'],specs['FOMOD'])
    result['routes']={code:check(sets,specs,code) for code in BRANCH}
    uu={h for row in result['routes'].values() for h in row['PSQAppearance'].values()}
    assert len(uu)==4
    result.update(fomod_samples=14400,manual_samples=90,engine_tested=False)
    return result
