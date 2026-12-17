"""Rebuild studio, isolated stems and game-mono reference on a 12 s timeline."""
from inputs import *
import re,wave
SR=48000
COUNT=12*SR
code=RELEASE.parent/'sexlab/native'
raw=(code/'Cues.inl').read_text('utf8')
cues=re.findall(r'\{\s*([\d.]+)f, (0x[0-9a-f]+), (\d+), "(\w+)"',raw)
assert len(cues)==18
back=(code/'CoronationRun.inc').read_text('utf8')
assert 'times{.04f,.48f,1.60f}' in back and 'forms{0x801u,0x80au,0x811u}' in back
stem_names=['Oath','Veil','Crown','Bind','FootSeal','Shatter','Mantle','Return']
files=['01-Oath','02-Veil','03-Crown','04-Bind','05-Seal','06-Shatter','07-Wings','08-Landing']
def wavread(p):
    with wave.open(str(p),'rb') as w:
        assert w.getnchannels()==1 and w.getsampwidth()==2 and w.getframerate()==44100
        x=np.frombuffer(w.readframes(w.getnframes()),'<i2').astype(float)/32768.
    # Fractional 160:147 windowed sinc. Cache polyphase coefficients per source.
    q=np.arange(int(len(x)*160/147))
    phases=(q*147)%160
    p=np.arange(160)[:,None]/160
    kernel=np.arange(-12,13)[None,:]-p
    kernel=np.sinc(kernel)*np.sinc(kernel/13)
    kernel/=kernel.sum(1,keepdims=True)
    ix=q*147//160
    return sum(x[np.clip(ix+k,0,len(x)-1)]*kernel[phases,k+12] for k in range(-12,13))
def save(fn,x):
    assert x.shape==(COUNT,2) and np.all(np.isfinite(x)) and np.abs(x).max()<.999
    with wave.open(str(ROOT/(fn+'.wav')),'wb') as f:
        f.setparams((2,2,SR,0,'NONE','not compressed'))
        f.writeframes(np.rint(32767*x).astype('<i2').tobytes())
def render():
    bank={name:wavread(SFX/('Rose'+name+'.wav')) for _,_,_,name in cues}
    script=[(.60+float(t),name,int(mask)) for t,_,mask,name in cues]
    script.extend([(8.04,'Veil',0),(8.48,'Shatter0',0),(9.60,'Return',0)])
    stems=np.zeros((8,COUNT,2))
    raw=np.zeros((2,COUNT))
    for i,(t,name,mask) in enumerate(script):
        j=stem_names.index(name.rstrip('012345'))
        src=bank[name]
        # Game cue sample and a small stereo early-reflection pair for the stage.
        k=round(t*SR)
        amplitude=.8 if i<18 else .75
        pan=math.sin(i*2.399963)*(.18 if j in (3,5,6) else .05)
        for ch,d in enumerate([-1.,1.]):
            for lag,gain in ((0,.93+d*pan),(.019+d*.004,.084),(.043-d*.009,.058),(.089+d*.009,.041)):
                start=k+round(lag*SR)
                n=min(len(src),COUNT-start)
                stems[j,start:start+n,ch]+=amplitude*gain*src[:n]
        k=round(math.ceil(t*60-1e-6)*SR/60)
        n=min(len(src),COUNT-k)
        for z in (0,1):
            if z and mask&2:continue
            raw[z,k:k+n]+=src[:n]*(1. if z and name=='Shatter2' else .8)
    fade=np.clip((np.arange(COUNT)[::-1]/SR)/.28,0,1)
    atten=fade**2*(3-2*fade)
    stems*=atten[None,:,None]
    raw*=atten[None,:]
    dry=stems.sum(axis=0)
    naked=dry-stems[6]
    # Keep the alternate mix on the same listening level.
    gn=.851/max(abs(dry).max(),abs(naked).max(),abs(stems).max())
    save('ritual',dry*gn)
    save('noWings',naked*gn)
    for j,f in enumerate(files):save('sound/'+f,stems[j]*gn)
    mono=raw*(.85/abs(raw).max())
    for j,f in enumerate(['game','game_bare']):save(f,np.repeat(mono[j,:,None],2,axis=1))
    print('rehearsal stereo, 12.0 s',round(20*np.log10(np.abs(dry*gn).max()),3),'dBFS')
    print('in & out RMS',[round(10*np.log10(np.mean((x*gn)**2)),2) for x in (dry[SR:7*SR],dry[8*SR:11*SR])])
    (ROOT/'cues.json').write_text(json.dumps(script,indent=2),'utf8')
if __name__=='__main__':render()
