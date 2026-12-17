import os,sys
if os.getenv('PSQ_NUMPY'):sys.path.append(os.environ['PSQ_NUMPY'])
import numpy as np,wave
from pathlib import Path
sr=48000
rng=np.random.default_rng(951)
base=np.zeros((sr*12,2))
out=[]
for style in range(3):
 x=base*.86
 def place(t,y,pan):
  for delay,amp in [(0,1),(.035,.17),(.079,.086),(.131,.05),(.213,.04)]:
   k=round(sr*(t+delay));n=min(len(y),len(x)-k)
   x[k:k+n]+=amp*y[:n,None]*np.array([1-pan,1+pan])
 def sweep(at,d,f0,f1,g,pan,release=0):
  t=np.arange(round(sr*d))/sr;u=t/d
  phase=2*np.pi*np.cumsum(f1+(f0-f1)*np.exp(-u*6))/sr
  place(at,g*(np.sin(phase)+.27*np.sin(2.016*phase)+.13*np.sin(3.03*phase))*np.minimum(t/.008,1)*np.exp(-u*5)*(1-u),pan)
 def air(at,d,hz,amp,pan,sharp):
  t=np.arange(round(sr*d))/sr; u=t/d
  f=np.fft.rfftfreq(len(t),1/sr)
  y=np.fft.irfft(np.fft.rfft(rng.standard_normal(len(t)))*np.exp(-.5*((f-hz)/(.47*hz))**2),n=len(t))
  place(at,amp*y/y.std()*np.sin(np.pi*u)**sharp,pan)
 for rev,at in [(False,5.32),(True,8.04)]:
  g=.72 if rev else 1
  sweep(at+.36,1.46,[140,113,236][style],[47,35,81][style],.21*g,0)
  air(at-.14,1.1,[390,195,710][style],.042*g,0,3)
  for side in [-1,1]:
   for j in range([19,5,7][style]):
    q=j/[18,4,6][style]
    t=at+.67*q+rng.uniform(-.026,.026)
    pan=side*(.12+.61*(1-q if rev else q))
    air(t,[.165,.28,.11][style],rng.uniform(.77,1.23)*[2900,480,3900][style],[.013,.03,.009][style]*g,pan,4)
    if style==1:sweep(t+.01,.26,249,83,.063*g,pan)
    if style==2:
     for n in [1,2.64,4.17]:sweep(t,.62,451*n,444*n,.035*g/n,pan)
    if j%3==1:sweep(t+.124,.71,1760*(1+q*.5),1700*(1+q*.5),.011*g,pan)
 wing=x.copy();x.fill(0)
 for at in [2.83,9.04]:
  air(at,.66,900,.024,.1,2)
  sweep(at+.18,.82,187,63,.087,0)
 for tick,loud in [(.44,.11),(1.11,.14),(1.76,.075),(6.51,.123),(9.66,.094)]:
  sweep(tick,.66,169,54,loud,0)
  for side in [-1,1]:
   air(tick-.071,.223,1780,.012,side*.68,2)
   for k,f in enumerate([587,880,1174]):
    sweep(tick+.022*k,.61,1.006*f,f,.014/(1+k),side*.57)
 out.append((wing,x.copy()))
folder=Path('Data/sound/fx/psq/aura51')
folder.mkdir(parents=True,exist_ok=True)
def emit(name,x,a,b):
 y=x[round(a*sr):round(b*sr)].mean(axis=1)
 z=np.interp(np.arange(round(len(y)*44100/sr))*sr/44100,np.arange(len(y)),y)
 z[:220]*=np.linspace(0,1,220);z[-4000:]*=np.linspace(1,0,4000)
 with wave.open(str(folder/(name+'.wav')),'wb') as f:
  f.setparams((1,2,44100,0,'NONE',''));f.writeframes(np.rint(z*(21000/max(abs(z)))).astype('<i2').tobytes())
for i,n in enumerate(['Feather','Bat','Static']):
 emit(n+'In',out[i][0],5.18,7.46)
 emit(n+'Out',out[i][0],7.90,10.29)
emit('InkIn',out[0][1],.37,7.46)
emit('InkOut',out[0][1],7.90,10.66)
