import sys;from pathlib import Path;sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'ironpanel037'));from movies import *;w=Path(__file__).resolve().parent
ext,=[v for _,c,v in records(unpack((w.parent/'psq-panel-response/aux.swf').read_bytes())) if c==12]
for f in w.glob('*/*/panel.swf'):
 raw=unpack(f.read_bytes());at,=[i for i,c,v in records(raw) if c==1];(f.parent/'fixture.swf').write_bytes(pack(f.read_bytes()[3],raw[:at]+tag(12,ext)+raw[at:]))
s=(w.parent/'dragon037/preview.cjs').read_text('utf8').replace("path.join(__dirname,'../preview037/fixture.swf')","path.join(__dirname,process.argv[3],process.argv[2],'fixture.swf')").replace("const home=[...views.home7];","const home=[...views.home7];home[home.indexOf('emblem')+1]=138;").replace("'option',75,366,338,30,77,'吸收龙魂','›'","'upgradeIcon',314,164,60,60,77,'3','','centerSmall',266,228,156,26,-1,'吸收龙魂',''").replace("await shot('dragon-home')","if(process.argv[3]==='sc')await shot('dragon-home')").replace("await shot('dragon-confirm');","for(const id of [79,78,83,80,81,82])await click(id);console.log(process.argv[3],width,height,'icon and six dialog controls pass');")
(w/'verify.cjs').write_text(s,'utf8')

