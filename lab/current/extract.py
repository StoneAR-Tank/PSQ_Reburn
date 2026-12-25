# Extract the exact production functions into the isolated test build.
from pathlib import Path
import hashlib
d=Path.cwd()
N=d/'main/native'
T=d/'validation'
src=N/'CoronationRun.inc'
s=src.read_text(encoding='utf-8')
fragment=s[s.index('struct Live {'):s.rfind('}')].strip()
for v in ['morph.frame(p,host,timing.local);','run.morph.begin(j,p,p->Get3D(false),true);','owner->morph.end','live->morph.rebind']:
    assert v in fragment
# The full morph is compiled separately into morph-lab.exe against realistic
# dummy RaceMenu and Ni objects. The existing clock/ownership lab has no NIF.
stub=r'''
struct PrayerB04 {void frame(Player*,AV*,float,bool,const auto&){} void release(bool){}};
struct MorphPerformance50 {
    void fitWindow(bool){}
    struct {void invalidate(){}} topology;
    bool boundary{};
    struct {bool hold(float)const{return false;}} admit;
    void wake(){}
    void begin(Job&,Player*,AV*,bool){}
    void frame(Player*,AV*,float){}
    void end(Key,bool,bool,float){}
    void rebind(Player*,AV*,float){}
};
static void reconcile50(Key){}
static struct {void reset(){}} lateBody50;
'''
assert fragment.count('#include "MorphBoundary50.inc"')==1
(d/'validation/RunUnderTest.inc').write_text(stub+fragment.replace('#include "MorphBoundary50.inc"','')+'\n',encoding='utf8',newline='\n')
# Keep the light lab and the full ASan harness on the same live bodies.
for label,filename,begin,end in [
    ('Task','AppearanceTasks22.inc','struct Task {','struct Job;'),
    ('Prepare','CoronationFast.inc','static Task prepare52(','\n}\nnamespace appearance22'),
    ('Leaf','CoronationCloth.inc','static void project(','struct Wardrobe {'),
    ('Wardrobe','CoronationCloth.inc','struct Wardrobe {','}'),
    ('Audio','CoronationView.inc','struct Audio {','static void move(')]:
    code=(src.parent/filename).read_text('utf-8')
    if label=='Leaf':
        # These old engine fixtures exercise the live non-geometry fallback.
        # The skinned surface, seams and GPU path have dedicated Atelier tests.
        surface=(N/'atelier/SurfacePass.inc').read_text('utf8')
        reveal=surface[surface.index('    void reveal()'):surface.index('    bool conceal()')]
        code=code.replace('#include "atelier/BodyLight.inc"','')
        code=code.replace('#include "atelier/SurfacePass.inc"',reveal+"""
    bool readOnly{},proxy{},waistLight{};float warmAt{};
    struct {void reset(){}} read;
    bool divide(auto*){return false;}
    void play(auto*,float t,float at,const rc::Director& d){apply(t,at,&d);}
""")
    f=d/'validation'/(label+'UnderTest.inc')
    f.write_text(code[code.index(begin):code.rindex(end)].rstrip()+'\n',encoding='utf8',newline='\n')
print('Fresh controller fixture from' ,hashlib.sha256(src.read_bytes()).hexdigest())

catalog=(N/'GameplayFlow.inc').read_text('utf8')
(T/'inkcatalog.inc').write_text(catalog[catalog.index('std::string InkFileV5'):catalog.index('RE::BSFixedString TattooTexture')],'utf8')
src=(N/'TattooPaint22.inc').read_text('utf8')
assert 'const String texture{std::string(a.texture)},label{std::string(a.node)};' in src
def extract(a,b):return src[src.index(a):src.index(b,src.index(a))]
(T/'overlay.inc').write_text(extract('    Task exclusive','    // Snapshot StorageUtil')+extract('    Task release','    Task draw(bool')+extract('    bool confirmedBuiltin18','\n};\nbool EmptyTexture'),'utf8')
(T/'player.inc').write_text(extract('Task PlayerSlot','void Invalidate')+extract('Task RecoverInk','Task PaintFrame40'),'utf8')
