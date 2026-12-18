"""Build the production panel in five fresh processes with no game dependency."""
from pathlib import Path
import json, subprocess, re, hashlib, sys
lab = Path(__file__).resolve().parent
branch = 'ostim' if '--ostim' in sys.argv else 'sexlab'
w = lab if branch=='sexlab' else lab/branch
n = lab.parent / 'live' / branch / 'native'
qa = Path('PSQ_WORK\\work\\ritual-tide-1215\\panel-lab\\qa')
def read(p):
    return p.read_text('utf-8-sig')
def put(p,s):
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(s, encoding='utf-8', newline='\n')
def part(name,a,b):
    t=read(n/name)
    return t[t.index(a):t.index(b,t.index(a)+1)]
# Reuse the checked panel geometry fixture. Build all generated include files
# here from the production layouts, not from previous views or a localization shim.
q=w/'qa'
for f in ('seed.inc','home.inc','page.inc','ops.inc','common.inc','ink.inc'):
    put(q/f,read(qa/f))
view=read(qa/'view.inc')
old=part('TransformView47.inc','    // Split on UTF-8 codepoint','    // v0.5: wheel')
if '    // Split on UTF-8 codepoint' in view:
    view=view[:view.index('    // Split on UTF-8 codepoint')]+old+view[view.index('    void positionChoice('):]
put(q/'view.inc',view)
t=read(qa/'fixture.cpp')
if branch=='ostim':
    # The OStim integration omits the SexLab-only AutoGenderSwitch row.
    begin=t.index('    copy.category=2;copy.rows={{"Header","read","互动框架"')
    end=t.index('\n',t.index('render("sexlab",copy,4);',begin))
    t=t[:begin]+t[end:]
    assert 'AutoGenderSwitch' not in read(n/'ScarletPages.inc')
t=t.replace('void sampleSummary(',read(n/'WeiLongPanel.inc').split('int wlSelection')[0]+'\nvoid sampleSummary(')
t=t.replace('std::string("为龙 · ")+weilong::wlBundles[g][0].name','wlLabel(g,0)')
t=t.replace('for(const auto& pack:weilong::wlBundles[g])copy.dialog.options.push_back(std::string("为龙 · ")+pack.name);',
            'for(int k=0;k<int(weilong::wlBundles[g].size());++k)copy.dialog.options.push_back(wlLabel(g,k));')
t=t.replace('"为龙 · 原色裙装"','wlLabel(0,0)').replace('"为龙 · 紫龙角"','psq::paneltext::Format("为龙 · {}",psq::paneltext::Resolve("紫龙角"))')
t=t.replace('"紫龙角 · +4"','"紫龙角"').replace('t.pages[1]=std::vector<Row>', '(*page)[3].member=" · +4"; t.pages[1]=std::vector<Row>')
for before,after,arg in (('自选 · 4 件','自选 · {} 件',4),('34 天','{} 天',34),('最高技能 · 至多 9 级','最高技能 · 至多 {} 级',9),('三项各 20 点','三项各 {} 点',20)):
    t=t.replace('"'+before+'"',f'psq::paneltext::Format("{after}",{arg})')
t=t.replace('"腹部 · 纹身图案"','psq::paneltext::Resolve("腹部")+" · "+psq::paneltext::Resolve("纹身图案")')
t=t.replace('out<<\'@\'<<name<<\'\\t\'<<pg<<"\\t-1\\n";',r"""out<<'@'<<name<<'\t'<<pg<<"\t-1\t"<<roles.at(ops.size())<<"\t"<<roles.at(ops.size()+1)<<"\n";""")
t=t.replace('int main(){','''int main(){
 auto language=psq::localization::LanguageIndex();
 std::string_view last;
 for(const auto& e:psq::paneltext::scarletEntries){
    assert(!e.key.empty() && last<e.key);last=e.key;
    auto s=psq::paneltext::Resolve(e.key);
    assert(!s.empty() && s==e.values[language]);
    assert(language||s==e.key);
 }
 for(auto& item:scarlet::inventory)assert(!psq::paneltext::Resolve(item.name).empty());
 assert(psq::paneltext::Resolve("[Mod] TEST.esp 原始装备")=="[Mod] TEST.esp 原始装备");
 assert(psq::paneltext::Format("确定解除与「{}」的眷属关系？",std::string("Foo{0}")).contains("Foo{0}"));
 assert(psq::paneltext::Format("当前吸取效率  {:.2f} ×",1.25).contains("1.25"));
 assert(psq::paneltext::Format("{} – {}    步长 {}",0,99,3).contains("99"));
 assert(psq::paneltext::Format("背包小瓶   {}",18).contains("18"));
''')

t=t.replace('namespace weilong {','\nnamespace RE {\nenum class ActorValue { kHealth, kMagicka, kStamina };\nstruct Actor {\n    unsigned id;\n    const char* name;\n    bool dead;\n    auto GetFormID(){return id;}\n    auto GetDisplayFullName(){return name;}\n    auto GetLevel(){return 39;}\n    auto IsDead(){return dead;}\n    auto GetRace(){return this;}\n    const char* GetName(){return "诺德人";}\n    auto* AsActorValueOwner(){return this;}\n    float GetActorValue(ActorValue a)const{return dead?0.f:std::array{520,350,302}[int(a)];}\n    float GetActorValueMax(ActorValue a)const{return std::array{710,400,570}[int(a)];}\n};\n}\n'+'namespace weilong {')
catalog=part("ScarletInk.inc",'d.options.push_back("根据等级变化");',"d.start=mark;")
assert 'std::size(scarlet::designs)' in catalog
t=t.replace('static_assert(std::size(scarlet::designs)==19);','static_assert(std::size(scarlet::designs)==19);t.dialog.options.push_back("根据等级变化");')
t=t.replace('assert(t.dialog.options.size()==18);','assert(t.dialog.options.size()==19);')
t=t.replace('t.dialog.start=16;t.positionChoice(16);render("gallery",t,1);','t.dialog.start=0;t.positionChoice(0);render("galleryAuto",t,1);t.dialog.start=18;t.positionChoice(18);render("gallery",t,1);')
page=part("PanelSnapshot50.inc","struct Page {","    bool publish(")+part("PanelSnapshot50.inc","    void subject(","bool job(")+part("PanelSnapshot50.inc","void RosterMember(","bool RosterOverview(")
put(q/"page.inc",page)
begin=t.index(" for(int i=0;i<2;i++){",t.index("p.read(\"$PSQ_ThrallCapacity\""))
end=t.index(' t={};t.tab=2;',begin)
t=(t[:begin]+'\n for(int i=0;i<4;i++){\n    RE::Actor actor{1234u+unsigned(i),std::array{"瑟拉娜","莱迪亚","索菲亚","伊莉雅"}[i],i==2};\n    transform47::snapshot50::RosterMember(p,i,&actor);\n }\n t.rows=p.rows;render("rosterFirst",t,3);\n for(auto& row:p.rows){\n    if(row.key.starts_with("ThrallTattoo")){row.value=scarlet::designs[10];row.flags=0;}\n    if(row.key.starts_with("ThrallEyes")){row.value="猩红";row.flags=0;}\n    if(row.key=="$PSQ_ThrallJoined")row.value=psq::paneltext::Format("{} 天",34);\n }\n t.rows=p.rows;render("roster",t,3);\n t.memberSlot=2;t.memberOwner=1236;render("rosterDead",t,3);\n'+t[end:]).replace('"2 / 3"','"4 / 4"')
t=t.replace('namespace souls37{constexpr int open=77; const char* title(){return "吸收龙魂";}}','namespace souls37 {\nusing psq::localization::Display;\nconstexpr int open=77, less=78, more=79, all=80, accept=81, back=82, quantity=83;\nconstexpr int xpPerSoul=1000;\nconstexpr float fraction=.25f;\nconst char* title(){return Display("吸收龙魂","Absorb souls","ドラゴンソウル吸収","吸收龍魂", "용의 영혼 흡수");}\nvoid dialog(std::vector<panel46::Op>& ops,int n,int limit,const panel46::Report& r){\n    ops={{"header",0,0,1280,86,-1,title(),""}};\n    ops.push_back({"head",150,127,980,40,-1,title(),""});\n    ops.push_back({"row",150,192,980,36,-1,Display("持有龙魂","Available souls","所持ソウル","持有龍魂", "보유한 용의 영혼"),std::to_string(limit)});\n    if(limit>0){\n        ops.push_back({"option",150,260,75,36,less,"−",""});\n        ops.push_back({"range",241,255,596,46,quantity,Display("吸收数量","Quantity","吸収数","吸收數量", "흡수할 수량"),std::format("{}|{}|1|{}|1|0",n,limit>1?double(n-1)/(limit-1):0.,limit)});\n        ops.push_back({"option",853,260,75,36,more,"+",""});\n        ops.push_back({"option",945,260,185,36,all,Display("全部","All","すべて","全部", "전체"),""});\n    }\n    ops.push_back({"row",150,346,980,36,-1,Display("魅魔经验","Succubus experience","サキュバス経験値","魅魔經驗", "서큐버스 경험치"),std::format("+{}",int64_t(n)*xpPerSoul)});\n    const float gain=(std::max)(0.f,(std::min)(r.capacity-r.energy,r.capacity*fraction*n));\n    ops.push_back({"row",150,401,980,36,-1,Display("可恢复能量","Energy restored","回復エネルギー","可恢復能量", "회복할 에너지"),"+"+panel46::number(gain)});\n    ops.push_back({"small",150,466,980,32,-1,Display("每个龙魂提供 1000 经验，恢复能量上限的 25%。","Each soul gives 1,000 XP and restores 25% of maximum energy.","1ソウルで経験値1000と最大エネルギーの25%を回復。","每個龍魂提供 1000 經驗，恢復能量上限的 25%。", "용의 영혼 하나당 경험치 1000을 얻고 최대 에너지의 25%를 회복합니다."),""});\n    ops.push_back({"option",682,550,210,40,back,Display("返回","Back","戻る","返回", "뒤로"),""});\n    if(n>0)ops.push_back({"option",918,550,212,40,accept,Display("确认吸收","Confirm","吸収する","確認吸收", "흡수 확인"),"","confirm"});\n}\n}')
t=t.replace(' #include "ops.inc"','static constexpr const char* realNames[5][34]={{"绯焰之吻", "霜吻之刺", "心弦雷矢", "绯莲火球", "寒梦冰旋", "同心雷链", "欲火焚心", "冰棘贯心", "绯雷断魂", "绯莲焚世", "永夜霜暴", "绯夜雷罚", "勇气", "镇静", "恐惧", "愤怒", "振奋", "冷静", "溃退", "狂乱", "鼓励", "和平", "乱心", "暴乱", "木肤", "石肤", "铁肤", "甲肤", "龙肤", "瘫痪", "快速治愈", "急救", "治愈（他人）", "大治愈"}, {"Crimson Flame Kiss", "Frostkiss Spike", "Heartstring Bolt", "Scarlet Lotus Fireball", "Frost-Dream Vortex", "Heartbound Chain Lightning", "Heartfire", "Heartpiercing Ice", "Soulrending Bolt", "Scarlet Lotus Inferno", "Evernight Blizzard", "Crimson Night Judgment", "the courage", "and calm.", "Fear", "and anger.", "The excitement", "calmed", "Received", "the crazy.", "encouraged", "Peace", "The confusion.", "The Rebellion", "The wood.", "the stone", "The iron skin", "The skin", "The skin.", "The paralysis.", "fast healing.", "The Emergency", "Healing of others", "Great healing."}, {"緋炎の口づけ", "霜の口づけ", "心弦の雷矢", "緋蓮の火球", "氷夢の渦", "心を結ぶ連鎖雷", "欲火の焦心", "心を貫く氷棘", "魂を断つ緋雷", "緋蓮の大炎獄", "常夜の吹雪", "緋夜の雷罰", "勇気", "落ち着く", "恐怖", "怒り", "刺激", "落ち着く", "崩壊", "狂気", "奨励", "平和", "混乱", "暴動", "木の皮", "石皮", "鉄の皮", "皮膚", "ドラゴン", "麻痺", "迅速な癒し", "緊急救助", "癒し(他者)", "大治癒"}, {"緋焰之吻", "霜吻之刺", "心絃雷矢", "緋蓮火球", "寒夢冰旋", "同心雷鏈", "慾火焚心", "冰棘貫心", "緋雷斷魂", "緋蓮焚世", "永夜霜暴", "緋夜雷罰", "勇氣", "鎮靜", "恐懼", "憤怒", "振奮", "冷靜", "潰退", "狂亂", "鼓勵", "和平", "亂心", "暴亂", "木膚", "石膚", "鐵膚", "甲膚", "龍膚", "癱瘓", "快速治癒", "急救", "治癒（他人）", "大治癒"}, {"홍염의 입맞춤", "서리 입맞춤의 가시", "심금을 울리는 번개 화살", "홍련의 화염구", "서릿꿈의 소용돌이", "연심의 연쇄 번개", "마음을 태우는 욕망", "심장을 꿰뚫는 얼음 가시", "영혼을 가르는 진홍 번개", "홍련의 대화재", "영원한 밤의 서리 폭풍", "진홍빛 밤의 뇌벌", "용기", "평온", "공포", "분노", "고무", "진정", "패주", "광란", "격려", "평화", "혼란스러운", "소요", "나무 피부", "돌 피부", "강철 피부", "갑옷 피부", "드론 피부", "마비", "빠른 치유", "응급 치유", "타인 치유", "광역 치유"}};'+'\n if(name=="souls" || name=="soulsOne" || name=="soulsEmpty"){\n    const int n=name=="souls"?4:name=="soulsOne"?1:0;\n    const int limit=name=="souls"?23:n;\n    souls37::dialog(ops,n,limit,visibleReport);\n    soulDialog=true;pg=4;\n }else if(name=="progress" || name=="rankMax"){\n    panel46::State s{};s.page=panel46::Page::progress;\n    auto& r=visibleReport;\n    r.rank=name=="rankMax"?10:6;\n    r.cooldown=25;r.cost=45;r.walk=10;r.transformed=20;r.members=0;\n    if(r.rank<10)r.next=panel46::Report::Projection{30,50,12,24,1};\n    r.unlocks={r.rank<10?"眷属化":"已达到最高等级"};\n    ops=panel46::layout(r,s);pg=3;\n }else if(name.starts_with("spell")){\n    spellpanel::Tree t;\n    t.page=std::clamp(name.back()-\'0\',0,3);\n    spellpanel::Nodes nodes{};\n    using S=spellpanel::Status;\n    for(size_t i=0;i<nodes.size() && name!="spellNone";++i){\n       const auto& spec=spellpanel::spells[i];\n       const auto state=spec.tier==0?S::known:spec.rank>4?S::rank:spec.skill>52?S::skill:spec.cost>2000?S::energy:S::ready;\n       nodes[i]={realNames[psq::localization::LanguageIndex()][i],state,4,52,2000};\n    }\n    t.resolve(nodes);\n    ops=spellpanel::layout(t,nodes,false,{});pg=5;\n }\n'+' #include "ops.inc"')
t=t.replace('render("allEyes",t,3);','render("allEyes",t,3);while(t.dialog.options.size()<3*Settings::perSheet)t.dialog.options.push_back("ID "+std::to_string(t.dialog.options.size()));t.choicesPage=1;render("allEyesMiddle",t,3);t.choicesPage=2;render("allEyesLast",t,3);')
pos=t.rindex(' return 0;')
t=t[:pos]+'\n t.potionReceipt=1;render("brewReceipt",t,2);\n for(auto name:{"souls","soulsOne","soulsEmpty","progress","rankMax","spell0","spell1","spell2","spell3","spellNone"})\n    render(name,{},0);\n t={};t.tab=1;t.category=4;t.transformPart=8;\n for(int k=0;k<=2;++k){\n    p={};\n    p.slider("SuccubusHeight","身高",k==0?.01f:k==1?1.10f:6.f);\n    p.slider("TransformChestScale04","胸部缩放",k==0?50.f:k==1?100.f:200.f);\n    p.slider("SuccubusButt","臀部比例",k==0?.01f:k==1?2.f:4.f);\n    t.rows=p.rows;\n    render(k==0?"shapeMin":k==1?"shape":"shapeMax",t,1);\n }\n t.screen=Settings::Screen::number;\n t.selected=t.rows[1];t.dialog.low=50.;t.dialog.high=200.;t.dialog.step=1.;t.dialog.def=100.;t.value=123.;\n render("number",t,1);\n'+t[pos:]
put(q/'fixture.cpp',t)

cmd=read(qa/'test.cmd').split('set "native=')[0]+f'''cl /EHsc /nologo /std:c++latest /utf-8 /I"{n}" /Iqa qa\\fixture.cpp /Foqa\\fixture.obj /Feqa\\fixture.exe || exit /b 1\n'''
put(w/'test.cmd',cmd)
subprocess.run(['cmd.exe','/d','/c','test.cmd'],cwd=w,check=True)
cn={}
report={}
for code in ('sc','en','ja','tw','ko'):
    root=w/code
    (root/'qa').mkdir(parents=True,exist_ok=True)
    put(root/'Data/SKSE/Plugins/PSQ/Language.txt',code+'\n')
    subprocess.run([q/'fixture.exe'],cwd=root,check=True)
    views={}; keys={};raw=[]
    for line in read(root/'qa/views.tsv').splitlines():
        if line.startswith('@'):
            name,pg,focus,hint,pad=line[1:].split('\t')
            frame=views[name]=[int(pg),[],int(focus),[]]
            keys[name]=[hint,pad]
            continue
        k,x,y,wi,h,i,a,b,role=line.split('\t')
        x,y,wi,h,i=map(int,(x,y,wi,h,i))
        frame[1]+=[k,x,y,wi,h,i,a,b]
        frame[3].append(role)
        if code=='en':
            for value in [a,b]:
                if re.search('[\u3400-\u9fff]',value):raw.append(value)
        assert '$PSQ' not in a+b,(name,a,b)
    for name,d in views.items():
        d[3].extend(keys[name])
        fixed=[(d[1][i:i+6])for i in range(0,len(d[1]),8)]
        if code=='sc':cn[name]=fixed,d[3][:-2]
        else:assert cn[name]==(fixed,d[3][:-2]),name
    assert set(cn)==set(views)
    if branch=='ostim':
        other=json.loads(read(lab/f'views-{code}.json'))
        assert other.pop('sexlab')
        assert views==other, [k for k,d in views.items() if other.get(k)!=d]
    out=w/f'views-{code}.json'
    put(out,json.dumps(views,ensure_ascii=False))
    report[code]={'views':len(views),'ops':sum(len(d[1])//8 for d in views.values()),'sha256':hashlib.sha256(out.read_bytes()).hexdigest()}
    if raw:
        print('EN original names or unresolved',sorted(set(raw)))
        report[code]['sourceValues']=sorted(set(raw))
    print(code,report[code]['views'],report[code]['ops'],flush=True)
put(w/'verification.json',json.dumps(report,ensure_ascii=False,indent=2))
