const fs=require('node:fs'),session=require('./browser.cjs'),page='../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html';
session(page,async({js,c,snap,size,delay})=>{
 fs.mkdirSync('proof',{recursive:true});
 console.log(await js('[document.fonts.check("16px Engraved","魅"),document.querySelector("#workspace").children.length, [...missing].length]'));
 const shot=async(n,scale=.8)=>{await delay(275);await snap('proof/'+n+'.png',scale)};
 const scan=async(id)=>{
 const o=await js(String.raw`(()=>{
 const r=$('.scroller'),e=[...document.querySelectorAll('button, .pick strong,.caption, .switchgem, .item span, .scaleName,h2,.reading,.subnav,.mainnav,#keys,.palette,.inkNote,.sizeBox')].filter(t=>t.offsetWidth&&t.scrollWidth>t.clientWidth+2).map(t=>[t.className,t.innerText.slice(0,27),t.scrollWidth-t.clientWidth]);
 return [r?r.scrollHeight-r.clientHeight:0,e]})()`);
 if(o[0]>1||o[1].length)console.log(id,JSON.stringify(o));
 };
 await shot('start',1);await scan('TRX');
 for(const [k,a] of Object.entries({body:['part:8'],helm:['part:5'],torso:['part:1'],ink:['side:3'],inkMore:['sub:1'],advanced:['side:1'],bonus:['side:2'],profile:['tab:0'],spells:['spells'],drain:['back','tab:2'],brew:['drain:2'],thrall:['tab:3'],settings:['tab:4'],sound:['settings:1'],help:['help']})){
  for(const action of a)await js('handle('+JSON.stringify(action)+')');
  await scan(k);await shot(k,.73)
 }
 await js('dismiss();state.tab=1;state.part=3;state.side=0;state.sub=0;paint()');
 for(const [w,h] of [[1280,720],[1920,1080],[2560,1440],[3440,1440],[3840,2160],[1440,960],[960,700],[390,844]]){await size(w,h);await delay(60);await scan(w+'x'+h);if([3440,390,960].includes(w))await shot('w'+w,Math.min(1,1500/w))}
 const missing=await js(String.raw`(()=>{
 for(const id of Object.keys(options)){renderRow(id);if(options[id].items)options[id].items.forEach(T)}
 for(let part=0;part<9;part++){state.part=part;for(let k=0;k<(tabs[part]?.length||1);k++){state.sub=k;partView()}}
 for(let i=0;i<3;i++){state.drain=i;drainView();state.settings=i;settingsView();state.thrall=i;thrall();state.adv=i;extraView()}
 for(let k=0;k<4;k++){d.slot=k;state.sub=1;inkView()}
 showSkills();dismiss();help();dismiss();return [...missing]})()`);
 fs.writeFileSync('proof/texts.json',JSON.stringify(missing,null,2));console.log(missing.length)
},1440,810).catch(e=>{console.error(e);process.exitCode=1});
