"""Compile the actual UI layouts against deterministic offline inputs."""
import sys,subprocess
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
from kit import *
p=w/'qa'
def section(filename,a,b):
 s=read(n/filename)
 return s[s.index(a):s.index(b,s.index(a)+1)]
s=section("TransformView47.inc","struct Settings {","    int originatingRow=")
s=s.replace('    #include "OtherSettings62.inc"','')
s+=section("TransformView47.inc","    static std::string hex","    // v0.5: wheel")
s+=section("TransformView47.inc","    void positionChoice(","    void acceptChoice(")
s+=r'''
    void request(Task t,double v=0,bool confirmed=false){pending=1;writing=t==Task::commit;}
    int originatingRow=-1;bool toggleBatch=false;std::optional<double> choiceBeforeWrite;
    static const char* writeFailed(){return "写入失败";}
'''+section('TransformView47.inc','    bool accepts(int id)','    Sound choose(int id')+r'''
};
'''
put(p/'view.inc',s)
put(p/'common.inc',section("TransformPanel47.inc","std::string translate","std::shared_ptr<Result> active;"))
put(p/'ops.inc',section("PanelMovie46.inc",'        constexpr std::array tabs','        uiMovie->SetVariable("_root.sgMotion"')+
    section("PanelMovie46.inc",'        for(int n=0;n<int(tabs.size())','        if(purchaseChoice)panel46::purchaseDialog')+
    'std::vector<std::string> roles;\nbool pendingPurchase=false,recordsReady=true;\n'+
    section("PanelMovie46.inc",'        for(auto& op:ops){','        const bool rolesChanged='))
put(p/'home.inc',section("PanelMovie46.inc",'            spellpanel::entry(ops);','            if(!message.empty())'))
put(p/'ink.inc',section("ScarletInk.inc","namespace ink50","bool start(Job& j)")+
    section("ScarletInk.inc","bool blocked(","void handle(int id,")+'}\n')
put(p/'page.inc',section("PanelSnapshot50.inc","struct Page {","    bool publish(")+'};\n')
put(p/'seed.inc',section("ScarletGearRows.inc","constexpr std::array headName","bool ready("))
q=subprocess.run(['cmd.exe','/d','/c','qa\\test.cmd'],cwd=w)
q.check_returncode()
tests={};targets={}
for line in (p/'views.tsv').read_text('utf8').splitlines():
 if line.startswith('@'):
    name,pg,focus=line[1:].split('\t')
    tests[name]=[int(pg),[],int(focus),[]]
    targets[name]={};continue
 k,x,y,wi,h,i,a,b,role=line.split('\t')
 x,y,wi,h,i=map(int,(x,y,wi,h,i))
 if i>=0 and k not in ('emblem','meter'):
    assert i not in targets[name],(name,k,i,a,role,targets[name].get(i))
    assert x>=0 and y>=0 and x+wi<=1280 and y+h<=720,(name,i,x,y,wi,h)
    targets[name][i]=[x,y,wi,h,a,b]
 tests[name][1]+=[k,x,y,wi,h,i,a,b]
 tests[name][3].append(role)
for name,d in tests.items():
 d[-1]+=['滚轮调整','手柄操作']
print('checked layouts',len(tests),'controls',sum(map(len,targets.values())))
assert {84,77}<=targets['home'].keys()
assert {260,261,262,263,264,265,266}<=targets['TRX'].keys()
assert all(i not in targets['off'] for i in range(260,271))
assert len(set(range(240,245))&targets['ink'].keys())==5
assert all(i in targets['audio'] for i in range(290,297))
assert all('扶她能力' not in str(d) for d in tests.values())
assert all(any(t[4]==key for t in targets['roster'].values()) for key in ['眷属纹身','眼睛材质'])
print('geometry and identity OK')
put(p/'views.json',json.dumps(tests,ensure_ascii=False))
put(p/'targets.json',json.dumps(targets,ensure_ascii=False))
