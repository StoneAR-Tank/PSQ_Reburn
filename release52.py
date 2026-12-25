"""Project immutable, freshly rebuilt G018 maps to the two v0.53 delivery formats.
A provider is chosen before any of its scripts, DLLs or manifests can land in Data.
The manual layout has a shared layer and exactly two mutually exclusive deltas.
"""
from pathlib import Path
from xml.etree import ElementTree as ET
from copy import deepcopy
from functools import lru_cache
from collections import defaultdict
import hashlib,json,os
from provider_text import LANG,PROVIDER,LABELS,translate,guide,refresh_intro,ostim_guide

ROOT=Path(__file__).resolve().parent
STUB='scripts/BCNGPSQBridge.pex'
OSCRIPT='scripts/PSQOSkinRelay.pex'
BRANCH={'BC':'BodyChangeNG','O':'OBody-OSkin'}
SHARED='通用/'
def folder(branch):return '外观/'+BRANCH[branch]+'/'
def source(branch):return '30_Appearance/'+BRANCH[branch]+'/'
def converted(key,branch):
    if branch=='O' and key.lower().endswith(STUB.lower()):return key[:-len(STUB)]+OSCRIPT
    return key
def bc_only(k):
    return k.startswith(('20_Options/40-BCNG138/','20_Options/50-TRXSkin/','20_Options/OStim/Group005/'))
def read(p):return json.loads(p.read_bytes())
def js(value):return (json.dumps(value,ensure_ascii=False,indent=1)+'\n').encode('utf8')
def sha(p):
    with p.open('rb') as fp:return hashlib.file_digest(fp,'sha256').hexdigest()

def provider_pages(doc):
    langs=set()
    for g in doc.findall('.//group'):
        options=g.findall('plugins/plugin')
        if not options:continue
        f=options[0].find('conditionFlags/flag')
        if f is None or not f.get('name').startswith('PSQ_BCNG138_'):continue
        lang=LANG[f.get('name').split('_')[-1]]
        assert lang not in langs and len(options)==2 and g.get('type')=='SelectExactlyOne'
        langs.add(lang)
        labels=LABELS[lang]
        g.set('name',labels[0])
        for index,(opt,key) in enumerate(zip(options,BRANCH,strict=True),1):
            opt.set('name',PROVIDER[key])
            opt.find('description').text=labels[index]
            flags=opt.find('conditionFlags')
            assert flags.find('flag').text==('yes' if key=='BC' else 'no')
            ET.SubElement(flags,'flag',name='PSQBodyProvider').text=key
            if key=='BC':continue
            ty=opt.find('typeDescriptor')
            ty.clear()
            types=ET.SubElement(ty,'dependencyType')
            ET.SubElement(types,'defaultType',name='Optional')
            pat=ET.SubElement(ET.SubElement(types,'patterns'),'pattern')
            req=ET.SubElement(pat,'dependencies',operator='And')
            for filename in ['OBody.esp','SKSE/Plugins/OBody.dll','SKSE/Plugins/OSkin.dll']:
                ET.SubElement(req,'fileDependency',file=filename,state='Active')
            ET.SubElement(req,'fileDependency',file='SKSE/Plugins/BodyChangeNG.dll',state='Missing')
            ET.SubElement(pat,'type',name='Recommended')
    assert langs==set(LANG.values())
    # A hidden step can retain a stale flag if a user goes back in a wizard.
    # Gate the file rule itself as well as the optional TRX page.
    steps=[p for p in doc.findall('installSteps/installStep')
           if p.find(".//conditionFlags/flag[@name='InstallOption1']") is not None]
    assert len(steps)==5 and all('TRX' in p.get('name') for p in steps)
    for page in steps:
        ET.SubElement(page.find('visible'),'flagDependency',flag='PSQBodyProvider',value='BC')
    patterns=[p for p in doc.findall('conditionalFileInstalls/patterns/pattern')
              if any(bc_only(e.get('source','')+'/') for e in p.find('files'))]
    assert len(patterns)==12
    for pat in patterns:
        assert len(pat.find('files'))==1
        dep=pat.find('dependencies')
        if dep.get('operator')=='Or':
            child=deepcopy(dep)
            dep.clear()
            dep.set('operator','And')
            dep.append(child)
        assert dep.get('operator')=='And'
        ET.SubElement(dep,'flagDependency',flag='PSQBodyProvider',value='BC')

def installer(src,keys,split):
    doc=ET.fromstring(src.read_bytes())
    provider_pages(doc)
    patterns=doc.find('conditionalFileInstalls/patterns')
    original=list(patterns)
    cache=defaultdict(list)
    for k in keys:
        cache[k].append(k)
        for p in Path(k).parents:cache[p.as_posix()].append(k)
    used=set()
    def route(files,dependencies):
        if files is None:return
        changes=[]
        for el in list(files):
            path=el.get('source')
            contents=cache[path]
            affected=[k for k in contents if k in split]
            if not affected:continue
            used.update(affected)
            changes.append(el)
            if len(affected)==len(contents):files.remove(el)
        if not changes:return
        for branch in BRANCH:
            new=ET.SubElement(patterns,'pattern')
            dep=ET.SubElement(new,'dependencies',operator='And')
            ET.SubElement(dep,'flagDependency',flag='PSQBodyProvider',value=branch)
            if dependencies is not None:
                if dependencies.get('operator')=='And':
                    for child in dependencies:dep.append(deepcopy(child))
                else:dep.append(deepcopy(dependencies))
            target=ET.SubElement(new,'files')
            for el in changes:
                copy=deepcopy(el)
                copy.set('source',source(branch)+converted(el.get('source'),branch))
                target.append(copy)
    route(doc.find('requiredInstallFiles'),None)
    # A file moved out of its option into a conditional rule loses the implicit
    # page scope. Preserve the entire visibility predicate (including language
    # and framework) even if a wizard retains old flags when going Back.
    page_for={o:page.find('visible') for page in doc.findall('installSteps/installStep')
              for o in page.findall('optionalFileGroups/group/plugins/plugin')}
    for opt,page in page_for.items():
        files=opt.find('files')
        if files is None:continue
        req=ET.Element('dependencies',operator='And')
        for flag in opt.findall('conditionFlags/flag'):
            ET.SubElement(req,'flagDependency',flag=flag.get('name'),value=flag.text)
        if not len(req):
            assert not any(split.intersection(cache[t.get('source')]) for t in files)
            continue
        if page is not None:
            if page.get('operator','And')=='And':
                req.extend(deepcopy(child) for child in page)
            else:
                nested=deepcopy(page)
                nested.tag='dependencies'
                req.append(nested)
        route(files,req)
        if not len(files):opt.remove(files)
    for pat in original:
        files=pat.find('files')
        route(files,pat.find('dependencies'))
        if not len(files):patterns.remove(pat)
    assert used==split,split-used
    for code in BRANCH:
        for lang in LANG.values():
            rule=ET.SubElement(patterns,'pattern')
            deps=ET.SubElement(rule,'dependencies',operator='And')
            for flag,value in [('PSQBodyProvider',code),('Framework','OStim'),('Lang',lang)]:
                ET.SubElement(deps,'flagDependency',flag=flag,value=value)
            ET.SubElement(ET.SubElement(rule,'files'),'file',source=source(code)+'Guides/OStim/'+lang+'.md',
                          destination='PSQ-Readme.md',priority='900')
    ET.indent(doc,space='  ')
    return ET.tostring(doc,encoding='utf-8',xml_declaration=True)

def compose(sets,out,art,dest=None):
    """Never mutate the verified pre-projection input, including hardlinked files."""
    dest=dest or out/'delivery'
    dest.mkdir(parents=True,exist_ok=False)
    def emit(raw):
        file=dest/hashlib.sha256(raw).hexdigest()
        if not file.exists():file.write_bytes(raw)
        return file
    original=sets['FOMOD']
    scriptids=read(ROOT/'recipe.json')['scriptIds']
    dig=lru_cache(None)(sha)
    routes={key:{} for key in BRANCH}
    index={key:{} for key in BRANCH}
    contracts=read(ROOT/'contracts-unified.json')
    def put(key,branch,path):
        old=original[key]
        assert path.is_file(),path
        assert routes[branch].setdefault(old,path)==path,(key,old)
        assert index[branch].setdefault(dig(old),dig(path))==dig(path)
    for k,p in original.items():
        name=Path(k).name.lower()
        for code in BRANCH:
            ob=code=='O'
            if name in ('playersuccubusquestscript.pex','playersuccubusmenu.pex'):
                sid=scriptids[k]
                if sid in contracts['ob' if ob else 'bc']:target=out/'unified'/('ob' if ob else 'bc')/sid
                else:
                    assert not ob and name=='playersuccubusmenu.pex'
                    target=p
            elif name=='bcngpsqbridge.pex':
                target=out/'unified/ob/PSQOSkinRelay.pex' if ob else p
            elif name=='psqappearance.dll':
                fw='ostim' if k.startswith('11_OStim/') else 'sexlab'
                target=out/'core'/(fw+('-obskin' if ob else ''))/'PSQAppearance.dll'
                data=target.read_bytes().lower()
                assert (b'psqoskinrelay' in data)==ob and (b'bcngpsqbridge' in data)!=ob
            elif 'interface/translations/psq playersuccubusquest_' in k.lower():
                target=emit(translate(k,p.read_bytes())) if ob else p
            elif name=='psq-readme.md':
                target=emit(guide(k,code,p.read_bytes()))
            elif name=='version.json':
                old=read(p)
                meta={k:v for k,v in old.items() if k in ('name','version','display_version','channel','framework','integratedRecords','appearance_api','aura51_integrated','dsr52')}
                meta.update(version='0.53',display_version='v0.53',channel='release',internalBuild='Atelier-52.6',baseline='G018',provider=PROVIDER[code],
                    framework=old.get('framework','SexLab 1.63 / P+'),runtime_acceptance_complete=False,
                    runtime_tested=False,inkV5={'family':'3BA','levels':10,'hands':2,'face':3,'frames':950},
                    scene_seconds={'enter':6.2,'revert':2.5})
                target=emit(js(meta))
            else:continue
            put(k,code,target)
    assert len(art)==999
    extra={k:dig(v) for k,v in art.items()}
    title_key='10_SexLab/README-安装说明.md'
    title_doc=original[title_key]
    revised_title=emit(refresh_intro(title_doc.read_bytes(),'CN').encode('utf8'))
    guides={}
    langmap={dig(p):LANG[p.read_text('ascii').strip()] for k,p in original.items() if k.endswith('/Language.txt')}
    assert len(langmap)==5
    for code in BRANCH:
        index[code][dig(title_doc)]=dig(revised_title)
        for lang in LANG.values():guides[code,lang]=emit(ostim_guide(lang,code))
    # The original graph has 52 folder manifests and 40 explicit P+ files.
    manifests=0
    for k,p in original.items():
        if not k.lower().endswith('.json') or b'BCNGPSQBridge.pex' not in p.read_bytes():continue
        m=read(p)
        if STUB not in m:continue
        manifests+=1
        for code in BRANCH:
            entries={converted(n,code):index[code].get(h,h) for n,h in m.items()}
            assert not set(entries).intersection(extra)
            entries.update(extra)
            if 'scripts/psqostimbridge.pex' in {name.casefold() for name in entries}:
                lang=langmap[m['SKSE/Plugins/PSQ/Language.txt']]
                assert 'PSQ-Readme.md' not in entries
                entries['PSQ-Readme.md']=dig(guides[code,lang])
            assert len(entries)==len(set(n.casefold() for n in entries))
            put(k,code,emit(js(entries)))
    assert manifests==92,manifests
    assert set(routes['O'])==set(routes['BC'])
    affected={k for k,p in original.items() if p in routes['O']}
    shared={k:p for k,p in original.items() if k not in affected}
    shared[title_key]=revised_title
    shared['fomod/ModuleConfig.xml']=emit(installer(original['fomod/ModuleConfig.xml'],original,affected))
    release=ROOT/'player'
    # Do not change the input wizard or its v0.52 validation baseline.
    for filename in ('fomod/info.xml','fomod/ModuleConfig.xml'):
        data=shared[filename].read_bytes()
        assert b'0.52' in data
        shared[filename]=emit(data.replace(b'0.52',b'0.53'))
    shared.pop('PSQ-v0.52-README.md')
    shared['PSQ-v0.53-README.md']=emit((release/'Install.md').read_bytes())
    for k,p in art.items():
        assert '00_Core/'+k not in shared
        shared['00_Core/'+k]=p
    for code,replace in routes.items():
        for k in sorted(affected):
            shared[source(code)+converted(k,code)]=replace[original[k]]
    manual={}
    for (code,lang),path in guides.items():
        shared[source(code)+'Guides/OStim/'+lang+'.md']=path
        prefix='框架/OStim/' if lang=='CN' else '语言/OStim/'+lang+'/'
        manual[folder(code)+prefix+'PSQ-Readme.md']=path
    for k,p in sets['Complete'].items():
        if k=='README-完整版.md':
            manual[k]=emit((release/'Complete.md').read_bytes())
        elif k.startswith('组件/') and bc_only(k[3:]):
            name=k[3:]
            if name.startswith('20_Options/40-BCNG138/'):
                tail=name.split('/',3)[-1]
                manual[folder('BC')+tail]=p
                if '/Group001/' in name:manual[folder('BC')+'框架/OStim/'+tail]=p
            elif name.startswith('20_Options/OStim/Group005/'):
                manual[folder('BC')+'框架/OStim/'+name.split('/',3)[-1]]=p
            else:manual[folder('BC')+k]=p
        elif p==title_doc:manual[SHARED+k]=revised_title
        elif p in routes['O']:
            for code,replace in routes.items():
                manual[folder(code)+converted(k,code)]=replace[p]
        else:manual[SHARED+k]=p
    for prefix in ('','框架/OStim/'):
        for k,p in art.items():
            # Complete uses lower-case psq/fx for the other Coronation meshes.
            name=k.replace('meshes/PSQ/FX/','meshes/psq/fx/')
            assert SHARED+prefix+name not in manual
            manual[SHARED+prefix+name]=p
    print('Unified release:',len(affected)+len(LANG),'files per provider including OStim guides,',manifests,'manifest pairs',flush=True)
    return {'FOMOD':shared,'Complete':manual}
