const $=(s,r=document)=>r.querySelector(s), $$=(s,r=document)=>Array.from(r.querySelectorAll(s));
const shell=$('#shell'),pane=$('#workspace'),mast=$('#mast'),keys=$('#keys'),layer=$('#layer');
const clamp=(n,lo,hi)=>Math.min(hi,Math.max(lo,n)),fmt=n=>n.toLocaleString('en-US');
const locales=['zh-CN','en','ja','zh-TW','ko'],installedLocale=/*INSTALL_LANGUAGE*/0;
const labels=['成长概览','变身设置','吸取设置','眷属信息','其他设置'],sides=['部位设置','进阶设置','变身加成','纹身'];
const parts=['变身身形','胸甲','手套','扶她装备','鞋靴','头部','翅膀','尾巴','身体形态'];
const icons=['body','chest','hands','accessory','feet','horn','wings','tail','shape'];
const summaries=['preset','torso','hands','trx','feet','horn','wings','tail','height'];
const tabs={0:['身形预设','变身皮肤','肤色'],3:['魅魔形态','人类形态'],5:['恶魔角','头饰','眼睛','发型','发色'],8:['身体比例','原有配件']};
const advanced=['加成与能力','触发与消耗','原有配件'];
const outfits=['关闭','DX魅魔','海伦娜魅魔','龙之公主','凤蝶深渊','TERA魅魔2','信浓魅魔','吸血鬼','X 魅魔'];
const gear=['关闭','TRX 普通','TRX 轻甲','TRX 重甲'];
const ranks=['初级魅魔','下等魅魔','次等魅魔','中等魅魔','高等魅魔','魅魔贵族','魅魔公主','魅魔皇后','魅魔女帝','魅魔女神'];
const auras=['#f2d8bf','#f093a3','#e82e66','#a51337','#ad72eb','#61a1d9','#64c7bb','#e69a40','#ffffff','#1d1322'];
const options={},init={};
function range(k,label,def,lo,hi,step=5,unit='×',extra={}){
 options[k]={kind:'number',label,lo,hi,step,unit,...extra};init[k]=def;
}
function choose(k,label,items,def=0){options[k]={kind:'choice',label,items};init[k]=def}
function sw(k,label,def){options[k]={kind:'toggle',label};init[k]=def}
function color(k,label,def){options[k]={kind:'color',label};init[k]=def}
const ratio=(id,v)=>{const s=options[id];return (v-s.lo)/(s.hi-s.lo)};
function numberValue(id,v){return options[id].unit==='×'?(v/100).toFixed(2):String(v)}
function display(id,v=d[id]){const o=options[id];return o.kind==='choice'?T(o.items[v]):o.kind==='toggle'?T(v?'开启':'关闭'):o.kind==='number'?numberValue(id,v)+o.unit:v.toUpperCase()}
function stepOf(id,shift=false,ctrl=false){const o=options[id];return shift?1:ctrl?Math.max(10,2*o.step):o.step}
choose('trx','魅魔装备',gear,1);choose('human','人类装备',gear,0);
sw('transformTrx','变身时切换装备',true);
sw('scaleA','启用阳根变化',true);sw('scaleB','启用阴囊变化',true);
range('sizeA','阳根缩放',100,25,300,5,'×',{toggle:'scaleA'});
range('sizeB','阴囊缩放',100,25,300,5,'×',{toggle:'scaleB'});
range('height','身高',100,1,600,5,'%');range('chest','胸部比例',100,50,200,5,'%');range('hips','臀部比例',100,1,400,5,'%');
choose('preset','身形预设',['关闭','3BA · Natural','3BA · Curvy','UBE · Classic','UBE · Softbody'],1);
choose('skin','变身皮肤',['原有皮肤','BCNG · Rose','BCNG · Pearl'],0);
sw('skinActive','变换肤色',true);color('skinColor','肤色','#f2d8bf');range('tint','颜色浓度',70,0,100,5,'%');
// Each main part has one selector. Its WeiLong choices refer to whole
// native bundles. Only non-horn headwear receives individual controls.
const wlKeys=['torso','feet','hands',null,'tail'];
const groupOfPart={1:0,4:1,2:2,5:3,7:4};
const hornBase=outfits.length+catalog.horns.length;
const hornPacks=catalog.bundles[3].filter(([,ids])=>ids.some(id=>catalog.pieces[id].slot===48));
const hornIds=hornPacks.map(([,ids])=>ids[0]);
const wlLabels=batch=>batch.map(([name])=>'为龙 · '+name);
for(const i of [1,2,4,7])choose(summaries[i],parts[i],outfits.concat(wlLabels(catalog.bundles[groupOfPart[i]])),i===7?1:2);
choose('horn','恶魔角',outfits.concat(catalog.horns,wlLabels(hornPacks)),2);
choose('wings','翅膀',outfits.concat(catalog.wings),9);
choose('eye','眼睛',['关闭',...catalog.eyeNames],1);
choose('hair','发型',['原有发型','KS · 01','KS · 02','KS · 03']);
sw('hairEnable','变换发色',true);color('hairColor','发色','#ffffff');
sw('hide','隐藏原有附加装备',true);sw('boost','强化魅魔法术',true);sw('fear','变身恐惧',false);sw('walk','水上行走',true);sw('crime','变身视为犯罪',false);
sw('costEnabled','手动变身消耗能量',true);range('cost','能量消耗',50,0,250,5,'');sw('exposure','允许变身时持续增加性欲',false);
choose('bonus','加成模式',['关闭','按魅魔等级','手动调节'],1);
const stats=['生命上限','法力上限','耐力上限','负重上限','护甲值'];
stats.forEach((s,i)=>range('attr'+i,i===4?'每级护甲加成':s,i===4?50:100,0,200,5,i===4?'':'%'));
sw('ink','启用本部位',true);sw('transformOnly','全身仅变身时显示',true);
choose('inkDesign','纹身图案',catalog.tattoos.slice(1),16);color('inkColor','基础颜色','#e82e66');color('glowColor','发光颜色','#f093a3');
range('opacity','透明度',85,0,100,5,'%');range('intensity','发光强度',150,0,300,5);
sw('dynamic','随能量调整透明度',false);sw('byLevel','根据等级变化',false);
choose('slot','覆层环境',['正常','槽位已满','缺少节点','未安装 SKEE']);
registerPanelOptions();registerRegions();
range('volume','音效音量',56,0,100,5,'%');sw('audio','菜单音效',true);sw('hover','悬停音效',true);
sw('motion','界面动效',!matchMedia('(prefers-reduced-motion: reduce)').matches);
sw('glints','魔力微光',true);sw('reverse','反转滚轮方向',false);sw('tips','悬停提示',true);
choose('sens','滚轮步长',['0.01 ×','0.05 ×','0.10 ×'],1);
choose('wheel','滚轮类型',['自动识别','机械滚轮','触控板']);
choose('lab','显示信息',['操作提示','输入统计']);
const start={...init,sizeA:125,sizeB:110};
const state={tab:0,part:3,side:0,sub:0,adv:0,drain:0,thrall:0,settings:0,fold:false,modal:null,closed:false,form:true,
 rank:9,xp:513346,nextXp:800000,energy:7580,capacity:8417,souls:5,learned:[0,2,12,24],school:0,spell:1,
 plus:[30,20,20,100,2],received:[120,80,60,0,0],members:[0,1,2],near:[],group:2,recipe:0,qty:1,wingPage:1,settingPage:0,
 reserve:53100,stock:Object.fromEntries(Object.keys(catalog.potions).map((id,i)=>[id,([12,2,0,8,7,0,1,4,2,6,12,5,8,2,4,0,1,1,2])[i]])),lastFeed:null,
 hudDemo:74, region:0,adjusted:null};
const d={...start},saved={...start},pending=new Map(),statsInput={wheel:0,edits:0,commits:0,blocked:0};
let undo=[],lastFocus='',drag=null,gamePad=false;
const missing=new Set();
function T(s){
 if(!s||typeof s!=='string')return s;
 if(installedLocale!==0&&!dictionary[s]&&/[\u3400-\u9fff]/.test(s))missing.add(s);
 return installedLocale&&dictionary[s]?dictionary[s][installedLocale-1]:s;
}
function step(id,shift,ctrl){
 if(options[id].quantum)return options[id].quantum*(ctrl?4:1);
 if(['sizeA','sizeB'].includes(id)&&!shift&&!ctrl)return [1,5,10][d.sens];
 return stepOf(id,shift,ctrl);
}
const tg=(id)=>id==='human'?d.human:d.trx;
function requires(k){
 if(['sizeA','sizeB','scaleA','scaleB'].includes(k)){
  if(!tg(state.sub===1?'human':'trx'))return '请先选择 TRX 装备';
  if(options[k].toggle&&!d[options[k].toggle])return options[options[k].toggle].label;
 }
 const why=panelRestriction(k);if(why)return why;
 const restriction=inkRestriction(k);if(restriction)return restriction;
 if(k==='inkDesign'&&d.byLevel)return '根据等级变化';
 if(k==='cost'&&!d.costEnabled)return '请先启用能量消耗';
 if(k==='hairColor'&&!d.hairEnable)return '变换发色';
 if(['skinColor','tint'].includes(k)&&!d.skinActive)return '变换肤色';

 if(k==='volume'||k==='hover')return d.audio?'':'请先开启菜单音效';
 return '';
}
const music={
 ctx:null,buf:{},voices:new Set(),next:0,ready:null,played:[],fault:null,
 enable(){
  if(!this.ctx){
   try{
    this.ctx=new (window.AudioContext||window.webkitAudioContext)();
    this.gain=this.ctx.createGain();this.gain.connect(this.ctx.destination);this.level();
    this.ready=Promise.all(Object.entries(waves).map(async([name,b])=>{
     let raw=atob(b.slice(b.indexOf(',')+1));
     const bytes=new Uint8Array(raw.length);
     for(let i=0;i<raw.length;i++)bytes[i]=raw.charCodeAt(i);
     this.buf[name]=await this.ctx.decodeAudioData(bytes.buffer);
    })).catch(e=>{this.fault=String(e);notify(T('音频不可用'))});
   }catch(e){this.fault=String(e);return}
  }
  if(this.ctx.state==='suspended')this.ctx.resume().catch(()=>{});
 },
 level(){if(this.gain){this.gain.gain.setTargetAtTime(d.audio?d.volume/100:0,this.ctx.currentTime,.018)}},
 play(name,force=false){
  if(!d.audio||!this.ctx||(!force&&name==='focus'&&!d.hover))return;
  const now=performance.now();
  if(!force&&['focus','tick','flip'].includes(name)&&this.next>now)return;
  this.next=now+(name==='tick'?62:name==='flip'?95:110);
  const [cue,rate,level]=({tick:['focus',1.13,.66],reset:['tab',1.16,.69],on:['accept',1.07,.79],off:['back',.97,.87]})[name]||[name,1,name==='focus'?.46:.84];
  this.ready.then(()=>{
   if(!this.buf[cue]||!d.audio||this.ctx.state==='closed')return;
   const a=this.ctx.createBufferSource(),g=this.ctx.createGain();
   a.buffer=this.buf[cue];a.playbackRate.value=rate;g.gain.value=level;
   a.connect(g).connect(this.gain);a.onended=()=>{a.disconnect();g.disconnect();this.voices.delete(a)};
   if(this.voices.size>=5)this.voices.values().next().value.stop();
   this.voices.add(a);a.start();this.played.push(cue);if(this.played.length>24)this.played.shift()
  });
 }
};
const sound=(name,force)=>music.play(name,force);
function rootVars(){
 document.documentElement.lang=locales[installedLocale];
 shell.classList.toggle('still',!d.motion);shell.classList.toggle('dimstars',!d.glints);
 for(const id of ['roseLeather','roseMetal','roseEnamel','plumSlate','nightSky','psqAlchemy_normal','psqAlchemy_focus','psqAlchemy_disabled']){
   if(!shell.style.getPropertyValue('--'+id))shell.style.setProperty('--'+id,'url("'+art[id]+'")');
 }
}
function apply(id){
 const p=pending.get(id);if(!p)return;
 clearTimeout(p.timer);pending.delete(id);
 if(saved[id]!==d[id]){saved[id]=d[id];statsInput.commits++}
}
function flush(){for(const id of [...pending.keys()])apply(id);updateInput()}
function schedule(id){
 if(pending.has(id))clearTimeout(pending.get(id).timer);
 pending.set(id,{timer:setTimeout(()=>{apply(id);updateInput()},120)});
}
function change(id,v,batch=false){
 if(requires(id)||!options[id])return false;
 const o=options[id];
 if(o.kind==='number'){
  if(!Number.isFinite(v))return false;
  v=clamp(Math.round(v/(o.quantum||1))*(o.quantum||1),o.lo,o.hi)
 }
 if(d[id]===v){statsInput.blocked++;updateInput();return false}
 const prev=d[id];d[id]=v;
 if(drag?.id===id){d[id]=v;statsInput.edits++;if(id==='volume')music.level();return true}
 if(!undo.length||undo.at(-1).id!==id||performance.now()-undo.at(-1).t>380){
  undo.push({id,prev,t:performance.now()});if(undo.length>100)undo.shift()
 }else undo.at(-1).t=performance.now();
 statsInput.edits++;schedule(id);if(!batch)apply(id);
 if(id==='audio'||id==='volume')music.level();
 if(id==='motion'||id==='glints')rootVars();
 return true
}
