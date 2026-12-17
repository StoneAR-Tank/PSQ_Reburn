"""Append four PSQ menu-bus descriptors without touching IDs, original seven records or masters."""
import sys,struct,shutil,hashlib,json
from pathlib import Path
w=Path(__file__).resolve().parent
orig=w.parents[2]/'panel-audio048'
src=Path.home()/'Documents/Codex/psq501/FOMOD/00_Core'
sys.path.insert(0,str(orig))
from records import records
s=(orig/'synth.py').read_text('utf8').split('start(1.12)')[0]
exec(compile(s,str(orig/'synth.py'),'exec'))
# Ink and vellum, an engraved seal and the D minor fifth from the menu.
start(1.18)
satin(0,.245,.092,-1)
air(.015,.39,.049,206,1630,.32,-.17,.32,.39)
clasp(.065,.154,.74)
ring(.060,127,.212,.108,.004,0,.86,.023)
glass(.067,A/2,.148,.16,-.17)
glass(.138,D,.204,.219,.18)
bloom(.117,D/2,.207,.189,0)
finish('inscribe',.56,.063)
# Condensed droplets and the ring of a thick glass vessel.
start(1.10)
air(0,.5,.055,200,620,.29,.1,.18,.29)
for i,(o,g) in enumerate([(.007,.19),(.060,.093),(.133,.075),(.217,.106),(.249,.074),(.301,.048)]):
    f=rand.uniform(312,594)
    p=rand.uniform(-.31,.31)
    ring(o,f,g,.029,.003,p,-.39,.021)
    ring(o,f*1.82,g*.30,.022,.002,p,-.38,.018)
    air(o,.051,.033,911,1700,.26,p)
ring(.31,104,.29,.095,.006,0,.95,.026)
clasp(.32,.163,.69)
glass(.319,D,.211,.139,-.04)
glass(.347,E,.057,.095,.15)
finish('distill',.56,.048)
# Rank bloom. Retain the existing timbral family; no repeated high chime.
start(1.41)
air(0,.65,.061,1960,176,.21,-.1,.37,.31)
bloom(.012,D/2,.137,.34,.14)
bloom(.102,A/2,.099,.254,-.23)
ring(.028,87,.30,.187,.01,0,1.6,.023)
glass(.129,F,.107,.181,-.09)
finish('ascend',.48,.092)
# Absorb, then release into the room.
start(1.13)
air(0,.29,.136,142,1729,.32,.08,.4,.76)
satin(.06,.26,.057,-1)
ring(.207,91,.38,.152,.008,0,1.3,.028)
bloom(.2,A/2,.129,.179,.04)
glass(.201,D,.191,.102,-.14)
glass(.251,A,.083,.137,.2)
finish('souls',.57,.075)
extras=list(cues)
for f in (src/'sound/fx/psq/velvet').glob('*.wav'):shutil.copyfile(f,folder/f.name)
s=(orig/'plugin.py').read_text('utf8').replace(",'close']",",'close']+extras").replace('1.7,8,0x807','1.7,12,0x80b').replace('0x01000807','0x0100080b')
sounds=cues
exec(compile(s,str(orig/'plugin.py'),'exec'))
old=(src/'PSQ Menu Sounds.esp').read_bytes()
oldRecords=dict(records(old,0,len(old)))
assert len(oldRecords)==7 and all(snd[k]==v for k,v in oldRecords.items())
assert raw[24:30]==old[24:30] and raw[42:old.index(b'GRUP')]==old[42:old.index(b'GRUP')]
proof={'records':len(snd),'preserved':len(oldRecords),'new':{}}
start(5.8)
for index,name in enumerate(extras):
    for channel in (0,1):
        for i,v in enumerate(sounds[name][channel]):track[channel][i+int((index*1.42+.08)*sr)]=v
    proof['new'][name]=dict(fid=hex(0x807+index),sha256=hashlib.sha256((folder/(name+'.wav')).read_bytes()).hexdigest())
write(w/'Accents.wav',track)
(w/'sounds.json').write_text(json.dumps(proof,indent=2),'utf8')
