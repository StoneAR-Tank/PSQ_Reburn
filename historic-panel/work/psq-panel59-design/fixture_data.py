from pathlib import Path
d=Path(__file__).resolve().parent
s=(d.parent/'psq-panel51/layout/test_settings.cpp').read_text('utf8')
s=s[:s.index('    ui.enter();')]
s=s.replace('native/','').replace('struct Row {','std::string translate(std::string key){return key;}\nstruct Row {')
s=s.replace('"吸取设置","眷属信息"','"吸取设置","眷属信息","其他设置"').replace('90,91,93,94','90,91,93,94,95').replace('i<4;++i)ops','i<5;++i)ops').replace('311+i*177,21,163','309+i*152,21,145')
s+='''
    ui.enter(1);transform47::queued->rows=saved;ui.poll();emit("gear");
    ui.enter(2);transform47::queued->rows={
      {"SkillDrainMode","menu","技能吸取模式","按等级",0},{"AttributeDrainMode","menu","属性吸取模式","按等级",0},
      {"RacialTraitDrainMode","menu","种族特性夺取","按等级",0},{"AllowDrainFromFemale","toggle","允许吸取女性","开启",0},
      {"AllowDrainFromBeast","toggle","允许吸取野兽","关闭",0},{"AllowDrainFromUndead","toggle","允许吸取亡灵","关闭",0},
      {"FastMode","toggle","快速模式","开启",0},{"FastModeTime","slider","快速模式时长","15",0}
    };ui.poll();emit("drain");
    ui.enter(3);transform47::queued->rows={{"Read","read","眷属上限","2 / 4",1},
      {"Header","read","莉迪亚","",1,0,123,"莉迪亚"},{"Read","read","等级","46",1,0,123,"莉迪亚"},
      {"Read","read","生命上限","580",1,0,123,"莉迪亚"},{"Read","read","耐力上限","290",1,0,123,"莉迪亚"},
      {"ThrallSkills0","text","查看技能","›",0,0,123,"莉迪亚"},{"Header","read","瑟拉娜","",1,1,321,"瑟拉娜"}
    };ui.poll();ui.choose(61);emit("roster");
    ui.enter(4);transform47::queued->rows={
      {"EnergyBarDisplay","menu","能量条显示样式","简约",0},{"EnergyBarFillDirection","menu","填充方向","从左向右",0},
      {"EnergyBarX","slider","能量条横向位置","72",0},{"EnergyBarY","slider","能量条纵向位置","89",0},
      {"EnergyBarColor1A","color","低能量起始颜色","#C580A4",0},{"EnergyBarColor1B","color","低能量结束颜色","#E9AFCC",0}
    };ui.poll();emit("other");f<<"}";
}
'''
(d/'settings.cpp').write_text(s,'utf8')
