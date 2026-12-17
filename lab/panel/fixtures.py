"""Reuse the locale fixture's offline player/VM stubs; bind the current production layouts."""
from pathlib import Path
import subprocess,sys,json,os,re
from build_panel import D, W, R, QA, BASELINE, b, native_stage

def labels():
    source=(W/"main/native/PanelSpellTree.h").read_text("utf8")
    ids=re.findall(r'\{"(\w+)",(?:destruction|illusion|alteration|restoration),',source)
    assert len(ids)==34
    names=[("PSQSuccuRoseStorm" if i=="RoseStorm" else i).lower() for i in ids]
    base=Path(os.environ.get("PSQ_PANEL_INPUT",BASELINE))
    load=(W/"main/native/PanelSpellTree.inc").read_text("utf8")
    prefixes=re.findall(r'"([^"]+)"',load.split('for(std::string_view prefix:{',1)[1].split('}',1)[0])
    def shortened(v):
        for prefix in prefixes:
            if v.startswith(prefix):return v[len(prefix):]
        raise ValueError("Unexpected spell title "+v)
    def read(directory):
        path=base/directory/"PSQ PlayerSuccubusQuest.esm"
        catalog={ed.lower():v for k,i,f,ed,v in b.strings(path) if k==b'SPEL' and f==b'FULL'}
        return [shortened(catalog[id]) for id in names]
    out=[]
    for i,language in enumerate(("sc","en","ja","tw","ko")):
        first=read("10_SexLab" if not i else f"20_Options/91-Languages/Group{41+i*3:03}")
        other=read("11_OStim" if not i else f"20_Options/OStim/Group{i:03}")
        assert first==other and all(first) and len(set(first[:12]))==12, language
        out.append(first)
    (QA/"spell-names.json").write_text(json.dumps(out,ensure_ascii=False,indent=2)+"\n","utf8")
    return 'static constexpr const char* realNames[5][34]='+json.dumps(out,ensure_ascii=False).replace('[','{').replace(']','}')+';'

ACTORS = '''
namespace RE {
enum class ActorValue { kHealth, kMagicka, kStamina };
struct Actor {
    unsigned id;
    const char* name;
    bool dead;
    auto GetFormID(){return id;}
    auto GetDisplayFullName(){return name;}
    auto GetLevel(){return 39;}
    auto IsDead(){return dead;}
    auto GetRace(){return this;}
    const char* GetName(){return "诺德人";}
    auto* AsActorValueOwner(){return this;}
    float GetActorValue(ActorValue a)const{return dead?0.f:std::array{520,350,302}[int(a)];}
    float GetActorValueMax(ActorValue a)const{return std::array{710,400,570}[int(a)];}
};
}
'''
ROSTER = '''
 for(int i=0;i<4;i++){
    RE::Actor actor{1234u+unsigned(i),std::array{"瑟拉娜","莱迪亚","索菲亚","伊莉雅"}[i],i==2};
    transform47::snapshot50::RosterMember(p,i,&actor);
 }
 t.rows=p.rows;render("rosterFirst",t,3);
 for(auto& row:p.rows){
    if(row.key.starts_with("ThrallTattoo")){row.value=scarlet::designs[10];row.flags=0;}
    if(row.key.starts_with("ThrallEyes")){row.value="猩红";row.flags=0;}
    if(row.key=="$PSQ_ThrallJoined")row.value=psq::paneltext::Format("{} 天",34);
 }
 t.rows=p.rows;render("roster",t,3);
 t.memberSlot=2;t.memberOwner=1236;render("rosterDead",t,3);
'''

SUPPLEMENT = r'''
 if(name=="souls" || name=="soulsOne" || name=="soulsEmpty"){
    const int n=name=="souls"?4:name=="soulsOne"?1:0;
    const int limit=name=="souls"?23:n;
    souls37::dialog(ops,n,limit,visibleReport);
    soulDialog=true;pg=4;
 }else if(name=="progress" || name=="rankMax"){
    panel46::State s{};s.page=panel46::Page::progress;
    auto& r=visibleReport;
    r.rank=name=="rankMax"?10:6;
    r.cooldown=25;r.cost=45;r.walk=10;r.transformed=20;r.members=0;
    if(r.rank<10)r.next=panel46::Report::Projection{30,50,12,24,1};
    r.unlocks={r.rank<10?"眷属化":"已达到最高等级"};
    ops=panel46::layout(r,s);pg=3;
 }else if(name.starts_with("spell")){
    spellpanel::Tree t;
    t.page=std::clamp(name.back()-'0',0,3);
    spellpanel::Nodes nodes{};
    using S=spellpanel::Status;
    for(size_t i=0;i<nodes.size() && name!="spellNone";++i){
       const auto& spec=spellpanel::spells[i];
       const auto state=spec.tier==0?S::known:spec.rank>4?S::rank:spec.skill>52?S::skill:spec.cost>2000?S::energy:S::ready;
       nodes[i]={realNames[psq::localization::LanguageIndex()][i],state,4,52,2000};
    }
    t.resolve(nodes);
    ops=spellpanel::layout(t,nodes,false,{});pg=5;
 }
'''

MORE = r'''
 t.potionReceipt=1;render("brewReceipt",t,2);
 for(auto name:{"souls","soulsOne","soulsEmpty","progress","rankMax","spell0","spell1","spell2","spell3","spellNone"})
    render(name,{},0);
 t={};t.tab=1;t.category=4;t.transformPart=8;
 for(int k=0;k<=2;++k){
    p={};
    p.slider("SuccubusHeight","身高",k==0?.01f:k==1?1.10f:6.f);
    p.slider("TransformChestScale04","胸部缩放",k==0?50.f:k==1?100.f:200.f);
    p.slider("SuccubusButt","臀部比例",k==0?.01f:k==1?2.f:4.f);
    t.rows=p.rows;
    render(k==0?"shapeMin":k==1?"shape":"shapeMax",t,1);
 }
 t.screen=Settings::Screen::number;
 t.selected=t.rows[1];t.dialog.low=50.;t.dialog.high=200.;t.dialog.step=1.;t.dialog.def=100.;t.value=123.;
 render("number",t,1);
'''

def create():
    native_stage()
    template=R.parents[1]/"ink-lab/locale/run.py"
    dest=QA/"fixtures"
    dest.mkdir(exist_ok=True)
    script=template.read_text("utf8")
    script=script.replace("n = lab.parents[1] / branch / 'native'", "n = lab.parent / 'live' / branch / 'native'")
    script=script.replace("qa = lab.parents[1] / 'panel-lab/qa'",f"qa = Path({str(R.parent/'qa')!r})")
    soul=(W/"main/native/PanelSouls37.inc").read_text("utf8")
    soul=soul[:soul.index("int available()")]+soul[soul.index("void dialog("):soul.index("// The existing quest")]+"}"
    spellData=labels()
    script=script.replace("put(q/'fixture.cpp',t)", f"""
t=t.replace('namespace weilong {{',{ACTORS!r}+'namespace weilong {{')
catalog=part("ScarletInk.inc",'d.options.push_back("根据等级变化");',"d.start=mark;")
assert 'std::size(scarlet::designs)' in catalog
t=t.replace('static_assert(std::size(scarlet::designs)==19);','static_assert(std::size(scarlet::designs)==19);t.dialog.options.push_back("根据等级变化");')
t=t.replace('assert(t.dialog.options.size()==18);','assert(t.dialog.options.size()==19);')
t=t.replace('t.dialog.start=16;t.positionChoice(16);render("gallery",t,1);','t.dialog.start=0;t.positionChoice(0);render("galleryAuto",t,1);t.dialog.start=18;t.positionChoice(18);render("gallery",t,1);')
page=part("PanelSnapshot50.inc","struct Page {{","    bool publish(")+part("PanelSnapshot50.inc","    void subject(","bool job(")+part("PanelSnapshot50.inc","void RosterMember(","bool RosterOverview(")
put(q/"page.inc",page)
begin=t.index(" for(int i=0;i<2;i++){{",t.index("p.read(\\"$PSQ_ThrallCapacity\\""))
end=t.index(' t={{}};t.tab=2;',begin)
t=(t[:begin]+{ROSTER!r}+t[end:]).replace('"2 / 3"','"4 / 4"')
t=t.replace('namespace souls37{{constexpr int open=77; const char* title(){{return "吸收龙魂";}}}}',{soul!r})
t=t.replace(' #include "ops.inc"',{spellData!r}+{SUPPLEMENT!r}+' #include "ops.inc"')
t=t.replace('render("allEyes",t,3);','render("allEyes",t,3);while(t.dialog.options.size()<3*Settings::perSheet)t.dialog.options.push_back("ID "+std::to_string(t.dialog.options.size()));t.choicesPage=1;render("allEyesMiddle",t,3);t.choicesPage=2;render("allEyesLast",t,3);')
pos=t.rindex(' return 0;')
t=t[:pos]+{MORE!r}+t[pos:]
put(q/'fixture.cpp',t)
""")
    (dest/"run.py").write_text(script,encoding="utf8")
    for args in ([],["--ostim"]):
        subprocess.run([sys.executable,"run.py",*args],cwd=dest,check=True)

if __name__=="__main__":create()
