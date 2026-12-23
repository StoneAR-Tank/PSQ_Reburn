from pathlib import Path
import shutil,sys,os
r=Path.cwd()
def edit(f,a,b,n=1):
 p=folder/'main/native'/f
 s=p.read_bytes();assert s.count(a.encode())==n,(f,a,s.count(a.encode()))
 p.write_bytes(s.replace(a.encode(),b.encode()))
def patch():
 f='ScarletPolicy.h'
 edit(f,'constexpr bool validMark(I mark){return mark>=0 && mark<=lastMark;}','''constexpr I inkV5=20; // 19 remains retired. The classic catalogue and thrall IDs stay unchanged.
constexpr bool validMark(I mark){return (mark>=0 && mark<=lastMark)||mark==inkV5;}
constexpr int inkMaskV5(int rank){return (rank>=2?2:0)|(rank>=3?8:0);}
constexpr int inkPartV5(int area,int rank){
    rank=std::clamp(rank,1,10);
    if(area==1 && rank>=2)return rank<4?2:4;
    if(area==3 && rank>=3)return rank<5?3:rank;
    return 0;
}''')
 f='GameplayFlow.inc'
 edit(f,'std::string TattooCatalogPath(',r'''std::string InkFileV5(const char* part,int rank){
    return std::format(R"(PSQ\Overlays\InkV5\{}{:02}.dds)",part,std::clamp(rank,1,10));
}
std::string InkRegionV5(int area,int rank){
    int n=psq::scarlet::inkPartV5(area,rank);
    return n?InkFileV5(area==1?"Hand":"Face",n):std::string{};
}
std::string TattooCatalogPath(''')
 edit(f,'    bool mark = choice >= 1','    if(choice==psq::scarlet::inkV5)return ube?std::string{}:InkFileV5("Rank",rank);\n    bool mark = choice >= 1')
 edit(f,'    for (bool ube : {false, true}) for (int i = 1;', '    for(int i=1;i<=10;++i)if(psq::tattoo::sameTexture(texture,InkFileV5("Rank",i)))return true;\n    for (bool ube : {false, true}) for (int i = 1;')
 f='TattooPaint22.inc'
 edit(f,'struct PaintPass40 {','''static std::atomic_bool inkV5Armed{false};
static bool transformInkOnly(Job& j){
    return tattooVisibility42::transformOnly || (j.integer("SuccubusTattooSelection")==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo"));
}
struct PaintPass40 {''')
 for var in ['job','j']:edit(f,'visible(tattooVisibility42::transformOnly, '+var+'.flag','visible(transformInkOnly('+var+'), '+var+'.flag')
 edit(f,'Task drawBuiltin(bool show,String texture,int glow,float ratio,const char* area,int slot){','''Task drawBuiltin(bool show,String texture,int glow,float ratio,const char* area,int slot,String original){
        String previous=original;
        const bool variable=inkIndex==2 || inkIndex==3;
        const auto receipt=prefix+"_InkPath";
        const auto pending=prefix+"_InkNext";
        auto validPath=[&](String path){
            if(path.empty())return false;
            if(psq::tattoo::sameTexture(path,original))return true;
            for(int rank=2;rank<=10;++rank)
                if(psq::tattoo::sameTexture(path,InkRegionV5(inkIndex==3?1:3,rank)))return true;
            return false;
        };''')
 edit(f,'            if(oldFemale!=female || !show){','''            if(variable){
                female=oldFemale;
                auto saved=co_await getString(receipt);
                if(saved.IsString() && validPath(String(saved.GetString())))previous=String(saved.GetString());
                auto live=co_await read(attributes[0]);
                if(!live.IsString())co_return -1;
                if(!psq::tattoo::sameTexture(live.GetString(),previous)){
                    auto next=co_await getString(pending);
                    if(next.IsString() && validPath(String(next.GetString())) && psq::tattoo::sameTexture(live.GetString(),next.GetString())){
                        previous=String(next.GetString());
                        co_await setString(receipt,previous);
                    }
                }
                female=desiredSex;
            }
            if(oldFemale!=female || !show){'''.replace('female=oldFemale;','const bool desiredSex=female;female=oldFemale;'))
 edit(f,'if(confirmedBuiltin18(texture))released=co_await release(true,texture);','if(confirmedBuiltin18(previous))released=co_await release(true,previous);')
 edit(f,'else released=co_await draw(false,texture,glow,ratio);','else released=co_await draw(false,previous,glow,ratio);')
 edit(f,'slot>=limit || !psq::tattoo::sameTexture(current.GetString(),texture)','slot>=limit || !psq::tattoo::sameTexture(current.GetString(),previous)')
 edit(f,'            co_await release(psq::tattoo::sameTexture(current.GetString(),texture),texture);','            co_await release(psq::tattoo::sameTexture(current.GetString(),previous),previous);')
 edit(f,'if(active && !(co_await exclusive(texture)))','if(active && !(co_await exclusive(previous)))')
 edit(f,'if(active)co_return co_await draw(true,texture,glow,ratio,&texture,true);','''if(active){
            if(!variable || psq::tattoo::sameTexture(previous,texture))
                co_return co_await draw(true,texture,glow,ratio,&texture,true);
            co_await setString(pending,texture);
            int changed=co_await draw(true,texture,glow,ratio,&previous,true);
            if(changed>=0){
                co_await setString(receipt,texture);
                co_await unset("UnsetStringValue",pending);
            }
            co_return changed;
        }''')
 edit(f,'        const String empty;','''        if(variable){
            co_await unset("UnsetStringValue",pending);
            co_await setString(receipt,texture);
        }
        const String empty;''')
 edit(f,'legacyActive):prefix+"_Active");\r\n        for(const auto a:attributes){\r\n            auto key=prefix+"_"+std::to_string(a.key);','''legacyActive):prefix+"_Active");
        if(inkIndex==2 || inkIndex==3){
            co_await unset("UnsetStringValue",prefix+"_InkPath");
            co_await unset("UnsetStringValue",prefix+"_InkNext");
        }
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);''')
 edit(f,'int mask,int glow,String texture,bool& missingAsset','int mask,int glow,String texture,int v5Rank,bool& missingAsset')
 edit(f,'if(use&&!hasPaintDDS(textures[i]))','''const std::string path=use && v5Rank?InkRegionV5(i,v5Rank):std::string(textures[i]);
        if(use&&!hasPaintDDS(path.c_str()))''')
 edit(f,'region.drawBuiltin(use,String(textures[i]),glow,j.ratio,areas[i],slots[i])','region.drawBuiltin(use,String(path),glow,j.ratio,areas[i],slots[i],String(textures[i]))')
 edit(f,'const int mask=config.validMask(j.flag("HenshinTattoo"));','int mask=config.validMask(j.flag("HenshinTattoo"));')
 edit(f,'    auto [builtin,selected]=psq::tattoo::layers(pass.visible','''    const bool v5=pattern==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo");
    inkV5Armed.store(v5);
    if(v5)mask=ube||!female?0:psq::scarlet::inkMaskV5(level);
    auto [builtin,selected]=psq::tattoo::layers(pass.visible''')
 edit(f,'    String texture(TattooCatalogPath(pattern','    if(v5 && (ube||!female))selected=false;\n    String texture(TattooCatalogPath(pattern')
 edit(f,'mask,glow,texture,missingAsset,node','mask,glow,texture,v5?level:0,missingAsset,node')
 edit('SatietyPaint039.inc','if(afterLoad || tattooVisibility42::transformOnly)','if(afterLoad || tattooVisibility42::transformOnly || inkV5Armed.load())')
 f='Aura51.inc'
 edit(f,'        auto [body,mark]=','''        const bool v5=choice==psq::scarlet::inkV5 && j.flag("EnableDragonbornSuccubusTattoo");
        if(v5){
            if(family==1 || int(npc->GetSex())!=1)return;
            mask=psq::scarlet::inkMaskV5(rank);
        }
        auto [body,mark]=''')
 edit(f,'names[i+1]=std::string','names[i+1]=v5?InkRegionV5(i,rank):std::string')
 edit(f,'            auto stem=std::filesystem::path(names[i])',r'''            if(v5){
                if(!i)read(0,std::format(R"(PSQ\Aura51\InkV5\N_Rank{:02}.dds)",std::clamp(rank,1,10)));
                if(!tex[i])read(i,names[i]);
                continue;
            }
            auto stem=std::filesystem::path(names[i])''')
 ui()
def ui():
 f='ScarletInk.inc'
 edit(f,'bool allowed(const Ink&', '''bool supportsV5(Job& j){
    auto* npc=j.actor?j.actor->GetActorBase():nullptr;
    return npc && int(npc->GetSex())==1 && IsUBEActor(nullptr,j.actor)==0;
}
bool allowed(const Ink&''')
 edit(f,'    Ink init=defaults(j);','''    const bool chosen=pattern==scarlet::inkV5;
    const bool v5=chosen && now.active;
    const int linked=scarlet::inkMaskV5(lv);
    Ink init=defaults(j);''')
 edit(f,'        if(incompatible)enabled=false;', '''        if(v5 && i)enabled=bool(linked&scarlet::maskByRegion[i]);
        if(incompatible)enabled=false;''')
 edit(f,'toggle("active","启用本部位",enabled,0,!skee || incompatible);','toggle("active",chosen&&!i?"启用全身纹身":"启用本部位",enabled,0,!skee || incompatible || (v5 && i));')
 edit(f,'!enabled&&!pattern?"关闭":scarlet::designs','chosen?"V5 · 全身进化":!enabled&&!pattern?"关闭":scarlet::designs')
 edit(f,'mark.sliderValue=pattern?', 'mark.sliderValue=chosen?8+lv:pattern?')
 edit(f,'!pattern,0,!skee||incompatible);','!pattern||chosen,0,!skee||incompatible||chosen);')
 edit(f,'}else add("only","read","纹身图案",original[i],0,true);','''}else add("only","read","纹身图案",v5?(i==1?"V5 · 在腹部页调整身体配色":i==2?"V5 · 3 级开启面纹":i==3?"V5 · 2 级开启手纹":"V5 · 无独立足纹"):original[i],0,true);''')
 edit(f,'tattooVisibility42::transformOnly,!skee);','v5||tattooVisibility42::transformOnly,!skee||v5);')
 edit(f,'!ube && mask==15,!skee||ube);','!v5 && !ube && mask==15,!skee||ube||v5);')
 edit(f,'    const int area=k=="all"?','''    const bool linked=prior.active && prior.mark==inkV5;
    if(linked && (k=="all" || (i && (k=="active" || (k=="reset" && row.settingsCategory==0)))))return false;
    const int liveMask=linked?inkMaskV5(runtime34::Rank(j)):cfg.validMask(j.flag("HenshinTattoo"));
    const int area=k=="all"?''')
 edit(f,'!(cfg.validMask(j.flag("HenshinTattoo"))&maskByRegion[i])','!(liveMask&maskByRegion[i])',2)
 edit(f,'d.options.push_back("根据等级变化");','d.options.push_back("旧版 · 腹部进化");')
 edit(f,'            d.start=mark;','''            if(supportsV5(j))d.options.push_back("V5 · 全身进化");
            d.start=mark==inkV5?(supportsV5(j)?lastMark+1:0):mark;''')
 edit(f,'            if(mark){cfg.manualMark=mark;', '            if(mark==inkV5)return false;\n            if(mark){cfg.manualMark=mark;')
 edit(f,'            if(mark)cfg.manualMark=mark;','''            if(mark==lastMark+1 && supportsV5(j))mark=inkV5;
            else if(!validMark(mark) || mark==inkV5 || value!=double(mark))return false;
            if(mark && mark!=inkV5)cfg.manualMark=mark;''')
 edit(f,'            if(!validMark(mark) || value!=double(mark))return false;','            if(value!=double(mark))return false;')
 edit(f,'else if(prior.mark)cfg.manualMark=prior.mark;', 'else if(prior.mark && prior.mark!=inkV5)cfg.manualMark=prior.mark;')
 edit(f,'腹部与身体分别占用一个身体覆层。','V5 全身进化仅在变身时显示，2 级开启手纹，3 级开启面纹。旧版腹部与身体分别占用一个身体覆层。')
 edit('ScarletRender.inc','psq::paneltext::Format("腹部图案 · {} 款",std::size(scarlet::designs)-1)','"V5 全身进化 · 2 级手纹，3 级面纹"')
os.chdir('../native52')
sys.path.insert(0,str(Path.cwd()))
from env52 import *
for v in sys.argv[1:]:
 src=r/'roster52'/v
 folder=r/'ink52'/v
 folder.mkdir(parents=True,exist_ok=True)
 for d in ['main','flight','vendor']:shutil.copytree(src/d,folder/d,dirs_exist_ok=True)
 shutil.copyfile(src/'build.py',folder/'build.py')
 patch()
 os.chdir(folder)
 run('python','-B','main/sync.py','--sync')
 run('python','-B','build.py','--compile',v)
 run('link','/nologo','/dll','/machine:x64','/out:PSQAppearance.dll','PSQAppearance.obj','pugixml.obj','PSQAppearance.res',base/'lib52/exact.lib',next(sdk.glob('packages/s/spdlog/*/*/lib/spdlog.lib')),*[s+'.lib' for s in 'advapi32 bcrypt d3d11 d3dcompiler dbghelp dxgi ole32 shell32 user32 version'.split()],cwd=folder/v)
