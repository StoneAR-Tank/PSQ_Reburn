from pathlib import Path
import base64,hashlib,json,re,sys
from font import W,WORK,build
import csv
a=W/'assets'
from catalog import make
from inscription import title
make()
lang=sys.argv[sys.argv.index('--locale')+1] if '--locale' in sys.argv else 'CN'
locale=['CN','EN','JA','TW','KR'].index(lang)
out=W/'trial' if '--trial' in sys.argv else WORK.parent/'outputs'/'PSQ-Scarlet-Sigil-UI'
out.mkdir(exist_ok=True,parents=True)
if not (a/'demo.woff').exists() or '--font' in sys.argv:build()
def uri(f,mime):return 'data:'+mime+';base64,'+base64.b64encode(f.read_bytes()).decode()
meta=json.loads((a/'inventory.json').read_text())
images={k:uri(a/(k+'.png'),'image/png') for k in meta['symbols'] if not k.startswith('psqHeading') or k in ['psqHeading50','psqHeading14','psqHeading15']}
textures={f.stem:uri(f,'image/png') for f in a.glob('3ba_lm_*.png')}
for key in sorted(set(re.findall(r"art:'([a-z_0-9]+)'",(W/'ink-library.js').read_text('utf8')))):
    textures[key]=uri(a/(key+'.png'),'image/png')
assert set(textures)=={*(f'3ba_lm_{n:02}' for n in range(1,9)),'body_0','face_0','hand_0','feet_0'}
sounds={k:uri(a/(k+'.wav'),'audio/wav') for k in meta['sounds']}
trans={}
if (W/'strings.tsv').exists():
    for line in (W/'strings.tsv').read_text('utf8').splitlines():
        if not line or line.startswith('#'):continue
        key,*v=line.split('|')
        assert len(v)==4 and key not in trans and all(v),line
        trans[key]=v
style=(W/'styles.css').read_text('utf8')+'\n'+(W/'panel.css').read_text('utf8')
script='\n'.join((W/name).read_text('utf8') for name in ['catalog.js','ink-library.js','model.js','panel-data.js','render.js','growth.js','wardrobe.js','alchemy.js','ink-view.js','appearance.js','interaction.js']).replace('/*INSTALL_LANGUAGE*/0',str(locale))
page=(W/'index.tpl').read_text('utf8').replace('<defs>', '<defs>'+title(),1)
license=(WORK/'menu-ux040'/'Panel-Font-License.txt').read_text('utf-8-sig')
assert '-->' not in license
page=page.replace('<!--LICENSE-->','<!--\n'+license+'\n-->').replace('/*STYLE*/',style).replace('FONTURI',uri(a/'demo.woff','font/woff')).replace('/*PROGRAM*/',script)
for k,d in [('IMAGES',{**images,**textures}),('WAVS',sounds),('TRANSLATIONS',trans)]:
    page=page.replace('/*'+k+'*/',json.dumps(d,ensure_ascii=False,separators=(',',':')).replace('</','<\\/'))
suffix='-'+lang if locale else ''
dest=out/('PSQ-Scarlet-Sigil'+suffix+'.html')
dest.write_bytes(page.encode())
print(dest,dest.stat().st_size,len(images),'images',len(sounds),'cues',len(trans),'strings')
(out/('source-map'+suffix+'.json')).write_text(json.dumps({'format':'PSQ offline interaction study','html_sha256':hashlib.sha256(dest.read_bytes()).hexdigest(),'source_swf_sha256':meta['movie'],'swf_symbols':{k:meta['symbols'][k] for k in images},'velvet_wav_sha256':meta['sounds'],'menu_locale':lang,'overlay_thumbnails':{f:hashlib.sha256((a/(f+'.png')).read_bytes()).hexdigest() for f in textures},'build':'II'},indent=2),'utf8')

