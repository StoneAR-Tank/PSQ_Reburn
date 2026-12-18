"""Final offline-only audit of the single file and the browser test receipts."""
import base64,json,hashlib,re
from pathlib import Path
from io import BytesIO
import sys
base=Path(__file__).resolve().parent
work=next(p for p in base.parents if p.name=='work')
sys.path.insert(0,str(work/'g012/deps'))
from fontTools.ttLib import TTFont
dest=base/'trial' if '--trial' in sys.argv else work.parent/'outputs'/'PSQ-Scarlet-Sigil-UI'
page=dest/'PSQ-Scarlet-Sigil.html'
manifest=json.loads((dest/'source-map.json').read_text('utf8'))
root=Path('MO2_ROOT/mods/PSQ Reburn v0.48 - SexLab')
sha=lambda data:hashlib.sha256(data).hexdigest()
s=page.read_text('utf8')
assert sha(page.read_bytes())==manifest['html_sha256']
assert sha((root/'interface/PSQGrowthOverview.swf').read_bytes())==manifest['source_swf_sha256']
assert 'connect-src \'none\'' in s
assert not re.search(r'(?i)(?:fetch\s*\(|<script [^>]*src=|localStorage|indexedDB|XMLHttpRequest|<link |LOCAL_ROOT|LOCAL_ROOT|file://|<iframe)',s)
images,audio,lang=map(json.loads,re.search(r'const art=(.+?),waves=(.+?),dictionary=(.+?);[\r\n]',s).groups())
assert all(key not in s for key in ("'power'",'扶她伤害加成','启用扶她能力','Futa damage'))
assert manifest['menu_locale']=='CN' and manifest['build']=='II'
assert len(audio)==7 and len(images)==75
swf=manifest['swf_symbols']
extra=manifest['overlay_thumbnails']
assert len(swf)==63 and len(extra)==12 and set(images)==set(swf)|set(extra)
assert all(token not in s for token in ['dragonbornsuccubus_pink','龙裔魅魔','state.series','mixEdit'])
assert {'psqGrowthArt6','psqGrowthArt7','psqAlchemy_cauldron','psqAlchemy_meter','psqTransform_eye'}<=set(swf)
for k,v in images.items():
    digest=sha(base64.b64decode(v.split(',')[1],validate=True))
    assert digest==(swf[k]['sha256'] if k in swf else extra[k]),k
assert "choose('lang'," not in s and 'shattered royal armor' not in s.lower()
assert '<title>PSQ · 魅魔面板</title>' in s and '绯夜刻印' not in s
assert s.count("T('魅魔面板')")>=2 and 'id="sigil"' in s and "img('titleCrest')" not in s
assert 'art.rank7' in s and 'rank7' in images and 'brushTitle' not in s and 'inkGold' not in s
assert 'const catalog=' in s and (base/'catalog.js').read_text('utf8').strip() in s
catalog=json.loads((base/'catalog.js').read_text('utf8').strip().removeprefix('const catalog=').removesuffix(';'))
assert len(catalog['pieces'])==80 and len(catalog['spells'])==34
assert [len(catalog[k])for k in ('eyeNames','tattoos','wings')]==[69,19,83]
assert [int(k)for k,item in catalog['pieces'].items() if item['slot']==48]==[0x85c,0x85d,0x85e]
for k,v in audio.items():
    b=base64.b64decode(v.split(',')[1],validate=True)
    assert sha(b)==manifest['velvet_wav_sha256'][k] and b==(root/'sound/fx/psq/velvet'/(k+'.wav')).read_bytes()
font=TTFont(BytesIO(base64.b64decode(re.search('data:font/woff;base64,([^"]+)',s)[1])))
use={ord(c) for c in json.dumps(lang,ensure_ascii=False) if ord(c)>=32}
use.update(ord(c)for c in s if '\u3400'<=c<='\u9fff')
assert not use-set(font.getBestCmap()),sorted(map(chr,use-set(font.getBestCmap())))
def report(n):return json.loads((base/'proof'/(n+'.json')).read_text('utf8'))
layout=report('layout');ui=report('test');bounds=report('boundary');actions=report('parity')
assert len(layout)==12 and all(v['count']==89 and not v['missing'] and not v['out'] for v in layout.values())
assert not bounds['missing'] and not ui['errors'] and not ui['requests'] and len(ui['audio'])==7
assert len(bounds['tests'])>=25 and len(ui['checks'])==8
assert len(actions['passes'])>=61 and actions['weiLongPieces']==80 and actions['weiLongPresets']==[12,10,7,12,3]
assert actions['potions']==18 and actions['spells']==34
from PIL import Image
captures=report('captures')
assert len(captures)==13
for im,digest in captures.items():
    assert sha((dest/im).read_bytes())==digest
    with Image.open(dest/im) as preview:
        assert preview.size==(1920,1080)
        preview.verify()
for test in ['layout','test','parity','boundary','captures']:
    assert (base/'proof'/(test+'.json')).stat().st_mtime>=page.stat().st_mtime, 'Browser checks are older than the final HTML'
audit={
    'title':'PSQ · 魅魔面板','sha256':manifest['html_sha256'],'assets':len(images),'audio':len(audio),
    'webFontGlyphs':len(font.getBestCmap()),'layoutCombinations':sum(v['count']for v in layout.values()),
    'coverage':{'localesTested':['zh-CN'],'swfAssets':len(swf),'tattooThumbnails':len(extra),
      'originalWingOptions':len(catalog['wings']),'eyeMaterials':len(catalog['eyeNames']),'thrallTattoos':len(catalog['tattoos'])-1,'abdomenDesigns':18,'originalRegions':4,
      'demonHornColors':['紫龙角','黑龙角','白龙角'],'headwearSlots':[42,43,44,55],
      'panelChecks':len(actions['passes']),'boundaryChecks':len(bounds['tests']),'interactionGroups':len(ui['checks'])},
    'layoutChecks':layout,'browser':ui,'boundaries':bounds,'interactions':actions,'screenshots':captures,
    'scope':'离线网页演示。仅用示例人物、装备和库存，不读取存档，不调用游戏。浏览器检查包含音频解码与事件绑定，不代表实机或实体手柄测试。'
}
(dest/'offline-audit.json').write_text(json.dumps(audit,ensure_ascii=False,indent=2),'utf8')
print('OK',list(audit.items())[:6],audit['coverage'])
