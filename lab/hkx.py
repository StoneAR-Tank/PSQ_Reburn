"""Read both directions from real PSQ assets. No injection or game runtime."""
from pathlib import Path
import sys,json
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from patch_b02 import winner,hdir,B,base,D,sha
from anim50 import run,np
def main():
    result={}
    for k in ['PSQHenshinchu.hkx','PSQDisHenshinchu.HkX']:
        rel=hdir+k
        path='00_Core_Shared/Group002/'+rel
        new=B/'FOMOD'/path
        assert sha(new)==base[path]
        live=winner(rel)
        old,a=run(live)
        candidate,b=run(new)
        entry=k=='PSQHenshinchu.hkx'
        assert a.track_to_bone_indices==b.track_to_bone_indices
        for key in ('duration','frames','binding','marks','floatBinding','tracks'):
            assert old[key]==candidate[key],(key,old[key],candidate[key])
        assert candidate['tracks']==97 and candidate['duration']==(6.2 if entry else 2.5)
        assert candidate['frames']==(187 if entry else 76)
        assert candidate['binding']=='NPC Root [Root]'
        assert candidate['floatBinding']==(0,0,2147483648)
        marks=candidate['marks']
        assert marks==([[3,'PSQRoseLift'],[19,'PSQRosePrayer'],[37,'PSQRoseVeil'],[59,'PSQRoseDiadem'],
                      [83,'PSQRoseHeart'],[120,'PSQRoseHeel'],[126,'PSQRoseSeal'],[138,'PSQRoseOpen'],
                      [161,'PSQRoseMantle'],[183,'PSQRoseSettle']] if entry else [])
        maxDiff={}
        for key in ('rotations','translations','scales'):
            values=lambda f:np.array([getattr(x,key) for x in f.tracks],dtype=np.float64)
            u,v=values(a),values(b)
            assert u.shape==v.shape==(candidate['tracks'],candidate['frames'],4 if key=='rotations' else 3)
            maxDiff[key]=float(np.abs(u-v).max())
            assert maxDiff[key]==0
            if key=='rotations':
                assert np.abs(np.linalg.norm(v,axis=-1)-1).max()<.01
        x,y=live.read_bytes(),new.read_bytes()
        result[k]=dict(source=old,proposed=candidate,maxAbs=maxDiff,
                       fileByteDifferences=sum(a!=b for a,b in zip(x,y))+abs(len(x)-len(y)),
                       checkedSamples=candidate['tracks']*candidate['frames'])
    (D/'lab/runs/hkx.json').write_text(json.dumps(result,indent=2)+'\n','utf8')
    print('PASS two transformation clips, 97 tracks, 263 frames, 10 markers. Equal decoded curves, no ground-motion changes.')
if __name__=='__main__':main()
