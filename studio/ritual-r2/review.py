"""Offline #479 clothing-only render. The game, its DLL and MO2 never run."""
from paths import *
import profile_audit as profile
from package import destination,qaout
import csv,subprocess as sp,wave,os
sys.path.insert(0,str(lab))
import skeleton_io as rig
np=rig.np
cache=qa/'review'
cache.mkdir(exist_ok=True)
(cache/'frames').mkdir(exist_ok=True)
blender='PROGRAM_FILES/Blender Foundation/Blender 5.2/blender.exe'
def run(*a,log=None):
    with (cache/log).open('wb') if log else open(os.devnull,'wb') as fd:
        p=sp.run(a,cwd=here,stdout=fd if log else None,stderr=sp.STDOUT if log else None)
    if p.returncode:
        if log:print((cache/log).read_text('utf8',errors='replace')[-1450:])
        p.check_returncode()
def prepare():
    src=here.parent/'ritual-universal/validation/rose-visibility-20261214/live-meshes.json'
    c=profile.mo.context()
    recs=json.loads(read(src));allowed=[];models=[];textures={}
    wardrobe={'horns':(0,['TR9DMSuccuCle:2','TR9DMSuccuCle:1']),
      'gloves':(3,['Arms','Straps','Gloves','Glow']),'corsetnowings':(2,['Corset']),
      'stockingsandheels':(5,['Stocking','Lace','Boots']),'tail':(4,['Tail']),
      'gala_dressg':(2,['8_dress','8_belt_chain','8_belt_frame','8_belt_gem','8_belt_gem2'])}
    for r in recs:
        n=Path(r['relative']).stem.lower()
        if not n.endswith('_1') or n[:-2] not in wardrobe:continue
        live=profile.mo.providers(r['relative'],c)
        assert Path(live[0]['path']).samefile(r['path']),n
        zone,part=wardrobe[n[:-2]]
        pieces={}
        for shape in r['shapes']:
            if shape['name'] not in part:continue
            name=shape['name']
            allowed.append(name)
            k=4 if 'belt' in name else zone
            pieces[name]=[k,int(n.startswith('gala')),-1]
            diffuse=shape['diffuse'].replace('\\','/').lower()
            tex=profile.mo.providers(diffuse,c)
            assert tex,diffuse
            textures[diffuse]=tex[0]['path']
        models.append(dict(path=r['path'],pieces=pieces))
    assert len(allowed)==16
    models.append(dict(path=str(mesh/'Rosette.nif'),pieces={'RC'+r['shape']:[-1,0,r['index']] for r in json.loads(read(qa/'mesh.json'))['shapes']}))
    report(cache/'input.json',dict(models=models,allowed=allowed,bones=rig.sk.bones,textures=textures,art=str(data/'textures/PSQ/Coronation/Vellum.dds')))
    run(blender,'-b','--factory-startup','-t','2','--python-exit-code','2','-P','review_mesh.py',log='mesh.log')
def rotation(q):
    q=rig.unit(q)
    basis=np.eye(3)
    return np.stack([rig.apply(q,np.broadcast_to(axis,q.shape[:-1]+(3,))) for axis in basis],-1)
def animation(samples,count):
    fk=rig.fk(rig.sample(samples,np.arange(count)*.5))
    rest=rig.fk(rig.rest); assert len(rest)==116
    r=rotation(fk[...,3:])@np.swapaxes(rotation(rest[...,3:]),-1,-2)
    shift=fk[...,:3]-np.einsum('tnij,nj->tni',r,rest[:,:3])
    bones=np.concatenate([r,shift[...,None]],-1)
    names=['NPC Head [Head]','NPC Spine1 [Spn1]','NPC Spine2 [Spn2]','NPC L Hand [LHnd]','NPC R Hand [RHnd]','NPC Pelvis [Pelv]','NPC L Foot [Lft ]','NPC R Foot [Rft ]','NPC L Calf [LClf]','NPC R Calf [RClf]','NPC L UpperArm [LUar]','NPC R UpperArm [RUar]']
    ids=[rig.sk.bones.index(n) for n in names]
    observed=fk[:,ids,:3]
    assert bones.shape==(count,116,3,4) and np.isfinite(bones).all()
    return bones,observed
def exporting():
    geometry=json.loads(read(cache/'geometry.json'))
    with (cache/'mesh.bin').open('wb') as dst:
        dst.write(struct.pack('<I',len(geometry)))
        for sh in geometry:
            tex=sh['texture'].encode('utf8')
            dst.write(struct.pack('<iiiifIII',sh['group'],sh['old'],sh['fx'],int(sh['cut']),sh['alpha'],sh['vertexCount'],sh['indices'],len(tex)))
            dst.write(tex)
        dst.write((cache/'vertices.bin').read_bytes())
    _,samples=rig.load(qa/'PSQHenshinchu.hkx')
    bones,observed=animation(samples,373)
    def tsv(name):
        with (qa/name).open(encoding='utf8') as f:return [r for r in csv.DictReader(f,delimiter='\t') if r['owner']=='479']
    receipt=tsv('contact-clock.tsv')
    assert len(receipt)>=373
    with (cache/'play.bin').open('wb') as d:
        vals=[float('inf')]*12
        for row in tsv('visibility-replay.tsv'):
            if row['fps']=='60':
                ix=int(row['mask']).bit_length()-1
                vals[2*ix:2*ix+2]=[float(row['firstMs'])*.001,float(row['burstMs'])*.001]
        d.write(struct.pack('<12f',*vals))
        for f in range(373):
            t=receipt[f]
            assert int(t['frame'])==f
            d.write(bones[f].astype('<f4').tobytes())
            d.write(observed[f].astype('<f4').tobytes())
            d.write(struct.pack('<fIIIII',float(t['t']),*[int(t[z]) for z in ['present','assigned','lit','visible','expired']]))
            d.write(struct.pack('<36f',*[float(t[k+str(n)]) for k in ['contact','launch','shatter','opacity','edge','hidden'] for n in range(6)]))
        print('Read 373 x 116 HDR pose timeline. Wrist / Head',observed[163,[3,0]].round(2).tolist(),vals)
    # 0.600 s lead + 6.200 s cast + 2.200 s audio tail.
    n=44100*9
    x=np.zeros(n,dtype=float)
    count=0
    for line in read(qa/'contact-audio.tsv').splitlines():
        owner,frame,_,cue=line.split('\t')
        if owner!='479':continue
        start=int(frame)*735+26460
        with wave.open(str(sound/('Rose'+cue+'.wav')),'rb') as f:
            assert f.getnchannels()==1 and f.getframerate()==44100
            y=np.frombuffer(f.readframes(f.getnframes()),dtype='<i2').astype(float)
        x[start:start+len(y)]+=y*(1 if cue=='Shatter2' else .80)
        count+=1
    assert count==15 and np.max(np.abs(x))<32000
    with wave.open(str(cache/'watch.wav'),'wb') as f:
        f.setnchannels(2);f.setsampwidth(2);f.setframerate(44100)
        f.writeframes(np.repeat(x.astype('<i2'),2).tobytes())
def release_clip():
    inputs=list((qa/'fomod').rglob('PSQDisHenshinchu.hkx'))
    assert inputs and all(digest(f)==json.loads(read(qa/'wiring.json'))['exitHKX'] for f in inputs)
    anim,samples=rig.load(inputs[0])
    assert len(samples)==61 and abs(anim.duration-2.)<1e-5
    # The exit animation is unchanged. Hold the last sample for the trailing FX only.
    bones,mount=animation(samples,154)
    with (cache/'reverse.bin').open('wb') as out:
        for i in range(154):
            out.write(bones[i].astype('<f4').tobytes())
            out.write(mount[i].astype('<f4').tobytes())
            out.write(struct.pack('<f',i/60))
            out.write(bytes(5*4+36*4))
    (cache/'return-frames').mkdir(exist_ok=True)
    n=44100*9//2;x=np.zeros(n,dtype=float)
    cues=['Veil','Shatter0','Return']
    for t,cue in zip((.04,.48,1.60),cues):
        start=26460+math.ceil(t*60)*735
        with wave.open(str(sound/('Rose'+cue+'.wav')),'rb') as f:
            y=np.frombuffer(f.readframes(f.getnframes()),dtype='<i2').astype(float)
        assert len(y)+start<n
        x[start:start+len(y)]+=.80*y
    assert np.abs(x).max()<32000
    with wave.open(str(cache/'resolve.wav'),'wb') as f:
        f.setnchannels(2);f.setsampwidth(2);f.setframerate(44100)
        f.writeframes(np.repeat(x.astype('<i2'),2).tobytes())
movie=destination/'R2-wardrobe-replay.mp4'
reverse=destination/'R2-return-replay.mp4'
def verify_movie(write=False,back=False):
    seconds=4.5 if back else 9
    artifact=reverse if back else movie
    audit=qaout/('return-preview.json' if back else 'preview.json')
    def atoms(raw):
        pos=0
        while pos<len(raw):
            sz,k=struct.unpack('>I4s',raw[pos:pos+8]);hdr=8
            if sz==1:sz=struct.unpack('>Q',raw[pos+8:pos+16])[0];hdr=16
            if sz==0:sz=len(raw)-pos
            assert hdr<=sz<=len(raw)-pos
            yield k,raw[pos+hdr:pos+sz]
            pos+=sz
    def child(raw,k):
        return next(v for a,v in atoms(raw) if k==a)
    moov=child(artifact.read_bytes(),b'moov')
    tracks={}
    for k,trak in atoms(moov):
        if k!=b'trak':continue
        media=child(trak,b'mdia');h=child(media,b'mdhd')
        kind=child(media,b'hdlr')[8:12].decode()
        rate,duration=struct.unpack('>IQ',h[20:32]) if h[0] else struct.unpack('>II',h[12:20])
        index=child(child(media,b'minf'),b'stbl')
        count=struct.unpack('>I',child(index,b'stsz')[8:12])[0]
        dsc=child(index,b'stsd');fmt=dsc[12:16].decode()
        tracks[kind]={'codec':fmt,'timebase':rate,'seconds':duration/rate,'samples':count}
        if kind=='vide':
            w,h=struct.unpack('>HH',dsc[40:44])
            assert (w,h)==(1920,1080) and count==round(seconds*60) and duration==seconds*rate and fmt=='avc1',(w,h,tracks)
            tracks[kind].update(width=w,height=h,fps=60)
        else:
            assert kind=='soun' and fmt=='mp4a' and seconds-.02<=duration/rate<seconds+.10 and count>seconds*39
    assert len(tracks)==2
    if back:
        tracks['exitMotion']={'sha256':json.loads(read(qa/'wiring.json'))['exitHKX'],'frames':61,'fps':30,'tail':'hold 0.55 for final glow'}
    proof={'type':'Offline clothing timing replay / modeled attachment and shading. No game capture.',
      'owner':None if back else 479,'rootSamples':154 if back else 373,'skinBones':116,'shapes':121,'lead':.6,'tail':1.35 if back else 2.2,'gameTested':False,
      'inputSha256':{f.name:digest(f) for f in [qa/'contact-clock.tsv',qa/'contact-audio.tsv',qa/'visibility-replay.tsv',qa/'PSQHenshinchu.hkx',sound/'RoseShatter2.wav',mesh/'Rosette.nif',data/'textures/PSQ/Coronation/Afterglow.dds',cache/'play.bin',cache/'mesh.bin',cache/'watch.wav',*sorted(here.glob('review*.*')),code/'Rosette.h',code/'Coronation.h',code/'RoseAdapter.h']},
      'sha256':digest(artifact),'bytes':artifact.stat().st_size,'streams':tracks}
    if back:
        proof['inputSha256'].update({f.name:digest(f) for f in (cache/'reverse.bin',cache/'resolve.wav')})
        proof['assumedRestoreSeconds']=1.20
    if write:report(audit,proof)
    else:assert proof==json.loads(read(audit))
    print(artifact.name,tracks,proof['sha256'])
def render():
    release_clip()
    run(here/'review.cmd')
    for back in [False,True]:
        folder,artifact,audio=('return-frames',reverse,'resolve.wav') if back else ('frames',movie,'watch.wav')
        run(cache/'renderer.exe',*(['--return'] if back else []),log=folder+'-render.log')
        run(blender,'-b','-t','5','--factory-startup','--python-exit-code','2','-P','review_mux.py','--',cache/folder,artifact,cache/audio,log=folder+'-mux.log')
        verify_movie(True,back)
if __name__=='__main__':
    if '--extract' in sys.argv:prepare()
    if '--export' in sys.argv:exporting()
    if '--movie' in sys.argv:render()
    if '--verify' in sys.argv:verify_movie();verify_movie(back=True)
