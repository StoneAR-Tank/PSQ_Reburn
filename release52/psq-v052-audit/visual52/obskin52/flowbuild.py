from pathlib import Path
import sys,os,shutil
r=Path.cwd()
def edit(f,a,b,n=1):
 p=folder/'main/native'/f
 s=p.read_bytes();assert s.count(a.encode())==n,(f,a,s.count(a.encode()))
 p.write_bytes(s.replace(a.encode(),b.encode()))
def patch():
 edit('PSQAppearance.cpp','std::atomic_bool transformOnly{};',"""std::atomic_bool transformOnly{};
std::atomic_bool flowOn{true};
constexpr auto flowRecord='V5FL';""")
 edit('InkPulse.inc','void schedule(std::uint64_t n)noexcept{','void schedule(std::uint64_t n)noexcept{')
 with (folder/'main/native/InkPulse.inc').open('ab') as f:f.write(b'\n'+(r/'FlowV5.inc').read_bytes())
 f='PotionPanel42.inc'
 edit(f,'    dsr52::reset();','    tattooVisibility42::flowOn=true;\n    dsr52::reset();')
 edit(f,'    const auto ds=dsr52::get();','''    if(!tattooVisibility42::flowOn && !serialization->WriteRecord(tattooVisibility42::flowRecord,1,std::uint8_t{0}))
        SKSE::log::warn("[PSQ-InkFlow] could not save preference");
    const auto ds=dsr52::get();''')
 edit(f,'        if(type==dsr52::record){','''        if(type==tattooVisibility42::flowRecord){
            std::uint8_t flag=1;
            if(version==1&&length==1&&serialization->ReadRecordData(&flag,1)==1&&flag<=1)
                tattooVisibility42::flowOn=flag!=0;
            continue;
        }
        if(type==dsr52::record){''')
 f='ScarletInk.inc'
 edit(f,'            toggle("evolve","根据等级变化",!pattern||chosen,0,!skee||incompatible||chosen);','''            if(chosen)toggle("evolve","逐纹流光",tattooVisibility42::flowOn,0,!skee||incompatible||!v5);
            else toggle("evolve","根据等级变化",!pattern,0,!skee||incompatible);''')
 edit(f,'    if(linked && (k=="all"', '''    if(linked && k=="evolve" && !i){
        if(t!=Task::commit)return false;
        tattooVisibility42::flowOn=!tattooVisibility42::flowOn.load();
        appearance22::Invalidate(j);
        appearance22::QueueSatietyPaint(nullptr,j.quest);
        return true;
    }
    if(linked && (k=="all"''')
 edit('Daily51.inc','void clearDaily(){','void clearDaily(){\n    flow::clear();')
 edit('Daily51.inc','    bool again=false;','    bool again=flow::tick(player);')
 f='TattooPaint22.inc'
 edit(f,'        {std::scoped_lock g(inkNative::mutex);inkNative::leases.erase(prefix);}', '''        inkPulse::flow::drop(prefix);
        {std::scoped_lock g(inkNative::mutex);inkNative::leases.erase(prefix);}''')
 edit(f,'            if(!prepared)return;', '''            if(pass.stampID==inkCycle.epoch.load()){
                if(inkV5Armed.load())inkPulse::flow::bind(prefix,node,texture.c_str(),style.opacity);
                else inkPulse::flow::drop(prefix);
            }
            if(!prepared)return;''')
 edit(f,'    selected=selected && !missingAsset;', '''    selected=selected && !missingAsset;
    if(!selected||!v5)inkPulse::flow::clear();''')
 f='Aura51.inc'
 edit(f,'    unsigned inkSeen{}','    bool inkFlow{};\n    unsigned inkSeen{}')
 edit(f,'            mask=psq::scarlet::inkMaskV5(rank);','            inkFlow=tattooVisibility42::flowOn.load();\n            mask=psq::scarlet::inkMaskV5(rank);')
 edit(f,'        unsigned done=0;', '''        const int flowFrame=inkPulse::flow::frameNumber();
        unsigned done=0;''')
 edit(f,'            auto texture=i==1&&arms?tex[5]:tex[i];','''            auto texture=i==1&&arms?tex[5]:tex[i];
            if(inkFlow && tattooVisibility42::flowOn && (i==0||i==2||i==4)){
                auto& track=inkPulse::flow::tracks[i/2];
                if(track.path.empty()||psq::tattoo::sameTexture(track.path,names[i])){
                    auto ripple=track.fetch(std::filesystem::path(names[i]).stem().string(),flowFrame);
                    if(ripple)texture=ripple;
                }
            }''')
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
for v in sys.argv[1:]:
 src=r/'ink52'/v
 folder=r/'flow52'/v
 folder.mkdir(parents=True,exist_ok=True)
 for d in ['main','flight','vendor']:shutil.copytree(src/d,folder/d,dirs_exist_ok=True)
 shutil.copyfile(src/'build.py',folder/'build.py')
 patch()
 os.chdir(folder)
 run('python','-B','main/sync.py','--sync')
 run('python','-B','build.py','--compile',v)
 run('link','/nologo','/dll','/machine:x64','/out:PSQAppearance.dll','PSQAppearance.obj','pugixml.obj','PSQAppearance.res',base/'lib52/exact.lib',next(sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in 'advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()],cwd=folder/v)
