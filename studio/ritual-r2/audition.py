"""Read back the actual scheduled WAVs, no game, no playback, no unrelated files."""
from paths import *
import wave,re
sys.path.append('PROGRAM_FILES/Blender Foundation/Blender 5.2/5.2/python/lib/site-packages')
import numpy as np
def getwav(file,rate,channels):
 with wave.open(str(file)) as w:
  assert (w.getframerate(),w.getsampwidth(),w.getnchannels())==(rate,2,channels)
  s=np.frombuffer(w.readframes(w.getnframes()),'<i2').astype(float)/32768.
  assert np.max(np.abs(s))<1
  return s.reshape((-1,channels))
def stereo(file,x):
 # The files represent one listener at the source. No simulated mix category attenuation.
 res=np.interp(np.arange(384000)*44100/48000,np.arange(len(x)),x)
 with wave.open(str(file),'w') as w:
  w.setparams((2,2,48000,len(res),'NONE','none'))
  w.writeframes(np.repeat(np.round(res*32767),2).astype('<i2').tobytes())
def db(a):return round(float(20*np.log10(max(a,1e-10))),3)
def diagnostics():
 source=read(code/'Cues.inl')
 rows=re.findall(r'\{\s*([\d.]+)f, (0x[0-9a-f]+), (\d+), "(\w+)"',source)
 checks=json.loads(read(qa/'sound.json'))
 assert len(rows)==18
 cells=[]
 for t,form,bits,name in rows:
  meta=next(v for v in checks['records'] if v['cue']==name)
  assert int(meta['id'],16)==0x1000000+int(form,16) and abs(meta['start']-float(t))<1e-5
  raw=getwav(sound/('Rose'+name+'.wav'),44100,1)[:,0]
  assert len(raw)==meta['samples'] and abs(raw[-1])<.002
  cells.append((float(t),int(bits),name,raw))
 normal=[];late=[]
 # Mix the exact dispatch stamps exported by production Director/Session
 # replay. Do not assume a nominal strike for a mesh that has not attached.
 schedules=read(qa/'directed-audio.tsv').splitlines()
 assert len(schedules)==1920
 reverse=[]
 for row in schedules:
    ready,fps,mask,*schedule=map(float,row.split())
    fps,mask=int(fps),int(mask)
    rows=normal if ready<2 else late
    assert len(schedule)==len(cells)==18
    wings=bool(mask&2)
    x=np.zeros(round(10*44100));fired=[]
    for (base_t,bits,name,raw),t in zip(cells,schedule):
     if bits and not (mask&bits):
      assert t<0
      continue
     assert t>=0
     fired.append(name)
     k=round(44100*(.6+t))
     n=len(raw);assert n+k<=len(x),(name,t,n)
     x[k:k+n]+=raw[:n]*(1. if not wings and name=='Shatter2' else .8)
    assert len(fired)==5+2*mask.bit_count()+int(wings)
    assert abs(x).max()<.9 and abs(x[-50:]).max()<.001,(ready,mask,fps,abs(x).max(),abs(x[-50:]).max())
    rows.append(dict(attachedMs=round(1000*ready),mask=mask,fps=fps,wings=wings,hits=len(fired),samplePeakDBFS=db(abs(x).max()),rmsDBFS=db(np.sqrt((x*x).mean()))))
    if ready<2 and fps==60 and mask in (61,63):stereo(qa/('game.wav' if wings else 'game_bare.wav'),x)
 for fps in (15,24,30,45,60,90,120,144,240):
    x=np.zeros(round(10*44100))
    for name,t in [('Veil',.04),('Shatter0',.48),('Return',1.60)]:
        raw=next(a for _,_,n,a in cells if n==name)
        k=round(44100*(.6+math.ceil(fps*t)/fps))
        x[k:k+len(raw)]+=.80*raw
    assert abs(x).max()<.9
    reverse.append(dict(fps=fps,peak=db(abs(x).max())))
    if fps==60:stereo(qa/'exit.wav',x)
 rows=normal+late
 mastered=getwav(play/'ritual.wav',48000,2)
 combine=sum(getwav(p,48000,2) for p in (play/'sound').glob('*.wav'))
 error=db(abs(combine-mastered).max())
 assert error < -65 and len(mastered)==384000
 report(qa/'audition.json',dict(peakStemSumErrorDB=error,receipts=normal,lateReceipts=late,returns=reverse))
 print('Master stem null peak',error,'dBFS. 18 game tracks,',len(rows),'mixes, worst sample peak',max(r['samplePeakDBFS'] for r in rows),'dBFS')
if __name__=='__main__':diagnostics()
