namespace SKSE::log {void info(const char*,int){}}
#include <mutex>
#include <map>
#include <string>
namespace inkNative{std::mutex mutex;std::map<std::string,int> leases;}
#include "InkRepair.h"
#include <algorithm>
#include <cassert>
#include <coroutine>
#include <cstdio>
#include <exception>
#include <format>
#include <map>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
#include <sstream>
static_assert(psq::tattoo::sameTexture(R"(\Data\Textures\PSQ\mark.dds)", "psq/Mark.dds"));
static_assert(!psq::tattoo::sameTexture("Data/textures/other/mark.dds","PSQ/mark.dds"));
namespace transformCaller{void Report(std::string){}}
using String=std::string;
struct Task {
    struct promise_type;
    using H=std::coroutine_handle<promise_type>;
    struct promise_type{
        int value{};std::exception_ptr error;
        Task get_return_object(){return {H::from_promise(*this)};}
        std::suspend_never initial_suspend() noexcept{return {};}
        std::suspend_always final_suspend() noexcept{return {};}
        void unhandled_exception(){error=std::current_exception();}
        void return_value(int n){value=n;}
    };
    H h;
    ~Task(){h.destroy();}
    bool await_ready()const{return true;}
    void await_suspend(std::coroutine_handle<>)const{}
    int await_resume()const{if(h.promise().error)std::rethrow_exception(h.promise().error);return h.promise().value;}
};
struct Value{
    String str;int num{};bool typed=true;
    const String& GetString()const{return str;}
    int GetSInt()const{return num;}
    bool GetBool()const{return num!=0;}
    float GetFloat()const{return float(num);}
    bool IsBool()const{return true;}bool IsString()const{return true;}bool IsFloat()const{return true;}
    bool IsInt()const{return typed;}
    bool IsObject()const{return num!=0;}
    bool GetObject()const{return GetBool();}
    void SetBool(bool b){num=b;}
    bool await_ready()const{return true;}
    void await_suspend(std::coroutine_handle<>)const{}
    Value await_resume()const{return *this;}
};
Value Text(String v){return {v};} Value Color(int n){return {"",n};} Value Amount(float n){return Color(int(n));}
enum class Kind{texture,color,amount};
struct Attribute{int key,index;Kind kind;};
constexpr Attribute attributes[]={{9,0,Kind::texture},{7,-1,Kind::color},{8,-1,Kind::amount},{0,-1,Kind::color},{1,-1,Kind::amount}};
bool Same(const Value& a,const Value& b,Kind k){return k==Kind::texture?psq::tattoo::sameTexture(a.str,b.str):a.num==b.num;}
bool EmptyTexture(const String& s){return psq::tattoo::emptyTexture(s);}
namespace external33{bool enabled=true;bool PluginLoaded(void*,const char*){return enabled;}}
namespace RE {
using BSFixedString=std::string;
struct PlayerCharacter{static PlayerCharacter* GetSingleton(){static PlayerCharacter p;return &p;}};
}
namespace inkNative{
bool legacy=false,modern=false,txst=false;
struct Data{String path;bool matches(const Data& other)const{return psq::tattoo::sameTexture(path,other.path);}};
Data stored,visible;
struct Entry{bool female;String node;};
struct Access{
 RE::PlayerCharacter* actor;const Entry& e;String name;
 bool hasSet(){return txst;}
 Data read(int,bool live=false){return live?visible:stored;}
};
}
struct Job{
    bool current()const{return true;}
    struct DispatchRejected{};
    bool option=false,diagnostics=true;
    bool flag(const char*){return false;}
    Value apply,key;Value& field(const char* name){return std::string_view(name)=="TattooPresentationKey"?key:apply;}
    struct Actor{operator int()const{return 1;}bool operator!=(RE::PlayerCharacter* other)const{return other!=RE::PlayerCharacter::GetSingleton();}}actor;int ref(){return 1;}int form(){return 1;}
};
struct TideBatch{
    std::vector<Value> calls;
    void add(Value v){calls.push_back(v);}
    Value issue(Job&){return Color(1);}
    bool ok(){return true;}
    Value& operator[](unsigned i){return calls.at(i);}
};
struct PaintPass40{
    Value storageInt18(const char* key,int fallback){return db.contains(key)?db.at(key):Color(fallback);}
    enum class Hole{none,reject,wrongType};Hole lookup=Hole::none;
    bool repair=true; int differences=0; template<class... T>Value reader(T...){return Color(differences);} int newPlayerSlot=-1; psq::tattoo::SlotAudit body; std::map<int,int> slotClaims;
    String activeNodes;bool missingPlayerNode=false;int limit=6;int claim=0;bool explicitTx=false,model=true,takeover=false;
    std::map<String,Value> db;
    std::map<std::tuple<bool,String,int>,Value> nio;
    std::map<String,String> material;
    std::vector<int> writes;int failKey=-1;
    struct Scope{template<class T>Scope(PaintPass40&,T){}};
    bool hasNode(const String&){return model;}
    Value global(const char*,const char*,int,bool,String node,int key,int index){
        if(key==8){assert(index==-1);return Amount(0);}
        if(key==6){assert(index==-1);return Color(explicitTx);}
        assert(key==9&&index==0);return Text(material[node]);
    }
    Value global(const char*,const char*,int,String,int slot){
        if(takeover)nio[{true,std::format("Body [Ovl{}]",slot),9}]=Text("Player/late.dds");
        if(lookup==Hole::reject)throw Job::DispatchRejected{};
        return {"",slotClaims.contains(slot)?slotClaims.at(slot):claim,lookup!=Hole::wrongType};
    }
    Value global(const char*,const char*){return Color(limit);}
    Value global(const char*,const char*,int,String k,float){return db[k];}
};
enum class PaintPhase40{write};
struct PaintData{
    Job& j;PaintPass40& pass;
    Value getInt(const String& k,int fallback=0){return pass.db.contains(k)?pass.db.at(k):Color(fallback);}
    Value setInt(const String& k,int n){if(n)pass.db[k]=Color(n);else pass.db.erase(k);return {};}
    Value getString(const String& k){return pass.db.contains(k)?pass.db.at(k):Text("");}
    Value setString(const String& k,String v){return pass.db[k]=Text(v);}
    Value unset(const char*,const String& k){pass.db.erase(k);return {};}
};
struct Overlay:PaintData{
    String node,prefix;bool female;
    Value has(Attribute a){if(a.key==9)return Color(!read(a).str.empty());assert(a.key==6&&a.index==-1);return Color(pass.explicitTx);}
    Value read(Attribute a){return pass.nio[{female,node,a.key}];}
    Value write(Attribute a,Value v){
        if(pass.failKey==a.key)throw std::runtime_error("model changed");
        pass.writes.push_back(a.key);return pass.nio[{female,node,a.key}]=v;
    }
    Task draw(bool show,String texture,int,float,const String* = nullptr,bool = false,const char* = "Body",int = -1){
        if(!show)co_return co_await release(psq::tattoo::sameTexture(read(attributes[0]).str,texture),texture);
        setInt(prefix+"_Active",1);write(attributes[0],Text(texture));co_return 1;
    }
#include "overlay.inc"
};
bool OwnsTattooTexture(void*,String s){return s=="PSQ/Overlays/RankTattoos/Rank04.dds" || psq::tattoo::sameTexture(s,"PSQ/Overlays/DragonbornSuccubus_Pink.dds");}
#include "player.inc"

// Model BSFixedString consuming a null-terminated address, not view.size().
struct FixedName {
    std::string value;
    explicit FixedName(std::string_view v):value(v.data()){}
};
void fixedNames(){
    std::string key="501|PSQ/Overlays/RankTattoos/Rank07.dds|-1|0.75|255|1.4|Body [Ovl14]|true|true";
    const auto a=psq::tattoo::stamp(key);
    assert(FixedName(a.texture).value!=a.texture && FixedName(a.node).value!=a.node);
    const FixedName texture{std::string(a.texture)},label{std::string(a.node)};
    assert(texture.value=="PSQ/Overlays/RankTattoos/Rank07.dds" && label.value=="Body [Ovl14]");
    puts("PASS zero-terminated texture and node in old signature");
}
void repairTests(){
    using namespace psq::tattoo;
    assert(coalesce(true,true,true,0,-1));
    for(int i=0;i<24;++i)assert(!coalesce(true,true,true,0,i));
    assert(!coalesce(true,true,false,0,-1)&&!coalesce(false,true,true,0,-1));
    puts("PASS background confirmed slot -1 and allocated slots 0..23");
    for(auto bad:{"Body [Ovl-1]","Body [Ovl04]","Body [Ovl23]x","Hands [Ovl2]","Body [Ovl2147483648]"})assert(overlaySlot(bad,"Body")==-1);
    for(int variant=0;variant<18;++variant){
        PaintPass40 p; Job j;
        String n="Body [Ovl4]",tex="PSQ/Overlays/RankTattoos/Rank04.dds";
        if(variant==11)tex="user/ink.dds";
        j.key=Text("501|"+tex+"|-1|0.75|255|1.4|Body [Ovl4]|true|true");
        if(variant==16)j.key=Text("50:15:true:1:1:1:1|22|true|true|x|"+j.key.str);
        if(variant==17)j.key=Text("50:15:true:-1:0.75:255:1.4|22|true|true|"+tex+"|1|true|true|true|true|false|false|-1|255|1.4|0.75|Body [Ovl4]|true");
        auto a=stamp(j.key.str);
        assert(a.slot==4 && a.female && a.tint==-1 && a.opacity==.75f && a.glow==255 && a.intensity==1.4f);
        Overlay o{{j,p},n,"PSQ_PlayerTattoo",true};
        o.write(attributes[0],Text(tex));p.material[n]=tex;p.writes.clear();
        p.nio[{true,"Body [Ovl1]",9}]=Text(tex);
        if(variant==1)p.claim=15;
        if(variant==2)p.explicitTx=true;
        if(variant==3)p.material[n]="external.dds";
        if(variant==4)p.differences=1;
        if(variant==5)p.lookup=PaintPass40::Hole::reject;
        if(variant==6)p.lookup=PaintPass40::Hole::wrongType;
        if(variant==7)p.limit=4;
        if(variant==8)j.key=Text("");
        if(variant==9)o.setInt("PSQ_PlayerTattoo_Slot",3);
        if(variant==10)o.setString("PSQ_PlayerTattoo_PendingTexture","unknown.dds");
        if(variant==12)p.nio[{true,n,9}]=Text("user.dds");
        if(variant==13)j.key=Text("501|invalid");
        if(variant==15)o.setString("PSQ_PlayerTattoo_Node","Body [Ovl5]");
        auto before=p.nio.at({true,n,9}).str;
        assert(RecoverInk(j,p,variant!=14).await_resume()==(variant==0 || variant>=16));
        String node,committed,observed;
        PlayerSlot(j,p,false,false,true,node,committed,observed).await_resume();
        assert(p.nio.at({true,"Body [Ovl1]",9}).str==tex);
        if(variant==0 || variant>=16){
            assert(emptyTexture(o.read(attributes[0]).str)&&p.writes.size()==5);
            p.writes.clear();PlayerSlot(j,p,false,false,true,node,committed,observed).await_resume();
            assert(p.writes.empty());
        }else assert(o.read(attributes[0]).str==before && p.writes.empty());
    }
    puts("PASS damaged ledger, identical manual copy, unknown owners, claim conflicts, malformed data and repeated release");
}
int main(){fixedNames();repairTests();
    assert(!psq::tattoo::availableTexture("/DATA/textures/psq/blank.dds", ""));
    assert(!psq::tattoo::availableTexture("Data/textures/Other/Blank.dds", ""));
    using namespace psq::tattoo;
    static_assert(sameTexture("TeXtUrEs/PSQ/Ink.dds","psq\\ink.dds"));
    static_assert(!sameTexture("textures/foreign/ink.dds","psq/ink.dds"));
    static_assert(emptyTexture("textures/ACTORS/character/overlays/default.dds"));
    Job j;PaintPass40 p;Overlay o{{j,p},"Body [Ovl0]","PSQ_PlayerTattoo",false};
    auto free=[&]{return o.freeSlot("Body",0).await_resume();};
    assert(free());p.explicitTx=true;assert(!free());p.explicitTx=false;
    p.claim=7;assert(!free());p.claim=-1;assert(!free());p.lookup=PaintPass40::Hole::reject;assert(!free());
    p.lookup=PaintPass40::Hole::wrongType;assert(!free());p.material[o.node]="foreign.dds";assert(!free());
    p.material.clear();p.lookup=PaintPass40::Hole::none;p.claim=0;
    o.setInt(o.prefix+"_Active",1);o.setString(o.prefix+"_Node",o.node);
    o.setString(o.prefix+"_Texture","PSQ/old.dds");o.setString(o.prefix+"_PendingTexture","PSQ/ink.dds");
    o.write(attributes[0],Text("textures\\PSQ\\INK.dds"));o.setInt(o.prefix+"_8_Present",1);o.setInt(o.prefix+"_8",1);
    String node,committed,observed;
    p.model=false;
    assert(!PlayerSlot(j,p,true,false,false,node,committed,observed).await_resume());
    assert(o.getInt(o.prefix+"_Active").num && o.getString(o.prefix+"_Node").str==o.node);
    p.model=true;assert(PlayerSlot(j,p,true,false,false,node,committed,observed).await_resume()==1);
    assert(node==o.node && sameTexture(committed,"PSQ/ink.dds"));
    p.writes.clear();p.failKey=7;
    try{PlayerSlot(j,p,false,false,true,node,committed,observed).await_resume();assert(false);}catch(const std::runtime_error&){}
    assert(o.getInt(o.prefix+"_Active").num && sameTexture(o.read(attributes[0]).str,"PSQ/ink.dds"));
    p.failKey=-1;p.writes.clear();PlayerSlot(j,p,false,false,true,node,committed,observed).await_resume();
    assert((p.writes==std::vector<int>{1,0,8,7,9}));assert(o.read(attributes[2]).num==1);
    assert(sameTexture(o.read(attributes[0]).str,blankTexture));assert(!o.getInt(o.prefix+"_Active").num);
    o.setInt(o.prefix+"_Active",1);o.setString(o.prefix+"_Texture","PSQ/ink.dds");o.setString(o.prefix+"_Node",o.node);
    o.write(attributes[0],Text("other/ink.dds"));p.writes.clear();
    PlayerSlot(j,p,false,false,false,node,committed,observed).await_resume();
    assert(p.writes.empty() && o.read(attributes[0]).str=="other/ink.dds");
    o.prefix="PSQ_BuiltinBody";o.node="Body [Ovl5]";
    inkNative::stored.path="PSQ/body.dds";
    inkNative::visible.path="textures/PSQ/body.dds";
    assert(!o.confirmedBuiltin18("PSQ/body.dds"));
    for(bool old:{true,false}){
        inkNative::legacy=old;inkNative::modern=!old;
        assert(o.confirmedBuiltin18("PSQ/body.dds"));
        assert(!o.confirmedBuiltin18("other/body.dds"));
        inkNative::txst=true;assert(!o.confirmedBuiltin18("PSQ/body.dds"));inkNative::txst=false;
        inkNative::visible.path="other/body.dds";assert(!o.confirmedBuiltin18("PSQ/body.dds"));
        inkNative::visible.path="PSQ/body.dds";
        p.model=false;assert(!o.confirmedBuiltin18("PSQ/body.dds"));p.model=true;
    }
    inkNative::legacy=inkNative::modern=false;
    o.setInt(o.prefix+"_Active",1);o.female=true;o.write(attributes[0],Text("textures/PSQ/body.dds"));o.female=false;
    assert(o.drawBuiltin(true,"PSQ/body.dds",0,1,"Body",5).await_resume()==1);
    assert(o.read(attributes[0]).str=="PSQ/body.dds" && o.getInt(o.prefix+"_Sex").num==2);
    o.female=true;assert(emptyTexture(o.read(attributes[0]).str));o.drawBuiltin(false,"PSQ/body.dds",0,1,"Body",5).await_resume();
    o.female=false;assert(emptyTexture(o.read(attributes[0]).str));assert(!o.getInt(o.prefix+"_Active").num);
    std::istringstream ini("[Other]\nsDefaultTexture=wrong.dds\n[Overlays/Data]\nsDefaultTexture=textures/custom/blank_skin.dds ; provider default\n");
    auto blank=readBlank(ini);
    assert(availableTexture("custom/blank_skin.dds",blank));
    assert(!availableTexture("foreign/default.dds",blank));
    assert(!availableTexture("foreign/transparent.dds",blank));
    assert(!availableTexture("foreign/ink.dds",blank));
    assert(opacity(true,0)==.15f && opacity(false,0)==1.f);
    PaintPass40 fresh;Job actor;String label,saved,seen;
    for(int i=0;i<5;++i)fresh.material[std::format("Body [Ovl{}]",i)]="claimed.dds";
    assert(PlayerSlot(actor,fresh,true,false,true,label,saved,seen).await_resume()==1 && label=="Body [Ovl5]");
    fresh.material.clear();fresh.limit=4;
    Overlay builtin{{actor,fresh},"Body [Ovl5]","PSQ_BuiltinBody",true};
    assert(builtin.drawBuiltin(true,"PSQ/body.dds",0,1,"Body",5).await_resume()==1);
    assert(builtin.node=="Body [Ovl3]" && fresh.db["PSQ_BuiltinBody_Node"].str==builtin.node);
    builtin.node="Body [Ovl5]";
    assert(builtin.drawBuiltin(false,"PSQ/body.dds",0,1,"Body",5).await_resume()==1);
    fresh.limit=6;fresh.material["Body [Ovl5]"]="foreign.dds";
    assert(builtin.drawBuiltin(true,"PSQ/body.dds",0,1,"Body",5).await_resume()==1 && builtin.node=="Body [Ovl4]");
    std::istringstream bom("\xEF\xBB\xBF[Overlays/Data]\r\nsDefaultTexture=textures/custom/skin_blank.dds\r\n");
    assert(readBlank(bom)=="custom/skin_blank.dds");
    assert(!availableTexture("Textures/psq/DEFAULT.dds","PSQ/DEFAULT.dds"));
    for(const auto placeholder:{"","textures/actors/character/overlays/default.dds","actors/character/slavetats/blank.dds",R"(Data\\textures\\actors\\character\\overlays\\default.dds)"}){
        PaintPass40 high;high.limit=24;Job actor;actor.diagnostics=false;
        for(int i=0;i<24;++i){
            auto n=std::format("Body [Ovl{}]",i);
            high.nio[{true,n,9}]=Text(i==0?"foreign/real.dds":placeholder);
            high.material[n]=i==1?"foreign/live.dds":placeholder;
            if(i<4)high.slotClaims[i]=5;
        }
        String node,saved,seen;
        assert(PlayerSlot(actor,high,true,false,true,node,saved,seen).await_resume()==1 && node=="Body [Ovl23]");
        assert(high.body.limit==24 && high.writes.empty());
    }
    for(int limit:{4,24}){
        PaintPass40 full;Job actor;actor.diagnostics=false;full.limit=limit;full.explicitTx=true;
        String node,saved,seen,last;
        for(int repeat=0;repeat<2;++repeat){
            assert(!PlayerSlot(actor,full,true,false,true,node,saved,seen).await_resume());
            assert(full.body.limit==limit && full.body.counts[3]==limit);
            assert(full.body.sample==limit-1 && full.body.alpha=="0.000");
            assert(newFailure(last,full.body.summary())==(repeat==0));
        }
        full.explicitTx=false;full.model=false;
        assert(!PlayerSlot(actor,full,true,false,true,node,saved,seen).await_resume());
        assert(full.body.counts[0]==limit && newFailure(last,full.body.summary()));
    }
    for(int safe=-1;safe<24;safe++){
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
    PaintPass40 late;Overlay tested{{actor,late},"Body [Ovl4]","PSQ_PlayerTattoo",true};
    String empty;auto ink=Text("PSQ/ink.dds");
    assert(tested.freeSlot("Body",4).await_resume());
    late.slotClaims[4]=10;late.material[tested.node]="preset/blank.dds";
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    late.slotClaims.clear();
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    late.material.clear();late.explicitTx=true;
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    late.explicitTx=false;
    late.takeover=true;
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    assert(tested.read(attributes[0]).str=="Player/late.dds");
    tested.setInt(tested.prefix+"_Active",1);
    assert(tested.release(false).await_resume()==0 && late.writes.empty());
    assert(!tested.getInt(tested.prefix+"_Active").num && tested.read(attributes[0]).str=="Player/late.dds");
    late.takeover=false;late.nio.clear();
    MountRetry retry;
    assert(retry.delay(true,true)==250 && retry.delay(false,true)==0);
    assert(retry.fire(0) && retry.delay(false,true)==500);
    assert(retry.fire(0) && retry.delay(false,true)==1000);
    assert(retry.fire(0) && retry.delay(false,true)==0);
    retry.cancel();assert(!retry.fire(0));
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==1);
    std::puts("PASS: high-slot allocation, explicit blanks, BOM, foreign ownership, effective limits, failure deduplication.");
    std::puts("PASS: slot guards, optional reservation, journal recovery, legacy zero male/slot, covered body, interrupted restore, foreign owner, builtin table migration.");
}

