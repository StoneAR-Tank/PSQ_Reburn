from pathlib import Path
import subprocess
r=Path('src52')
def load(name):
 global file
 file=r/name
 return subprocess.check_output(['git','-C',str(r),'show','HEAD:'+name]).decode().replace('\r\n','\n')
def save(s):file.write_bytes(s.replace('\n','\r\n').encode())
s=load('main/native/TattooVisibility42.h')
i=s.index('inline bool availableTexture');j=s.index('enum class Rejection',i)
s=s[:i]+r'''// A filename alone does not identify a placeholder. Only normalize
// separators, never discard a foreign directory or resolve traversal.
inline std::string overlayPath(std::string_view path){
    std::string out;
    for(char c:path){
        c=pathChar(c);
        if(c=='\\' && (out.empty() || out.back()=='\\'))continue;
        out+=c;
    }
    return std::string(relativeTexture(out));
}
inline bool availableTexture(std::string_view path,std::string_view configured){
    if(path.empty())return true;
    const auto key=overlayPath(path);
    if(key.empty() || key.starts_with("psq\\") || key.find("..")!=key.npos)return false;
    return equalPathChars(key,blankTexture) ||
           equalPathChars(key,R"(actors\character\slavetats\blank.dds)") ||
           (!configured.empty() && key==overlayPath(configured));
}
'''+s[j:]
save(s)
s=load('main/native/TattooPaint22.inc')
s=s.replace('        auto stored=co_await read(attributes[0]);\n        std::string path(stored.GetString());','''        if(slot<0 || !pass.hasNode(node))co_return 0;
        auto stored=co_await read(attributes[0]);
        if(!stored.IsString())co_return 0;
        std::string path(stored.GetString());''')
s=s.replace('            path=live.GetString();why=', '            if(!live.IsString())co_return 0;\n            path=live.GetString();why=')
i=s.index('                bool hasSet=false;');j=s.index('                else if(external33',i)
s=s[:i]+'''                // A missing or ambiguous TextureSet response is not a lease.
                auto set=co_await has({6,-1,Kind::texture});
                if(!set.IsBool() || set.GetBool())why=Reason::txst;
'''+s[j:]
s=s.replace('            String live(old.GetString());','            if(!old.IsString())co_return -1;\n            String live(old.GetString());')
s=s.replace('if(slot<0 || !(co_await freeSlot(area,slot)))co_return -1;', '''if(slot<0 || !(co_await freeSlot(area,slot)))co_return -1;
                // SlaveTats is asynchronous. Re-read the stored diffuse last.
                auto latest=co_await read(attributes[0]);
                if(!pass.hasNode(node) || !latest.IsString() ||
                   !psq::tattoo::availableTexture(latest.GetString(),psq::tattoo::configuredBlank()) ||
                   !psq::tattoo::sameTexture(latest.GetString(),live))co_return -1;''')
s=s.replace('}else if(!psq::tattoo::sameTexture(live,*expectedTexture))co_return -1;', '''}else if(!psq::tattoo::sameTexture(live,*expectedTexture))co_return -1;
            else if(!(co_await exclusive(*expectedTexture)))co_return -1;''')
s=s.replace('if(!psq::tattoo::sameTexture(current.GetString(),marker))co_return 0;', 'if(!current.IsString() || !psq::tattoo::sameTexture(current.GetString(),marker))co_return 0;\n            if(!(co_await exclusive(marker)))co_return 0;')
s=s.replace('for(int i=-1;i<limit;++i){\n            slot=i<0?preferred:i;\n            if(slot>=limit || (i>=0 && slot==preferred))continue;', 'for(int i=limit;i>0;){\n            slot=--i;')
s=s.replace('for(int i=0;i<limit;++i){\n        if(i==5', 'for(int next=limit;next>0;){\n        const int i=--next;\n        if(i==5')
s=s.replace('if(ready)mountRetry.cancel();else retryMs=mountRetry.delay(pass.added,missing);','''if(ready)mountRetry.cancel();
        else if(!missingAsset && !pass.regions.failedDraws){
            // RaceMenu may already have registered overlays while geometry
            // and ownership are still changing. Never clear them to make room.
            const bool unresolved=missing || pass.selectedMissing || pass.regions.unavailableSlots;
            retryMs=mountRetry.delay(pass.added || pass.repair || j.option,unresolved);
        }''')
save(s)
s=load('lab/current/overlay-test.cpp')
s=s.replace('assert(psq::tattoo::availableTexture("Data/textures/Other/Blank.dds", ""));','assert(!psq::tattoo::availableTexture("Data/textures/Other/Blank.dds", ""));')
s=s.replace('assert(availableTexture("foreign/default.dds",blank));','assert(!availableTexture("foreign/default.dds",blank));',1).replace('assert(availableTexture("foreign/default.dds",blank));','assert(!availableTexture("foreign/transparent.dds",blank));')
s=s.replace('builtin.node=="Body [Ovl0]"','builtin.node=="Body [Ovl3]"',1).replace('builtin.node=="Body [Ovl0]"','builtin.node=="Body [Ovl4]"')
s=s.replace('"Custom/blank.dds","Preset/default.dds","Overlay/transparent.dds","Custom/empty.dds"',r'''"textures/actors/character/overlays/default.dds","actors/character/slavetats/blank.dds",R"(Data\\textures\\actors\\character\\overlays\\default.dds)"''')
s=s.replace('node=="Body [Ovl4]"','node=="Body [Ovl23]"' ) if False else s
s=s.replace('==1 && node=="Body [Ovl4]"','==1 && node=="Body [Ovl23]"').replace('high.body.counts[1]==1 && high.body.counts[2]==1 && high.body.counts[4]==2','high.writes.empty()')
s=s.replace('full.body.sample==(limit==4?1:4)','full.body.sample==limit-1')
s=s.replace('late.slotClaims.clear();late.explicitTx=true;', '''late.slotClaims.clear();
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    late.material.clear();late.explicitTx=true;''')
s=s.replace('    PaintPass40 late;', '''    for(int safe=-1;safe<24;safe++){
        PaintPass40 p;p.limit=24;
        for(int i=0;i<24;i++){
            if(i==safe)continue;
            auto n=std::format("Body [Ovl{}]",i);
            if(i%3==0)p.nio[{true,n,9}]=Text("Player/default.dds");
            if(i%3==1)p.material[n]="Player/blank.dds";
            if(i%3==2)p.slotClaims[i]=1;
        }
        String label,saved,seen;
        assert(PlayerSlot(actor,p,true,false,true,label,saved,seen).await_resume()==(safe>=0));
        if(safe>=0)assert(label==std::format("Body [Ovl{}]",safe));
        assert(p.writes.empty());
    }
    PaintPass40 late;''')
save(s)
