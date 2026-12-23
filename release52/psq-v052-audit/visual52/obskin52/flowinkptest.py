from pathlib import Path
import os,sys
root=Path.cwd()
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
r=Path('../src52').resolve()
N=root/'flow52/sexlab/sexlab/native'
T=root/'flow52/ptests'
T.mkdir(exist_ok=True)
s=(r/'lab/current/extract.py').read_text('utf8')
exec('\n'.join(s.splitlines()[43:48]))
s=(r/'lab/current/overlay-test.cpp').read_text('utf8')
src=(N/'GameplayFlow.inc').read_text('utf8')
part=src[src.index('std::string InkFileV5'):src.index('RE::BSFixedString TattooTexture')]
s=s.replace('struct Overlay:PaintData{','#include "ScarletPolicy.h"\n'+part+'struct Overlay:PaintData{').replace('String node,prefix;bool female;','String node,prefix;bool female;int inkIndex=0;').replace(',"Body",5).await_resume()',',"Body",5).await_resume()')
s=s.replace('0,1,"Body",5).await_resume()', '0,1,"Body",5,"PSQ/body.dds").await_resume()')
s='namespace inkPulse::flow{void drop(const std::string&){} }\n'+s if False else s.replace('struct Overlay:PaintData{','namespace inkPulse::flow{void drop(const std::string&){} }\nstruct Overlay:PaintData{')
test=r'''
    static_assert(!psq::scarlet::validMark(19)&&psq::scarlet::validMark(20));
    external33::enabled=false;
    for(int area:{1,3}){
        Job user; PaintPass40 world;
        world.limit=5;
        String a=area==1?"Hands":"Face",original=area==1?"PSQ/Overlays/hand_0.dds":"PSQ/Overlays/face_0.dds";
        String name="PSQ_Builtin"+a;
        String top=a+" [Ovl4]";
        world.material[top]="existing.dds";
        Overlay part{{user,world},a+" [Ovl2]",name,true,area==1?3:2};
        for(int rank:{1,2,3,4,5,6,7,8,9,10,9,4,3,2,1,10}){
            auto path=InkRegionV5(area,rank);
            bool use=(psq::scarlet::inkMaskV5(rank)&(1<<area))!=0;
            assert(use==!path.empty());
            assert(TattooCatalogPath(20,rank,false)==std::format(R"(PSQ\Overlays\InkV5\Rank{:02}.dds)",rank));
            assert(TattooCatalogPath(20,rank,true).empty());
            assert(TattooCatalogPath(0,rank,false)==TattooCatalogPath(8+rank,1,false));
            if(use)assert(path==InkFileV5(area==1?"Hand":"Face",area==1?(rank<=3?2:4):(rank<=4?3:rank)));
            auto result=part.drawBuiltin(use,use?path:original,0,1,a.c_str(),2,original).await_resume();
            assert(result>=0);
            assert(world.material[top]=="existing.dds");
            if(use){
                assert(part.node==a+" [Ovl3]");
                assert(part.read(attributes[0]).str==path);
            }else assert(!world.db.contains(name+"_Active") && !world.db.contains(name+"_InkPath"));
        }
        assert(part.drawBuiltin(true,original,0,1,a.c_str(),2,original).await_resume()==1);
        assert(part.read(attributes[0]).str==original);
        part.write(attributes[0],Text("player.dds"));
        part.drawBuiltin(false,original,0,1,a.c_str(),2,original).await_resume();
        assert(part.read(attributes[0]).str=="player.dds");
        assert(!world.db.contains(name+"_Active"));
    }
    external33::enabled=true;
    puts("PASS Native V5 upgrade/downgrade/legacy/release/foreign ownership without SlaveTats");
'''
s=s.replace('int main(){','int main(){'+test)
assert 'PASS Native V5' in s
(T/'v5.cpp').write_text(s,'utf8')
run('cl','/nologo','/EHsc','/utf-8','/std:c++latest','/Zc:preprocessor','/I.','/I'+str(N),'v5.cpp','/Fe:test.exe',cwd=T)
run(T/'test.exe',cwd=T,timeout=20)
