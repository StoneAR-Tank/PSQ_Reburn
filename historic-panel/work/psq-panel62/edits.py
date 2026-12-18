from probe import *
native=Path.home()/'TOOLS_ROOT/psq04-build/source/native'
def mod(name,fn):
 s=(native/name).read_text('utf8');new=fn(s);assert new!=s,name
 (d/'native'/name).write_text(new,'utf8')
def replace(name,pairs):
 def edit(s):
  for a,b in pairs:assert a in s,a;s=s.replace(a,b,1)
  return s
 mod(name,edit)
replace('PSQAppearance.cpp',[('kAppearanceAPI = 61','kAppearanceAPI = 62'),('API 61 rose gold panel','API 62 settings and appearance')])
mod('PSQAppearance.rc',lambda s:s.replace('0, 61','0, 62').replace('.0.61','.0.62'))
# Derive a fixed option-to-section table from every row emitted by the shipped callback.
p=parse((v.live/'scripts/playersuccubusmenu.pex').read_bytes());groups={}
for op,args,raw in decode(p,functions(p)['','panel57_other'])[-1]:
 if op!='static' or args[1][1].lower() not in ('textrow','sliderrow','togglerow','colorrow'):continue
 key,label=[x[1] for x in args[4:6]]
 if key=='Header':grp=label;groups[grp]=[]
 else:groups[grp].append(key)
order=[('$PSQ_EnergyBarHeader',0),('$PSQ_DragonbornTattooSettings',1),('$PSQ_TattooSettings',1),('$PSQ_PSQSuccubusEye',1),('$PSQ_PSQRape',2),('$PSQ_Lure',2),('$PSQ_PSQFlying',2),('$PSQ_Familiar',2),('$PSQ_OtherSettings',2)]
assert set(groups)==set(k for k,i in order)
entries=['    {"'+k+'",'+str(i)+',{"'+'","'.join(groups[k])+'"}},' for k,i in order]
(d/'native/OtherSettings62.inc').write_text('''// Classify controls by their stable VM keys before translating section titles.
struct OptionGroup {const char* title;int category;std::vector<const char*> keys;};
static void groupOther(std::vector<Row>& rows){
    static const std::vector<OptionGroup> groups{
'''+ '\n'.join(entries)+'''
    };
    std::vector<Row> result;result.reserve(rows.size()+1);
    std::vector<bool> used(rows.size());
    for(const auto& group:groups){
        bool titled=false;
        for(size_t i=0;i<rows.size();++i){
            if(used[i])continue;
            auto it=std::find_if(group.keys.begin(),group.keys.end(),[&](auto key){return _stricmp(key,rows[i].key.c_str())==0;});
            if(it==group.keys.end())continue;
            if(!titled){result.push_back({"Header","read",transform47::translate(group.title),"",1});titled=true;}
            rows[i].key=*it;result.push_back(std::move(rows[i]));used[i]=true;
        }
    }
    for(size_t i=0;i<rows.size();++i)if(!used[i] && _stricmp("Header",rows[i].key.c_str())!=0){
        result.push_back(std::move(rows[i]));
    }
    rows=std::move(result);
}
''','utf8')
# Preserve category per actual item, independent of translated header text.
f=d/'native/OtherSettings62.inc';s=f.read_text('utf8').replace('bool titled=false;','bool titled=false;').replace('group.title),"",1','group.title),"",1,group.category').replace('rows[i].key=*it;','rows[i].slot=group.category;rows[i].key=*it;').replace('        result.push_back(std::move(rows[i]));\n    }','        rows[i].slot=2;result.push_back(std::move(rows[i]));\n    }');f.write_text(s,'utf8')
replace('TransformView47.inc',[('    bool rosterDetail()', '    #include "OtherSettings62.inc"\n    bool rosterDetail()'),('if(tab==2 || tab==4){','if(tab==4 && r.slot!=category)continue;\n            if(tab==2){'),('rows=std::move(r->rows);if(tab==3','rows=std::move(r->rows);if(tab==4)groupOther(rows);if(tab==3')])
replace('GameplayMigration.inc',[('if (index == 5 && rank < 7) enabled = false;','if (index == 10 || (index == 5 && rank < 7)) enabled = false;')])
replace('GameplayFlow.inc',[(' : next == 4 ? getSpell("FortifyMSGBoxSpell") : nullptr',' : nullptr'),('if ((next == 2 || next == 4) && !special)','if (next == 2 && !special)')])
replace('PanelRead46.inc',[('"欲毒","强体"','"欲毒","面板属性强化"'),('auto* player=RE::PlayerCharacter::GetSingleton();\n        auto* spell=j.prop<RE::SpellItem>("FortifyMSGBoxSpell");\n        r.canStrengthen=r.rank>0 && player && spell && player->HasSpell(spell);','r.canStrengthen=r.rank>=psq::rules::UnlockRank(10);')])
replace('PanelPurchase59.inc',[('auto* spell=j.prop<RE::SpellItem>("FortifyMSGBoxSpell");',''),('return spell && player && player->HasSpell(spell) && runtime34::Succubus(j)','return player && runtime34::Rank(j)>=psq::rules::UnlockRank(10) && runtime34::Succubus(j)')])
replace('Panel46.h',[('"魅魔强体"','"属性强化"'),('习得魅魔强体后可强化','魅魔等级达到 4 级后可强化')])
# b[3] is unused throughout this prefix. Old suspended frames have 0 at this point.
s=(native/'Flows35.inc').read_text('utf8');start=s.index('int PSQReloadCore(');end=s.index('resume103:',start)
part=s[start:end];assert 'b[3]' not in part
part=part.replace('    return 8;', '''    if(auto* old=j.prop<RE::SpellItem>("FortifyMSGBoxSpell")){
        auto* actor=j.prop<RE::Actor>("PlayerRef");
        if(actor && actor->HasSpell(old))actor->RemoveSpell(old);
    }
    if(j.flag("IsHenshined") && j.flag("HenshinHairColor")){
        // Run cache invalidation, race synchronization and guarded tint ahead of optional maintenance.
        b[3]=62;return 37;
    }
    return 8;''',1).replace('line36:\n    return 37;', 'line36:\n    if(b[3]==62){b[3]=0;return 103;}\n    return 37;').replace('line102:\n    return 103;','line102:\n    if(b[3]==62)return 8;\n    return 103;')
(d/'native/Flows35.inc').write_text(s[:start]+part+s[end:],'utf8')
src='''bool EyeList62(Tag*,int id,RE::TESQuest* quest,std::vector<String> names,std::vector<String> labels){
    if(names.empty() || names.size()>127 || !quest)return false;
    snapshot50::Job j;j.quest=quest;j.q=GameplayQuest(quest);if(!j.q)return false;
    Dialog dialog;dialog.options.reserve(names.size()+1);
    dialog.options.push_back(translate("$PSQ_EyeNoChange"));
    for(size_t i=0;i<names.size();++i){
        auto& label=i<labels.size() && !labels[i].empty()?labels[i]:names[i];
        dialog.options.push_back(translate(label.c_str()));
    }
    int selected=j.integer("SuccubusEyeMaterialSelection");
    dialog.start=j.flag("HenshinEyes")?(selected>0 && size_t(selected)<=names.size()?selected:1):0;
    edit(id,[&](auto& r){if(r.task==Task::open)r.dialog=std::move(dialog);});
    return true;
}
'''
replace('TransformPanel47.inc',[('void Bind(RE::BSScript::IVirtualMachine* vm){',src+'void Bind(RE::BSScript::IVirtualMachine* vm){\n    vm->RegisterFunction("EyeList","PSQPanel62",EyeList62);')])
