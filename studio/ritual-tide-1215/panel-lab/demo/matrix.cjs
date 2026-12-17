const session=require('./browser.cjs'),page=process.env.FILE||'../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html',assert=require('node:assert/strict'),fs=require('node:fs');
session(page,async({js,c,snap,size,delay,errors,requests})=>{
 const tests={};
 const scan=String.raw`(()=>{
 const out=[],scrolls=[],keep=structuredClone(state),original={...d};let count=0;
 const test=(key,canScroll=false)=>{
  count++;
  const missed=[];
  for(let e of $$('button,.scaleHead,.scaleName,.reading,.switchgem,.pick strong,.item span,.caption,.progress,h1,h2,.smallTabs,.subnav,.mainnav,#keys,.palette,.inkNote,.switchbox,.sectionHead,.twins,.scroller, .brand,.tools,.items,#inspector,.journal,#mast,.choice,.cueGrid,.detail,.feature,.kettleArt,.glass,.kettleFoot,.modalBody,.formula,.spellNodes,.rules,.kettleHead,.wearPage,.eyeDetail,.memberStyle,.rosterList,.insignia,.hornChoices,.wearFoot,.searchRow,.dialog')){
   if(!e.offsetWidth)continue;
   const w=e.scrollWidth-e.clientWidth,h=e.scrollHeight-e.clientHeight;
   const tag=e.dataset.do||e.className||e.tagName;
   if(w>2&&!e.matches('.pick, .item span, .choiceValue'))missed.push(['w',tag,e.textContent.slice(0,22),w]);
   if(h>3&&!e.matches('.navitem, .smallTabs,.subnav,.mainnav,.sheet.dialog,.item span,.pick,.pick strong,.items,.choiceValue,.mini,.textbtn')){
    if(e.matches('.feature,.scroller,.modalBody')&&['auto','scroll'].includes(getComputedStyle(e).overflowY)){
     scrolls.push([key,tag,h]);
     if((canScroll||innerWidth<=innerHeight||e.matches('.modalBody'))&&!(e.matches('.kettle')&&innerWidth>innerHeight))continue;
    }
    if(e.matches('.scroller,.feature,.detail,.journal,#mast,#keys,.switchbox,.sectionHead,.choice,.switch,.scaleName,.scaleHead,.tools,.twins,.inkNote,.kettleFoot,.kettleHead,.modalBody,.wearFoot,.rules,.formula,.memberStyle,.insignia,.searchRow'))missed.push(['h',tag,e.textContent.slice(0,22),h]);
   }
  }
  for(let el of $$('.pick.selected,.navitem.active,.switch,.choiceValue,.scale .number,.item.chosen,.metal,.rules b,.crestAction,.stockItem b,.artNode')){
   if(!el.offsetWidth||el.closest('[inert]'))continue;
   const r=el.getBoundingClientRect(),sheet=el.closest('.sheet')||shell;
   if(r.left<sheet.getBoundingClientRect().left-2||r.right>sheet.getBoundingClientRect().right+2)missed.push(['outside',el.dataset.do||el.className]);
  }
  if(missed.length)out.push([key,missed]);
 };
 const t=(name,scroll=false)=>{paint();test(name,scroll)};
 const modal=(name,fn)=>{fn();test(name,true);dismiss(false)};
 const before=performance.now();Object.assign(state,{tab:1,side:0,fold:false,sub:0});
 for(let i=0;i<9;i++){state.part=i;t('p'+i)}
 state.part=6;for(let page=0;page<=9;page++){state.wingPage=page;t('wings'+page)}
 for(const i of [0,3,5,8]){state.part=i;for(let k=1;k<tabs[i].length;k++){state.sub=k;t('p'+i+'.'+k)}state.sub=0}
 for(const g of [0,1,2,4]){
  state.part=[1,4,2,5,7][g];const id=wlKeys[g];
  d[id]=options[id].items.length-1;t('mixed'+g);modal('all'+g,()=>list(id));
 }
 state.part=5;state.sub=1;d.wl42=12;d.wl43=3;d.wl44=5;d.horn=13;t('layered');
 state.sub=0;state.side=1;for(let i=0;i<3;i++){state.adv=i;t('adv'+i)}
 state.side=2;t('bonus');d.bonus=2;t('manual',true);d.bonus=1;
 state.side=3;for(let r of [1,2,3,4,0]){state.region=r;for(let i=0;i<3;i++){state.sub=i;t('ink'+r+'.'+i)}}
 state.tab=0;t('growth');
 modal('souls',()=>soulMenu());modal('upgrade',()=>offerMenu(0));modal('skills',showSkills);modal('traits',()=>traits(1));modal('unlocks',unlocks);
 for(let s=0;s<4;s++)modal('spell'+s,()=>spellMenu(s,-1));
 state.tab=2;
 for(let i=0;i<3;i++){state.drain=i;t('drain'+i)}
 state.drain=3;for(let j=0;j<3;j++){state.group=j;t('brew'+j)}
 const tube=[];
 for(const amount of [0,2500,4999,5000]){
  state.reserve=amount;updateAlchemy();
  const bar=$('#liquid');bar.style.transition='none';
  const rect=s=>$(s).getBoundingClientRect(),f=rect('.vial img'),g=rect('.glass'),l=rect('#liquid');
  const error=Math.max(Math.abs(f.width*690/233-f.height),Math.abs(g.left-f.left-87*f.width/233),Math.abs(g.right-f.left-151*f.width/233),Math.abs(g.top-f.top-79*f.height/690),Math.abs(g.bottom-f.top-629*f.height/690),Math.abs(l.bottom-g.bottom),Math.abs(l.height-g.height*(amount%5000)/5000));
  if(!g.width||!g.height||error>.55)out.push(['tube',amount,error]);
  tube.push({amount,error})
 }
 state.tab=4;for(let i=0;i<settingNames.length;i++){state.settings=i;for(let j=0;j<([0,2].includes(i)?3:1);j++){state.settingPage=j;t('settings'+i+'.'+j)}}
 state.tab=3;for(let m=0;m<3;m++){state.thrall=m;t('member'+m)}
 modal('eyes',()=>list('eyes2'));modal('marks',()=>list('mark2'));modal('help',help);
 Object.assign(state,keep);Object.assign(d,original);paint();
 return {out,tube,timeMs:performance.now()-before,count,scrolls,missing:[...missing]};
 })()`;
 await js('d.motion=false;d.lab=1;paint()');
 const sizes=[[1440,810],[1280,720],[3440,1440],[1920,1080],[2560,1440],[3840,2160],[1366,768],[1440,960],[1024,768],[900,1140],[1080,1920],[880,720]];
 for(const [w,h] of sizes){
  await size(w,h);const r=await js(scan);tests[w+'x'+h]=r;
  console.log(w,h,'checks',r.count,'issues',r.out.length,JSON.stringify(r.out).slice(0,220));
  fs.writeFileSync('proof/layout.json',JSON.stringify(tests,null,2));
 }
 assert(!errors.length&&!requests.length);
 assert(Object.values(tests).every(t=>!t.out.length&&!t.missing.length));
},1440,810).catch(e=>{console.error(e);process.exitCode=1})
