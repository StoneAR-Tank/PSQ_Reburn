from pathlib import Path
d=Path(__file__).resolve().parent/'native'
def edit(file,a,b):
 p=d/file;s=p.read_text('utf8');assert s.count(a)==1,a;p.write_text(s.replace(a,b),'utf8')
edit('PSQAppearance.cpp','kAppearanceAPI = 59','kAppearanceAPI = 60')
edit('PSQAppearance.cpp','PSQ API 59 panel purchases and owned hostility loaded','PSQ API 60 panel purchase confirmation loaded')
p=d/'PSQAppearance.rc';p.write_bytes(p.read_bytes().replace(b'59',b'60'))
edit('Panel46.h','        constexpr std::array offers{"强化 +10 · 1000","强化 +50 · 1000","强化 +1 · 3000"};','')
edit('Panel46.h','row(554,452+42*i,151','row(554,452+42*i,233')
edit('Panel46.h','add(r.canStrengthen?"option":"disabled",711,449+42*i,144,31,offers[i],"",r.canStrengthen?70+i:-1);','add("upgradeIcon",799,445+42*i,43,39,"","",r.canStrengthen?70+i:-1);')
edit('Panel46.h','"强化消耗魅魔能量"','"选择图标查看强化详情"')
edit('Panel46.h','inline std::vector<Op> layout','''inline void purchaseDialog(std::vector<Op>& ops,const Report& r,int choice){
    if(choice<1 || choice>3)return;
    struct Offer {const char* name;int gain,cost;};
    constexpr std::array<Offer,3> offers{{{"法力上限",10,1000},{"负重上限",50,1000},{"天赋点",1,3000}}};
    const auto offer=offers[choice-1];
    const bool enough=r.energy>=offer.cost;
    ops.push_back({"purchaseSheet",383,177,514,366,-1,"",""});
    ops.push_back({"head",419,203,442,38,-1,std::string("强化")+offer.name,""});
    ops.push_back({"row",419,264,442,26,-1,"本次提升","+"+std::to_string(offer.gain)});
    ops.push_back({"row",419,307,442,26,-1,"累计强化","+"+std::to_string(r.records[choice-1])+"  →  +"+std::to_string(static_cast<long long>(r.records[choice-1])+offer.gain)});
    ops.push_back({"row",419,350,442,26,-1,"消耗魅魔能量",std::to_string(offer.cost)});
    ops.push_back({"row",419,393,442,26,-1,"当前能量",number(r.energy)});
    ops.push_back({"option",419,466,202,43,74,"取消",""});
    ops.push_back({enough?"button":"disabled",636,466,225,43,enough?73:-1,enough?"确认强化":"能量不足",""});
}
inline std::vector<Op> layout''')
f='PanelMovie46.inc'
edit(f,'    void Paint() {','    int purchaseChoice=0;\n    void Paint() {')
edit(f,'        controls.clear();','''        if(purchaseChoice)panel46::purchaseDialog(ops,data->report,purchaseChoice);
        controls.clear();''')
edit(f,'if(o.id>=0&&(o.kind=="tab"', 'if(o.id>=0&&(!purchaseChoice||o.id==73||o.id==74)&&(o.kind=="upgradeIcon"||o.kind=="tab"')
edit(f,'        int wasTransform=transform;','        int wasTransform=transform;int previousChoice=purchaseChoice;')
edit(f,'            if(!known(id))return;','''            if(!known(id))return;
            if(purchaseChoice){
                if(id!=73 && id!=74)return;
                const int choice=purchaseChoice;
                purchaseChoice=0;state.focus=69+choice;
                if(id==73)StartPurchase59(data,choice);
                Sound(id==73?panel46::Sound::accept:panel46::Sound::back);return;
            }''')
edit(f,'if(StartPurchase59(data,id-69))Sound(panel46::Sound::accept);return;', '''{std::scoped_lock lock(mutex);if(data->purchase)return;}
                purchaseChoice=id-69;state.focus=74;Sound(panel46::Sound::accept);return;''')
edit(f,'if(state.close||wasTransform','if(previousChoice!=purchaseChoice||state.close||wasTransform')
edit(f,'if(transform&&settings.writing){settings.closeAfterWrite=true;}','if(purchaseChoice){activate(74,false);}\n                else if(transform&&settings.writing){settings.closeAfterWrite=true;}')
edit(f,'bool refresh=wasTransform','bool refresh=previousChoice!=purchaseChoice||wasTransform')
