"""Local BodySlide endpoint builds. No game, no installed data writes."""
from pathlib import Path
import shutil, subprocess, hashlib, json, os, sys
import xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parent
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
mods=Path('MO2_ROOT/mods')
bs=next(mods.glob('*/CalienteTools/BodySlide/BodySlide.exe')).parent
rt=ROOT/'bs'; project=ROOT/'sources'; recipe=project/'SliderPresets'
gt=mods/'GT - Softbody v3.37'/'CalienteTools/BodySlide'
royal=next(mods.glob('*Shattered Royal Armor 已汉化'))/'CalienteTools/BodySlide'
squeezed=mods/'Shattered Royal Cuirass Squeezed'/'CalienteTools/BodySlide'
helena=mods/'[3BA GT Softbody] Helena Succubus'/'CalienteTools/BodySlide'
presets={'yarin8':'Yarin8 no v2 Muscle.xml','yarin7':'Yarin7 no v2.xml','bono':'BONOBODY SE ver.3.xml'}
def copy(p,d):
    assert d.resolve().is_relative_to(ROOT)
    d.parent.mkdir(exist_ok=True,parents=True)
    if p.is_dir():shutil.copytree(p,d,dirs_exist_ok=True)
    else:shutil.copyfile(p,d)
def setup():
    for part in ['BodySlide.exe','BodySlide.xml','res','lang']:
        copy(bs/part,rt/part)
    copy(gt/'SliderSets/GT_Softbody (CBBE).osp',project/'SliderSets/GT_Softbody (CBBE).osp')
    copy(gt/'ShapeData/GT_Softbody (CBBE)',project/'ShapeData/GT_Softbody (CBBE)')
    for src in [royal,squeezed,helena]:
        for sub in ['ShapeData','SliderSets','RefTemplates']:
            if (src/sub).is_dir(): copy(src/sub,project/sub)
    for name in presets.values():copy(bs/'SliderPresets'/name,recipe/name)
    refs={}
    for p in sorted((project/'SliderSets').glob('*.osp')):
        for s in ET.parse(p).findall('SliderSet'):
            out=s.findtext('OutputFile')
            if out in refs or 'Flat' in s.get('name'):continue
            refs[out]={'project':s.get('name'),'output':str(Path(s.findtext('OutputPath'))/out),'osp':p.name,'file':s.findtext('SourceFile')}
    (ROOT/'projects.json').write_text(json.dumps(refs,indent=2),'utf8')
def run(keys,things):
    refs=json.loads((ROOT/'projects.json').read_text('utf8'))
    for k in keys:
        out=ROOT/'nifs'/k;out.mkdir(exist_ok=True,parents=True)
        cfg=ET.parse(bs/'Config.xml')
        for tag,v in dict(GameDataPath=out,OutputDataPath=out,ProjectPath=project,WarnMissingGamePath='false',BSATextureScan='false').items():
            cfg.find(tag).text=str(v)
        cfg.write(rt/'Config.xml',encoding='utf-8',xml_declaration=True)
        xml=recipe/presets[k]
        name=ET.parse(xml).find('Preset').get('name')
        assert sha(xml)==sha(bs/'SliderPresets'/xml.name)
        for item in things:
            r=refs[item];nif=[(out/(r['output']+f'_{w}.nif')) for w in (0,1)]
            record=out/(item+'.json')
            if record.exists() and all(p.is_file() for p in nif):
                data=json.loads(record.read_text('utf8'))
                if data['preset_hash']==sha(xml) and data['meshes']==[sha(p) for p in nif]:continue
            log=rt/'Log_BS.txt';log.write_bytes(b'')
            args=[str(rt/'BodySlide.exe'),'--build',r['project'],'--preset',str(xml)+'?'+name,'--targetdir',str(out),'--trimorphs']
            sp=subprocess.run(args,cwd=rt,timeout=25,creationflags=subprocess.CREATE_NO_WINDOW,capture_output=True)
            msg=log.read_text('utf8','replace'); copy(log,out/(item+'.txt'))
            if sp.returncode!=0 or not all(p.is_file() for p in nif) or 'processed successfully' not in msg:
                raise RuntimeError((k,item,sp.returncode,msg[-1500:],sp.stderr[-500:]))
            data=dict(preset=name,preset_hash=sha(xml),project=r['project'],meshes=[sha(p) for p in nif])
            record.write_text(json.dumps(data,indent=2),'utf8')
            print(name,item,[p.stat().st_size for p in nif],flush=True)
roy=['Cuirass','Cuisses','Ellbowguard','Gauntlets','Gorget','Greaves','Sabatons','Pauldrons','Vambraces','Wristguard']
hel=['Corset','CorsetNoWings','Sleeves','StockingsandHeels']
if __name__=='__main__':
    if '--init' in sys.argv:setup()
    run(presets,['femalebody'])
    if '--body' not in sys.argv:
        run(presets,hel)
        run(presets,roy)
