"""Generate a new light, one-shot descriptor plugin and a shared event table."""
from paths import *
import wave,array
sys.path.insert(0,str(base))
from records import records
p=struct.pack
def u(n):return p('<I',n)
def text(t):return t.encode('ascii')+b'\0'
def sub(tag,b):return p('<4sH',tag.encode(),len(b))+b
def rec(tag,fid,buf,flags=0):return p('<4sIIIII',tag.encode(),len(buf),flags,fid,0,44)+buf
def build():
 # Keep all descriptor IDs and waveforms. Retime the authored attack
 # pre-roll in the controller, not by changing the descriptor order.
 stamps=dict(Oath=0.,Veil=.35,Crown=1.214,FootSeal=4.06,Mantle=4.58,Return=5.93)
 for k,t in enumerate([1.96,2.36,2.76,3.16,3.56,4.]):stamps['Bind'+str(k)]=round(t-.208,5)
 for k,t in enumerate([5.23,5.38,4.93,5.08,4.78,4.63]):stamps['Shatter'+str(k)]=round(t-.046,5)
 cues=[dict(r,at=stamps[r['cue']]) for r in mix['cues']]
 assert len(cues)==18 and len({r['cue'] for r in cues})==18
 header=sub('HEDR',p('<fII',1.7,len(cues)+1,0x800+len(cues)))+sub('CNAM',text('PSQ Reburn'))+sub('MAST',text('Skyrim.esm'))+sub('DATA',bytes(8))
 rows=[];grp=b''
 for i,c in enumerate(cues):
  name='Rose'+c['cue']
  # Use the actual 3D transformation route in Skyrim.esm (AudioCategorySFX,
  # SOMMono03000_verb). All 18 bespoke mono sources have independent IDs.
  # No vanilla sound or loop. Pitch variance would disturb the beat sequence.
  body=sub('EDID',text('PSQRC'+name))+sub('CNAM',u(0x1eef540a))+sub('GNAM',u(0x172A1))
  body+=sub('ANAM',text('fx\\psq\\coronation\\'+name+'.wav'))+sub('ONAM',u(0xF1B12))
  body+=sub('LNAM',u(0))+sub('BNAM',p('<BBBBH',0,0,128,0,265))
  grp+=rec('SNDR',0x1000800+i,body)
  bit=1<<int(name[-1]) if name[-1].isdigit() else 2 if c['cue']=='Mantle' else 0
  rows.append((c['at'],f'    {{ {c["at"]:.5f}f, 0x{0x800+i:x}, {bit}, "{c["cue"]}" }}'))
  shutil.copyfile(play/'sound/game'/(name+'.wav'),sound/(name+'.wav'))
 esp=data/'PSQ Rose Coronation.esp'
 raw=rec('TES4',0,header,0x200)+p('<4sI4sIII',b'GRUP',24+len(grp),b'SNDR',0,0,0)+grp
 esp.write_bytes(raw)
 save(code/'Cues.inl',',\n'.join(s for _,s in sorted(rows)))
 assert read(code/'Cues.inl').strip()==',\n'.join(s for _,s in sorted(rows)).strip()
 check=esp.read_bytes()
 assert check[:4]==b'TES4' and check[8:12]==u(0x200) and check.count(b'MAST')==1
 sounds=dict(records(check,0,len(check)))
 assert list(sounds)==list(range(0x1000800,0x1000812))
 reportRows=[]
 for i,fields in sounds.items():
  d=dict(fields)
  path=data/'sound'/d[b'ANAM'][:-1].decode()
  c=cues[i-0x1000800]
  assert d[b'LNAM']==u(0) and d[b'ONAM']==u(0xF1B12) and d[b'GNAM']==u(0x172A1)
  with wave.open(str(path),'rb') as inp:
   assert inp.getparams()[:3]==(1,2,44100) and inp.getnframes()==c['samples']
   samples=array.array('h',inp.readframes(inp.getnframes()))
   assert max(map(abs,samples))<30120 and abs(samples[-1])<170 and abs(samples[0])<550
   reportRows.append(dict(edid=d[b'EDID'][:-1].decode(),id=hex(i),cue=c['cue'],peak=max(map(abs,samples)),start=c['at'],samples=len(samples)))
 report(qa/'sound.json',dict(esp=digest(esp),records=reportRows))
 print('18 x mono 44100 / SNDR + light ESP, no overrides')
if __name__=='__main__':build()
