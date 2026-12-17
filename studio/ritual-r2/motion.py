"""Derive an SE-safe game copy of the approved movement. Retime the authored prayer and landing without changing the character."""
from paths import *
from xml.etree import ElementTree as ET
import os,subprocess as sp, tempfile
sys.path.insert(0,os.environ['APPDATA']+'/Blender Foundation/Blender/5.2/scripts/addons/io_scene_nifly/hkx')
import anim_skyrim as hk

tool=Path('MO2_ROOT/plugins/preview_hkx/tools/hkxc.exe')
staged=qa/'PSQHenshinchu.hkx'
def decode(file):
    with tempfile.TemporaryDirectory(dir=qa) as target:
        dest=Path(target)/'converted.xml'
        sp.run([tool,'convert','-i',file,'-o',dest,'-v','xml'],check=True)
        return ET.parse(dest).getroot()
def param(o,name):
    p=o.find(f'./hkparam[@name="{name}"]')
    assert p is not None,name
    return p
def value(o,name):
    return (param(o,name).text or '').strip()
def typed(root,name):
    obj,=root.findall(f'.//hkobject[@class="{name}"]')
    return obj
def graph(file):
    xml=decode(file)
    clip,=[c for c in xml.findall('.//hkobject[@class="hkbClipGenerator"]')
        if value(c,'animationName').lower().replace('\\','/')=='animations/psqhenshinanim/psqhenshinchu.hkx']
    assert value(clip,'mode')=='MODE_SINGLE_PLAY'
    for field in ['cropStartAmountLocalTime','cropEndAmountLocalTime','startTime','enforcedDuration']:
        assert float(value(clip,field))==0
    assert float(value(clip,'playbackSpeed'))==1
    trigger=xml.find('.//hkobject[@name="'+value(clip,'triggers')+'"]')
    e,=param(trigger,'triggers').findall('./hkobject')
    assert value(e,'relativeToEndOfClip')=='true' and float(value(e,'localTime'))==-.05
    return dict(behavior=digest(file),name=value(clip,'animationName'),speed=1,loop=False,trim=0,exitAtSeconds=6.15)
def build(verify=False):
    source=play/'PSQHenshinChu.hkx'
    pose=json.loads(read(play/'pose.json'))
    assert digest(source)==pose['encoded']
    sys.path.insert(0,str(lab))
    import skeleton_io as rig, re
    np=rig.np
    template,frames=rig.load(source)
    assert template.num_frames==169 and template.num_tracks==97 and abs(template.duration-5.6)<.001
    marks=[(int(i),name) for i,name in re.findall(r'\{(\d+),"(PSQRose\w+)"\}',read(code/'MotionMarks.inl'))]
    assert len(marks)==10 and sorted(marks)==marks and len(set(marks))==10
    t=np.arange(187)/30.
    def ease(a,b):
        q=np.clip((t-a)/(b-a),0.,1.)
        return q*q*q*(10.+q*(-15.+6.*q))
    # Positive rate at every point. Extend real breathing, never duplicate the prayer frame.
    mapped=t-.46*ease(1.0,4.55)-.14*ease(4.55,6.20)
    assert np.min(np.diff(mapped))>.023 and abs(mapped[-1]-5.60)<.00001
    target=rig.sample(frames,mapped*30)
    temp=qa/'director.raw.hkx'
    template.annotations=[]
    rig.write_hkx(temp,template,target,30,marks)
    raw=temp.read_bytes()
    assert raw[0x10]==8 and raw[0x11]==1
    tables=hk._parse_hkx_sections(raw)
    d=tables['__data__']
    binding,=[d['offset']+offset for offset,klass in hk._parse_virtual_fixups(raw,d,tables['__classnames__']['offset']) if klass=='hkaAnimationBinding']
    # hk2010 x64 binding = referenced object + name + animation + 2 hkArray.
    # The writer left only the empty float-array capacity uninitialised.
    transform=binding+32
    _,size,capacity=struct.unpack_from('<QII',raw,transform)
    assert size==97 and capacity==0x80000000|size
    floats=transform+16
    assert struct.unpack_from('<QII',raw,floats)==(0,0,0)
    assert (floats-d['offset']) not in hk._parse_local_fixups(raw,d)
    fixed=bytearray(raw)
    struct.pack_into('<I',fixed,floats+12,0x80000000)
    assert [i for i,(a,b) in enumerate(zip(raw,fixed)) if a!=b]==[floats+15]
    if not verify:staged.write_bytes(fixed)
    assert staged.read_bytes()==fixed
    # Decoder 1: compare every position, quaternion, scale and annotation.
    a=hk.load_skyrim_animation(str(temp))
    b=hk.load_skyrim_animation(str(staged))
    assert len(a.tracks)==len(b.tracks)==97 and a.num_frames==b.num_frames==187
    assert a.track_to_bone_indices==b.track_to_bone_indices
    for x,y in zip(a.tracks,b.tracks):
        for key in ['translations','rotations','scales']:
            assert getattr(x,key)==getattr(y,key),key
    assert [(m.time,m.text) for m in a.annotations]==[(m.time,m.text) for m in b.annotations]
    # Decoder 2: require strict binary to XML conversion and inspect the exported graph.
    tree=decode(staged)
    clip=typed(tree,'hkaSplineCompressedAnimation')
    assert value(clip,'numFrames')=='187' and abs(float(value(clip,'duration'))-6.2)<1e-6
    assert value(clip,'numberOfTransformTracks')=='97'
    observed=[[round(float(value(e,'time'))*30),value(e,'text')] for e in clip.findall('.//hkparam[@name="annotations"]/hkobject')]
    assert observed==[list(x) for x in marks]
    bind=typed(tree,'hkaAnimationBinding')
    assert value(bind,'originalSkeletonName')=='NPC Root [Root]' and value(bind,'blendHint')=='NORMAL'
    assert list(map(int,value(bind,'transformTrackToBoneIndices').split()))==list(range(97))
    assert param(bind,'floatTrackToFloatSlotIndices').get('numelements')=='0'
    _,decoded=rig.load(staged)
    world=rig.fk(decoded)
    wrists=np.linalg.norm(world[:,38,:3]-world[:,39,:3],axis=-1)
    hands=wrists[(t>=.7)&(t<=4.55)]
    openTime=float(t[np.flatnonzero((t>4.55)&(wrists>hands.max()+1.))[0]])
    sole=float(rig.feet(world)[(t>=1.25)&(t<=4.20),:,2].min())
    speed=float(rig.ang(decoded[1:,:,3:],decoded[:-1,:,3:]).max()*30)
    angle=float(rig.ang(target[:,:,3:],decoded[:,:,3:]).max())
    error=float(np.linalg.norm(target[:,:,:3]-decoded[:,:,:3],axis=-1).max())
    assert 5.5<hands.min()<=hands.max()<10 and hands.max()-hands.min()<.1
    assert 4.55<openTime<4.95 and wrists.max()>85 and sole>0 and speed<620,(openTime,wrists.max(),sole,speed)
    assert angle<1. and error<.25,(angle,error)
    assert np.allclose(target[[0,-1],:,:3],frames[[0,-1],:,:3],atol=.0001)
    result=dict(source=digest(source),game=digest(staged),duration=6.2,frameCount=187,tracks=97,
        emptyArrayFlag=hex(floats+15),change="Monotonic re-time from R1 + DONT_DEALLOCATE empty float tracks",
        markers=observed,firstOpen=openTime,minSoleDuringPass=sole,heldWristMin=float(hands.min()),
        heldWristMax=float(hands.max()),maxJointSpeed=speed,maxAngularErrorDeg=angle,maxTranslationError=error,
        spread=float(wrists.max()),releaseAt=4.55,checkedWith=['PyNifly','hkxc'])
    if not verify:report(qa/'motion.json',result)
    assert json.loads(read(qa/'motion.json'))==result
    print('Motion: 97 x 187, 10 cues, strict readback PASS',openTime,speed,angle,error)
if __name__=='__main__':build('--verify' in sys.argv)
