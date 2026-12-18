#include "../../native/TattooVisibility42.h"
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
bool EmptyTexture(const String& s){return psq::tattoo::emptyTexture(s);}
namespace external33{bool enabled=true;bool PluginLoaded(void*,const char*){return enabled;}}
struct Job{
    struct DispatchRejected{};
    bool option=false;
    bool flag(const char*){return false;}
    Value apply;Value& field(const char*){return apply;}
    int actor=1;int ref(){return 1;}int form(){return 1;}
};
struct PaintPass40{
    enum class Hole{none,reject,wrongType};Hole lookup=Hole::none;
    int claim=0;bool explicitTx=false,model=true;
    std::map<String,Value> db;
    std::map<std::tuple<bool,String,int>,Value> nio;
    std::map<String,String> material;
    std::vector<int> writes;int failKey=-1;
    struct Scope{template<class T>Scope(PaintPass40&,T){}};
    bool hasNode(const String&){return model;}
    Value global(const char*,const char*,int,bool,String node,int key,int index){
        if(key==6){assert(index==-1);return Color(explicitTx);}
        assert(key==9&&index==0);return Text(material[node]);
    }
    Value global(const char*,const char*,int,String,int){
        if(lookup==Hole::reject)throw Job::DispatchRejected{};
        return {"",claim,lookup!=Hole::wrongType};
    }
    Value global(const char*,const char*){return Color(2);}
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
    Value has(Attribute a){assert(a.key==6&&a.index==-1);return Color(pass.explicitTx);}
    Value read(Attribute a){return pass.nio[{female,node,a.key}];}
    Value write(Attribute a,Value v){
        if(pass.failKey==a.key)throw std::runtime_error("model changed");
        pass.writes.push_back(a.key);return pass.nio[{female,node,a.key}]=v;
    }
    Task draw(bool show,String texture,int,float,const String* = nullptr,bool = false){
        if(!show)co_return co_await release(psq::tattoo::sameTexture(read(attributes[0]).str,texture));
        setInt(prefix+"_Active",1);write(attributes[0],Text(texture));co_return 1;
    }
#include "overlay.inc"
};
bool OwnsTattooTexture(void*,String s){return psq::tattoo::sameTexture(s,"PSQ/Overlays/DragonbornSuccubus_Pink.dds");}
#include "player.inc"
int main(){
    using namespace psq::tattoo;
    static_assert(sameTexture("TeXtUrEs/PSQ/Ink.dds","psq\\ink.dds"));
    static_assert(!sameTexture("textures/foreign/ink.dds","psq/ink.dds"));
    static_assert(emptyTexture("textures/ACTORS/character/overlays/default.dds"));
    Job j;PaintPass40 p;Overlay o{{j,p},"Body [Ovl0]","PSQ_PlayerTattoo",false};
    auto free=[&]{return o.freeSlot("Body",0).await_resume();};
    assert(free());p.explicitTx=true;assert(!free());p.explicitTx=false;
    p.claim=7;assert(!free());p.claim=-1;assert(free());p.lookup=PaintPass40::Hole::reject;assert(free());
    p.lookup=PaintPass40::Hole::wrongType;assert(free());p.material[o.node]="foreign.dds";assert(!free());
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
    o.setInt(o.prefix+"_Active",1);o.female=true;o.write(attributes[0],Text("textures/PSQ/body.dds"));o.female=false;
    assert(o.drawBuiltin(true,"PSQ/body.dds",0,1,"Body",5).await_resume()==1);
    assert(o.read(attributes[0]).str=="PSQ/body.dds" && o.getInt(o.prefix+"_Sex").num==2);
    o.female=true;assert(emptyTexture(o.read(attributes[0]).str));o.drawBuiltin(false,"PSQ/body.dds",0,1,"Body",5).await_resume();
    o.female=false;assert(emptyTexture(o.read(attributes[0]).str));assert(!o.getInt(o.prefix+"_Active").num);
    std::puts("PASS: slot guards, optional reservation, journal recovery, legacy zero male/slot, covered body, interrupted restore, foreign owner, builtin table migration.");
}

