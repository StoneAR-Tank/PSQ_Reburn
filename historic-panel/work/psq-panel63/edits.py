from pathlib import Path
d=Path(__file__).resolve().parent
build=Path.home()/'TOOLS_ROOT/psq04-build/source/native'
def replace(name,pairs):
 s=(build/name).read_text('utf8')
 for a,b in pairs:
  assert a in s,(name,a)
  s=s.replace(a,b)
 (d/'native'/name).write_text(s,'utf8')
s=(build/'Panel46.h').read_text('utf8')
a=s.index('inline void purchaseDialog');b=s.index('    const bool enough',a)
table='''struct Offer { const char* name; int gain,cost,button,attribute; };
inline constexpr std::array<Offer,5> offers{{
    {"法力上限",10,1000,70,1},{"负重上限",50,1000,71,-1},{"天赋点",1,3000,72,-1},
    {"生命上限",10,1000,75,0},{"耐力上限",10,1000,76,2}
}};
inline int choiceForButton(int button){
    for(size_t i=0;i<offers.size();++i)if(offers[i].button==button)return int(i+1);
    return 0;
}
inline void purchaseDialog(std::vector<Op>& ops,const Report& r,int choice){
    if(choice<1 || choice>int(offers.size()))return;
    const auto& offer=offers[choice-1];
'''
home='''        head(474,114,348,"属性成长与强化");
        constexpr std::array purchaseOrder{4,1,5,2,3};
        float poolTotal=r.attributes[3];
        for(int i=0;i<int(purchaseOrder.size());++i){
            const int choice=purchaseOrder[i], y=171+75*i;
            const auto& offer=offers[choice-1];
            const int purchased=r.records[choice-1];
            const float drained=offer.attribute>=0?r.attributes[offer.attribute]:0.f;
            row(474,y,281,offer.name,gain(drained+purchased));
            if(offer.attribute>=0){
                add("small",474,y+30,270,24,"吸取 "+gain(drained)+"　强化 "+gain(float(purchased)));
                poolTotal+=purchased;
            }
            add("upgradeIcon",772,y-8,50,49,std::to_string(choice),"",r.canStrengthen?offer.button:-1);
        }
        row(474,565,348,"三项合计",gain(poolTotal));
        if(!r.canStrengthen)add("small",474,608,348,25,"魅魔等级达到 4 级后可强化");
'''
replace('Panel46.h',[(s[a:b],table),('std::array<int,4> records','std::array<int,5> records'),(s[s.index('        head(474,114'):s.index('        head(866,114')],home)])
replace('PanelMovie46.inc',[('state.focus=69+choice','state.focus=panel46::offers[choice-1].button'),('id>=70 && id<=72','panel46::choiceForButton(id)!=0'),('purchaseChoice=id-69','purchaseChoice=panel46::choiceForButton(id)')])
replace('PanelRead46.inc',[('"PSQ_Growth_RacialTraits"}','"PSQ_Growth_RacialTraits","PSQ_Growth_StrongBody_Health","PSQ_Growth_StrongBody_Stamina"}'),('counts.size()!=4','(counts.size()!=4 && counts.size()!=6)'),('std::copy_n(counts.begin(),4,r.records.begin());','std::copy_n(counts.begin(),3,r.records.begin());\n    if(counts.size()==6){r.records[3]=counts[4];r.records[4]=counts[5];}\n    ')])
apply='''// Called inside the existing purchase ticket, after reservation of the energy cost.
bool ApplyPool63(RE::StaticFunctionTag* tag,RE::TESQuest* owner,int choice,int ticket){
    if((choice!=4 && choice!=5) || !CanBuy59(tag,owner,choice,ticket))return false;
    auto* player=RE::PlayerCharacter::GetSingleton();
    auto* av=player?player->AsActorValueOwner():nullptr;
    if(!av)return false;
    auto type=choice==4?RE::ActorValue::kHealth:RE::ActorValue::kStamina;
    const float before=av->GetBaseActorValue(type);
    const float after=before+panel46::offers[choice-1].gain;
    if(!std::isfinite(after) || after-before!=panel46::offers[choice-1].gain)return false;
    av->SetActorValue(type,after);
    if(av->GetBaseActorValue(type)==after)return true;
    av->SetActorValue(type,before);
    return false;
}
'''
replace('PanelPurchase59.inc',[('choice>3','choice>int(panel46::offers.size())'),('class PurchaseReply59',apply+'\nclass PurchaseReply59'),('constexpr std::array gain{10,50,1};\n            current->report.records[c-1]+=gain[c-1];','current->report.records[c-1]+=panel46::offers[c-1].gain;')])
replace('PSQAppearance.cpp',[('kAppearanceAPI = 62','kAppearanceAPI = 63'),('API 62 settings and appearance','API 63 growth purchases'),(' vm->RegisterFunction("CanBuy",',' vm->RegisterFunction("ApplyPool63","PSQSettings59",growth45::ApplyPool63);\n vm->RegisterFunction("CanBuy",')])
replace('PSQAppearance.rc',[('0, 62','0, 63'),('.0.62','.0.63')])
s=(d.parent/'psq-settings59/src/PSQSettings59.psc').read_text('utf8')
s=s.replace('int Function Purchase','bool Function ApplyPool63(Quest owner, int choice, int session) global native\nint Function Purchase').replace('        If choice == 2 &&','''        string poolKey = "PSQ_Growth_StrongBody_Health"
        If choice == 5
            poolKey = "PSQ_Growth_StrongBody_Stamina"
        EndIf
        If choice >= 4 && StorageUtil.GetIntValue(owner.PlayerRef, poolKey, 0) > 2147483637
            result = 0
        ElseIf choice == 2 &&''').replace('        Else\n            If choice == 1','''        ElseIf choice >= 4 && !ApplyPool63(owner, choice, session)
            owner.SuccubusEnergy.Mod(price)
        Else
            If choice == 1''').replace('            owner.RecordStrongBodyPurchase(choice)','''            If choice >= 4
                StorageUtil.AdjustIntValue(owner.PlayerRef, poolKey, 10)
            Else
                owner.RecordStrongBodyPurchase(choice)
            EndIf''')
(d/'src/PSQSettings59.psc').write_text(s,'utf8')
s=(d.parent/'psq-panel61/renderer.as').read_text('utf8')
pos=s.index('   else{s.moveTo(0,-15)') if '   else{s.moveTo(0,-15)' in s else s.index(' else{s.moveTo(0,-15)')
s=s[:pos]+''' else if(n==4){s.moveTo(0,13);s.curveTo(-17,0,-11,-8);s.curveTo(-6,-15,0,-7);s.curveTo(8,-16,12,-8);s.curveTo(16,-1,0,13);s.endFill();s.moveTo(-7,-4);s.lineTo(-5,-6);}
 else if(n==5){s.moveTo(-10,11);s.curveTo(-15,-7,12,-14);s.curveTo(13,7,-10,11);s.endFill();s.moveTo(-12,15);s.lineTo(7,-8);s.moveTo(-4,5);s.lineTo(3,4);}
'''+s[pos:]
(d/'renderer.as').write_text(s,'utf8')
s=(d.parent/'psq-panel61/home.cpp').read_text('utf8').replace('i<=3;++i)emit("purchase','i<=5;++i)emit("purchase').replace('r.records={30,150,2,12}','r.records={30,150,2,0,0}')
(d/'home.cpp').write_text(s,'utf8')
s=(d.parent/'psq-panel61/render.cjs').read_text('utf8').replace('choice<=3','choice<=5').replace('await click(69+choice)','await click([70,71,72,75,76][choice-1])').replace("if(choice==2)await shot('confirm')","if(choice==4)await shot('confirm')")
(d/'render.cjs').write_text(s,'utf8')
