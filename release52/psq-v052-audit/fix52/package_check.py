from make import *
from xml.etree import ElementTree as ET
from functools import lru_cache
import zlib
sys.path.insert(0,str(A))
import audit as a
original=a.config
changes=json.loads((R/'changes.json').read_text())
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def prep():
    mapping={}
    for rel in changes:
        mapping[digest(A/rel)]=digest(PK/rel)
    assert len(mapping)==7
    allowed=set(changes)
    for path in [A/'11_OStim/PACKAGE-MANIFEST.json',*A.glob('20_Options/OStim/*/PACKAGE-MANIFEST.json')]:
        rel=path.relative_to(A)
        old=path.read_bytes()
        new=old
        for before,after in mapping.items():new=new.replace(before.encode(),after.encode())
        assert sum(1 for k,v in json.loads(old).items() if v!=json.loads(new)[k])==3
        (PK/rel).write_bytes(new)
        allowed.add(rel.as_posix())
    xml='fomod/ModuleConfig.xml'
    t=(A/xml).read_text(encoding='utf8')
    old='                        <fileDependency file="SexLab.esm" state="Active" />'
    assert t.count(old)==10
    new="""                        <dependencies operator="Or">
                          <dependencies operator="And">
                            <flagDependency flag="Framework" value="OStim" />
                            <fileDependency file="OStim.esp" state="Active" />
                          </dependencies>
                          <dependencies operator="And">
                            <flagDependency flag="Framework" value="SexLab" />
                            <fileDependency file="SexLab.esm" state="Active" />
                          </dependencies>
                        </dependencies>"""
    t=t.replace(old,new).replace('v0.52</moduleName>','v0.52 (OStim Fix 1)</moduleName>')
    (PK/xml).write_bytes(t.encode('utf8'))
    allowed.add(xml)
    info='fomod/info.xml'
    (PK/info).write_bytes((A/info).read_bytes().replace(b'v0.52</Name>',b'v0.52 (OStim Fix 1)</Name>'))
    allowed.add(info)
    delta=set()
    entries={p.relative_to(PK).as_posix().lower():p for p in PK.rglob('*') if p.is_file()}
    assert set(entries)==set(a.archive)
    for k,p in entries.items():
        path,crc,size=a.archive[k]
        assert p.relative_to(PK).as_posix()==path
        if p.stat().st_size!=int(size) or zlib.crc32(p.read_bytes())!=int(crc or '0',16):delta.add(path)
    assert delta==allowed,delta^allowed
    print('Changed:',len(delta),'of',len(entries),'(7 PEX, 10 manifests, 2 FOMOD XML).')
    print('No added files, no changed assets, DLL, ESP, ESM or SexLab scripts.')
    ET.parse(PK/info)
    a.config=ET.parse(PK/xml).getroot()
    (R/'diff.json').write_text(json.dumps({p:digest(PK/p) for p in sorted(allowed)},indent=2))
def validate():
    import inspect
    context=dict(vars(a))
    src=inspect.getsource(a.simulate).replace('p.get("name") == "OStim Standalone"]','p.get("name") == framework]')
    exec(src,context)
    test=context['simulate']
    globals52={p.stem.lower():p for p in (a.OSTIM/'scripts').glob('*.pex')}
    for mod in a.active_mods:
        for p in (a.MODS/mod/'scripts').glob('*.pex'):
            if p.stem.lower() in ('papyrusutil','storageutil','uiexTensions'.lower(),'actorutil'):globals52.setdefault(p.stem.lower(),p)
    @lru_cache(None)
    def fs(p):return {f['name'].lower():f for f in a.functions(a.obj(p))}
    checks=0
    for lang in ('CN','EN','JP','TW','KR'):
        steps=[s for s in a.config.findall('./installSteps/installStep') if s.find(f"visible/flagDependency[@flag='Lang'][@value='{lang}']") is not None]
        opts=[p for s in steps for p in s.findall('.//plugin')]
        ube=[p for p in opts if any(n.get('name').startswith('PSQ_UBE_') for n in p.findall('conditionFlags/flag'))]
        assert len(ube)==2
        for fr in ('OStim','SexLab'):
            for act in range(16):
                on=dict(zip(['ube_allrace.esp','heels sound.esm','ostim.esp','sexlab.esm'],[bool(act&2**i) for i in range(4)]))
                def cond(node):
                    if node.tag=='fileDependency':return on[node.get('file').lower()]
                    if node.tag=='flagDependency':return node.get('value')==fr
                    assert node.tag=='dependencies'
                    return (all if node.get('operator')=='And' else any)(cond(c) for c in node)
                recommended=[(p.find('.//pattern/type') if cond(p.find('.//pattern/dependencies')) else p.find('.//defaultType')).get('name') for p in ube]
                expect=on['ube_allrace.esp'] and on['heels sound.esm'] and on['ostim.esp' if fr=='OStim' else 'sexlab.esm']
                assert recommended==(['Optional','Recommended'] if expect else ['Recommended','Optional'])
                checks+=1
        ds=[p.get('name') for p in opts if 'DSR' in p.get('name') and '3BA' in p.get('name')]
        dx=[p.get('name') for p in opts if p.get('name').lower().startswith('dx')]
        myst=[p.get('name') for p in opts if any(n.get('name').startswith('PSQ_Myst_') for n in p.findall('conditionFlags/flag'))]
        assert ds and dx and myst
        extra=[ube[1].get('name'),*dx,*ds,*myst]
        for framework in ['OStim Standalone','SexLab P+','SexLab 1.63']:
            context['framework']=framework
            for selected in [[],extra]:
                context['config']=a.config
                result,warnings,options=test(lang,selected)
                context['config']=original
                base,warn,_=test(lang,selected)
                assert result==base and not warnings and not warn,(framework,lang,warnings,warn)
                touched={entry[0] for _,entry in result.values()} & changes.keys()
                if framework!='OStim Standalone':
                    assert not touched
                    continue
                assert len(touched)==3
                if selected:assert any('ube' in k and k.endswith('.esp') for k in result)
                scripts={Path(k).stem:PK/entry[0] for k,(_,entry) in result.items() if k.endswith('.pex')}
                for k,(_,entry) in result.items():
                    if k.endswith(('.esm','.esp','.esl')):
                        assert 'sexlab' not in str(a.read_masters((PK/entry[0]).read_bytes())).lower()
                manifest=json.loads((PK/result['package-manifest.json'][1][0]).read_text())
                for k,deps in manifest.items():
                    if k.lower() in result and result[k.lower()][1][0] in changes:
                        assert digest(PK/result[k.lower()][1][0])==deps
                providers=globals52|scripts
                count=0
                for sc,p in scripts.items():
                    for f in fs(p).values():
                        for ins in f['instructions']:
                            if ins['opcode']!=25:continue
                            args=[x['value'] for x in ins['args']]
                            cls,meth=[v.lower() for v in args[:2]]
                            assert not cls.startswith(('sexlab','ssl','osa'))
                            if cls in providers:
                                ref=fs(providers[cls])[meth]
                                assert ref['flags']&1 and len(ref['params'])==len(args)-3,(sc,meth)
                                count+=1
                assert 'confirmlure052' in fs(scripts['playersuccubusquestscript'])
                print(lang,'options' if selected else 'default',len(scripts),'scripts,',count,'static calls checked')
    print('Passed: 30 FOMOD selections,',checks,'recommendation cases.')
if __name__=='__main__':
    prep()
    validate()
