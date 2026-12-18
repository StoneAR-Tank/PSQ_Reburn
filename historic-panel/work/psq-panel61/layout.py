from pathlib import Path
d=Path(__file__).resolve().parent
p=d/'native/Panel46.h';s=p.read_text('utf8')
start=s.index('    ops.push_back({"purchaseSheet"');end=s.index('\n}',start)
s=s[:start]+'''    ops.push_back({"purchaseSheet",418,163,444,394,-1,std::to_string(choice),""});
    ops.push_back({"small",493,191,331,29,-1,std::string("强化")+offer.name,""});
    ops.push_back({"gainHero",446,238,388,75,-1,"+"+std::to_string(offer.gain),""});
    ops.push_back({"centerSmall",444,320,392,28,-1,"累计强化　+"+std::to_string(r.records[choice-1])+"　→　+"+std::to_string(static_cast<long long>(r.records[choice-1])+offer.gain),""});
    ops.push_back({"row",455,386,370,28,-1,"消耗魅魔能量",number(float(offer.cost))});
    ops.push_back({"row",455,426,370,28,-1,enough?"强化后剩余":"尚缺能量",number(std::abs(r.energy-offer.cost))});
    ops.push_back({"option",556,492,91,39,74,"取消",""});
    ops.push_back({enough?"button":"disabled",669,492,156,39,enough?73:-1,enough?"确认强化":"能量不足",""});'''+s[end:]
a=s.index('        add("emblem"');b=s.index('        btn(3,1084',a)
s=s[:a]+'''        add("emblem",170,123,148,148,"","",r.rank);
        add("centerSmall",70,295,347,24,r.rank?"魅魔等级　"+std::to_string(r.rank):"魅魔身份");
        add("rankTitle",70,324,347,52,titles[std::clamp(r.rank,0,10)]);
        add("meter",75,401,338,46,"成长经验",number(r.xp)+(r.rank==10?"  ·  满级":r.threshold>0?" / "+number(r.threshold):""),0);
        add("meter",75,459,338,46,"魅魔能量",number(r.energy)+" / "+number(r.capacity),1);
        row(75,526,338,"距下一级",r.rank==10?"已满级":r.rank?number((std::max)(0.f,r.threshold-r.xp)):"—");
        row(75,560,338,"每日能量消耗",number(r.daily));btn(2,75,601,338,"等级加成与下一级解锁");
        head(474,114,348,"累计属性成长");
        constexpr std::array attr{"生命上限","法力上限","耐力上限","三项合计"};
        for(int i=0;i<4;++i)row(474,170+40*i,348,attr[i],gain(r.attributes[i]));
        head(474,377,348,"魅魔强体");
        constexpr std::array strong{"法力上限","负重上限","天赋点"};
        for(int i=0;i<3;++i){
            row(474,444+54*i,281,strong[i],gain(float(r.records[i])));
            add("upgradeIcon",772,431+54*i,50,49,std::to_string(i+1),"",r.canStrengthen?70+i:-1);
        }
        if(!r.canStrengthen)add("small",474,608,348,25,"习得魅魔强体后可强化");
        head(866,114,356,"累计吸取技能");
        std::array<int,18> order{};
        for(int i=0;i<18;++i)order[i]=i;
        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return r.skills[a]>r.skills[b];});
        for(int i=0;i<5;++i){
            int j=order[i];row(866,167+i*46,356,skillNames[j],gain(r.skills[j]));
            add("skillTrack",866,195+i*46,356,2,number(fraction(r.skills[j],r.skills[order[0]])));
        }
        row(866,409,356,"累计技能等级",number(r.skillTotal));btn(0,866,451,356,"查看全部技能");
        head(866,534,356,"种族特性");
        btn(1,866,597,356,"已获种族特性",std::to_string(r.acquired)+" 项  ›");
'''+s[b:]
s=s.replace('number(fraction(r.skills[j],r.skills[order[0]]))','std::to_string(fraction(r.skills[j],r.skills[order[0]]))')
p.write_text(s,'utf8')
for f in ['PSQAppearance.cpp','PSQAppearance.rc']:
 p=d/'native'/f;s=p.read_text('utf8');s=s.replace('kAppearanceAPI = 60','kAppearanceAPI = 61').replace('PSQ API 60 panel purchase confirmation loaded','PSQ API 61 rose gold panel loaded') if f.endswith('cpp') else s.replace('0, 60','0, 61').replace('.0.60','.0.61');p.write_text(s,'utf8')
