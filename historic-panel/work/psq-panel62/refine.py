from pathlib import Path
d=Path(__file__).resolve().parent
p=d/'native/TransformPanel47.inc'
s=p.read_text('utf8').replace('::FormID owner=0;std::string member;};','::FormID owner=0;std::string member;int settingsCategory=-1;};');assert 'settingsCategory' in s;p.write_text(s,'utf8')
p=d/'native/OtherSettings62.inc';s=p.read_text('utf8').replace('group.title),"",1,group.category','group.title),"",1,-1,0,{},group.category').replace('rows[i].slot=','rows[i].settingsCategory=');p.write_text(s,'utf8')
p=d/'native/TransformView47.inc';s=p.read_text('utf8').replace('tab==4 && r.slot!=category','tab==4 && r.settingsCategory!=category');p.write_text(s,'utf8')
p=d/'native/Flows35.inc';s=p.read_text('utf8').replace('if(j.flag("IsHenshined") && j.flag("HenshinHairColor")){','if(j.flag("IsHenshined") && j.flag("HenshinHairColor") && !j.flag("IsHenshinchu") && !j.flag("AppearanceEditBusy") && !j.flag("AppearanceRecoveryPending")){',1).replace('if(b[3]==62){b[3]=0;return 103;}','if(b[3]==63){b[3]=0;goto line48;}\n    if(b[3]==62){b[3]=0;return 103;}',1).replace('resume92:\nline93:','resume92:\n    // Retry at the original stage if the player mesh was still attaching.\n    if(b[3]==62 && !b[0])b[3]=63;\nline93:',1).replace('if(b[3]==62)return 8;','if(b[3]==62 || b[3]==63)return 8;',1)
p.write_text(s,'utf8')
