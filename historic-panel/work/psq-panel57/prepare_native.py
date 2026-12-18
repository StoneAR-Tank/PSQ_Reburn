from pathlib import Path
d=Path(__file__).resolve().parent/'native'
def patch(file,pairs):
 p=d/file;s=p.read_text('utf8')
 for a,b in pairs:
  assert s.count(a)>=1,a
  s=s.replace(a,b)
 p.write_text(s,'utf8')
patch('PSQAppearance.cpp',[('kAppearanceAPI = 56','kAppearanceAPI = 57'),('PSQ API 56 differential equipment and model refresh loaded','PSQ API 57 panel navigation loaded')])
patch('PSQAppearance.rc',[('0, 56','0, 57'),('0.56','0.57')])
patch('Runtime34.inc',[('return StoredMode(j,"AbilityManagementMode",true);','auto& mode=j.field("AbilityManagementMode"); if(mode.GetSInt()!=1) mode.SetSInt(1); return 1;')])
patch('TransformPanel47.inc',[('#include "PanelRoutes48.inc"','#include "PanelRoutes48.inc"\n,\n#include "PanelRoutes57.inc"'),('tab==2?"Panel50_Drain"', 'tab==5?"Panel57_Shape":tab==4?"Panel57_Other":tab==2?"Panel50_Drain"'),('if(!ok && task==Task::draw)','if(!ok && tab<=3 && task==Task::draw)')])
patch('PanelMovie46.inc',[('"吸取设置","眷属信息"','"吸取设置","眷属信息","其他设置"'),('90,91,93,94','90,91,93,94,95'),('n<4;++n)ops','n<int(tabs.size());++n)ops'),('311+n*177,21,163','309+n*152,21,145'),('id==93||id==94','id==93||id==94||id==95'),('id==93?2:3','id==93?2:id==94?3:4')])
patch('TransformView47.inc',[
 ('int tab=1;', 'int memberSlot=-1;\n    int tab=1;'),
 ('"能力与加成","触发与消耗"','"能力与加成","触发与消耗","身体形态变化"'),
 ('std::vector<const Row*> filtered()', '''bool rosterDetail() const {return std::any_of(rows.begin(),rows.end(),[](const Row& r){return r.key=="ThrallSkillsBack";});}
    bool hasMember(int slot) const {return std::any_of(rows.begin(),rows.end(),[&](const Row& r){return r.slot==slot && r.owner;});}
    std::vector<const Row*> filtered()'''),
 ('if(tab!=1||group(r.key)==category)result.push_back(&r);','''{
            if(tab==3){
                if(r.key=="SuccubusCurseSpell" || r.key=="SuccubusArousalCloakSpell")continue;
                if(!rosterDetail() && (r.slot!=memberSlot || r.key=="Header"))continue;
            }
            if(tab!=1 || category==4 || group(r.key)==category)result.push_back(&r);
        }'''),
 ('selected,v,tab,confirmed','selected,v,tab==1 && category==4?5:tab,confirmed'),
 ('tab=section;sheet','tab=section;memberSlot=-1;sheet'),
 ('rows=std::move(r->rows);sheet','rows=std::move(r->rows);if(tab==3 && memberSlot>=0 && !hasMember(memberSlot))memberSlot=-1;sheet'),
 ('if(tab!=1)add("head",54,100,1160,36,tab==2?"吸取设置":"眷属信息");','''if(tab==3){
                add("head",54,100,315,36,"眷属名册");
                if(!rosterDetail()){
                    btn(60,54,151,302,"契约总览",memberSlot<0?"◆":"");
                    for(int i=0;i<4;++i){
                        const auto it=std::find_if(rows.begin(),rows.end(),[i](const Row& r){return r.slot==i && r.owner;});
                        if(it!=rows.end())btn(61+i,54,200+48*i,302,it->member,i==memberSlot?"◆":"");
                    }
                }
                std::string title=rosterDetail()?"技能明细":"契约总览";
                if(!rosterDetail() && memberSlot>=0)for(const auto& r:rows)if(r.slot==memberSlot){title=r.member;break;}
                add("head",401,100,826,36,title);
                if(!pending && memberSlot<0 && !rosterDetail() && !hasMember(0) && !hasMember(1) && !hasMember(2) && !hasMember(3))
                    add("small",54,216,300,32,"尚未缔结眷属契约");
            }else if(tab!=1)add("head",54,100,1160,36,tab==2?"吸取设置":"其他设置");'''),
 ('i<4;++i)btn(i,52+i*299,109,279','i<int(categories.size());++i)btn(i,52+i*239,109,224'),
 ('bool off=(r.flags&1)||r.kind=="read";','''bool off=(r.flags&1)||r.kind=="read";
                if(tab==3){
                    const int width=392;
                    x=401+j/split*421;
                    add(off?(r.key=="Header"?"head":"row"):"option",x,y,width,30,r.label,r.value,off?-1:rowId(j));
                    continue;
                }
                if(r.key=="Header"){add("head",x,y,567,30,r.label);continue;}'''),
 ('if(tab==1&&screen==Screen::rows&&id>=0&&id<4){category=id;sheet=0;return Sound::accept;}','''if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !rosterDetail()){memberSlot=id-61;sheet=0;return Sound::accept;}
        if(tab==1&&screen==Screen::rows&&id>=0&&id<int(categories.size())){
            const bool reload=(category==4)!=(id==4);
            category=id;sheet=0;
            if(reload){rows.clear();request(Task::draw);}
            return Sound::accept;
        }''')])
