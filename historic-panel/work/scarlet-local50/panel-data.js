/* These controls describe reversible, session-local selections. Inventory actions
   are separate transactions so Undo never creates a second bottle or soul. */
function registerPanelOptions(){
 const percent=(k,name,x,lo=0,hi=100)=>range(k,name,x,lo,hi,5,'%');
 const count=(k,name,x,lo,hi,step=1,unit='')=>range(k,name,x,lo,hi,step,unit);
 for(const [k,label,v] of [
  ['lethal','允许吸取时死亡',true],['protect','保护爱人与眷属',true],['hetero','异性恋模式',true],
  ['female','允许吸取女性',true],['beast','允许吸取野兽',false],['undead','允许吸取亡灵',false],
  ['fast','快速模式',true],['minHuman','调整人类最小能量',true],['captive','互动提升好感',true],['arousal','性欲影响吸取',true],
  ['sneak','允许潜行吸取',true],['sleep','允许睡眠吸取',true],['forceFeed','允许强制吸取',false],['team','允许吸取队友',false],
  ['starve','允许饥饿致死',false],['internal','启用体内储量',true],['anal','允许肛交积累',true],['oral','允许口交积累',true],
  ['autoBottle','自动获取',false],['divert','吸取时累计原料',true],['needArousal','魅魔毒液需要唤醒度',true],
  ['inkTint','随能量调整纹身颜色',false],['glowTint','随能量调整发光颜色',false],
  ['glowAlpha','随能量调整发光强度',false],['onHit','启用低生命值互动',false],
  ['lureF','对女性生效',true],['lureM','对男性生效',true],['lureBeast','对野兽生效',false],['lureUndead','对亡灵生效',false],
  ['autoFlight','自动获得飞行能力',true],['fullCharge','充满',false],['gender','在 SexLab 中将扶她视为男性',true]
 ])sw(k,label,v);
 choose('glowMode','淫纹发光模式',['关闭','原色发光','自定义色发光'],2);
 for(const end of ['High','Low']){
  color('ink'+end,'纹身颜色',end==='High'?'#e82e66':'#ad72eb');
  color('shine'+end,'发光颜色',end==='High'?'#f093a3':'#61a1d9');
 }
 range('drain','吸取倍率',100,25,500,25,'×',{quantum:25});
 choose('raceDrain','种族特性夺取',['关闭','按魅魔等级'],1);
 percent('autoThreshold','自动提取所需能量比例',90);
 count('fastTime','快速模式时长',60,1,300,5,' s');
 count('maxHealth','最大能量生命值',100,1,1000,10);
 count('minEnergy','人类最小能量',100,0,3000,10);
 range('love','爱人恢复倍率',100,0,500,5);
 const conditions=['无条件','仅侵犯者','仅目标','侵犯者／受害者'];
 choose('killCond','死亡条件',conditions);choose('soulCond','灵魂捕获条件',conditions);
 choose('digest','消化模式',['仅自动消化','自动消化加主动消化','仅主动消化'],1);
 count('increment','膨胀增量',10,1,100,1);
 count('required','获得毒液所需唤醒度',50,0,100,5);
 choose('hud','能量条样式',['关闭','经典','棱角'],1);
 choose('dir','充能方向',['从左到右','从右到左','从中心向两侧']);
 percent('hudX','水平位置',50);percent('hudY','垂直位置',80);
 [25,50,75].forEach((v,i)=>percent('split'+i,'颜色变更阈值 '+(i+1),v));
 ['#ad72eb','#61a1d9','#963558','#e82e66','#e82e66','#f093a3','#ff6278','#f2d8bf'].forEach((v,i)=>color('hudC'+i,'色阶 '+(1+(i>>1))+(i%2?' B':' A'),v));
 percent('night','夜视强度',60);
 percent('onHitHP','生命值阈值',25);percent('onHitArousal','唤醒度阈值',60);percent('onHitChance','触发几率',30);
 count('flightLv','飞行解锁等级',5,1,10);count('jumpMax','翅膀最大跳跃高度',150,0,500,5);
 count('jumpBase','默认跳跃高度',76,0,500,5);
 count('charge','自动充能值',100,0,3000,10);
 ['夜视','变身／解除变身','消化精液','生成扶她（自身）'].forEach((label,i)=>{
  options['key'+i]={kind:'key',label};init['key'+i]=''
 });
 for(let i=0;i<3;i++){
  choose('mark'+i,'眷属纹身',catalog.tattoos.slice(1),[9,13,5][i]);
  choose('eyes'+i,'眼睛材质',['原有材质',...catalog.eyeNames],[0,3,12][i]);
 }
 choose('blindfold','眼罩',['关闭',...catalog.cosplay.blindfold.map(e=>e.label)]);
 const labels={42:'头冠',43:'耳饰',44:'面纱'};
 catalog.slots.forEach((slot,i)=>{
  if(catalog.groups[i]!==3||!labels[slot])return;
  const items=catalog.items[i].map(id=>catalog.pieces[id].name);
  if(slot===43)items.push(...catalog.cosplay.earring.map(e=>e.label));
  choose('wl'+slot,labels[slot],['关闭',...items]);
 });
}
function panelRestriction(k){
 if(k==='divert'&&d.autoBottle)return '自动获取期间由阈值决定原料分配';
 if(k==='fastTime'&&!d.fast)return '请先开启快速模式';
 if(k==='minEnergy'&&!d.minHuman)return '请先开启最小能量调整';
 if(k==='killCond'&&!d.lethal)return '仅允许吸死时生效';
 if(k==='required'&&!d.needArousal)return '请先启用唤醒度要求';
 if(['anal','oral','increment','digest'].includes(k)&&!d.internal)return '请先启用体内储量';
 if(k!=='hud'&&/^(hud|split|dir$)/.test(k)&&!d.hud)return '请先开启能量条';
 if(k.startsWith('onHit')&&k!=='onHit'&&!d.onHit)return '请先开启低生命值互动';
 if(k==='flightLv'&&!d.autoFlight)return '请先开启自动获得飞行能力';
 if(k==='charge'&&d.fullCharge)return '已选择充满';
 return '';
}
const targets=['莉迪亚','伊丽丝','索菲娅'];
const skillLabels=['单手武器','双手武器','弓术','格挡','锻造','重甲','轻甲','扒窃','开锁','潜行','炼金','口才','变幻','召唤','毁灭','幻术','恢复','附魔'];
const skillGains=[6,3,1,5,2,3,0,0,1,4,7,2,8,1,13,12,2,0];
const gradeNames=['毁灭','幻术','变幻','恢复'],gradeValues=[72,85,57,65];
const feedGroups=['吸取与成长','目标与灵魂','进食与消化','药剂合成'];
const settingNames=['能量条','视觉设置','互动与飞行','热键','界面与操作','音效试听','演示设置'];
const cueNames=['打开','悬停','确认','返回','翻页','切换标签','关闭音效'],cueKeys=['open','focus','accept','back','flip','tab','close'];
const twin=(a,b)=>'<div class="twins">'+rows(a,b)+'</div>';
function storeGroup(next){
 flush();const items={};
 for(const [k,v] of Object.entries(next))if(d[k]!==v){
  items[k]=d[k];saved[k]=d[k]=v;statsInput.commits++;statsInput.edits++;
 }
 if(!Object.keys(items).length)return;
 undo.push({items});if(undo.length>100)undo.shift();
}
function sealArt(index,cls='sealThumb'){
 const artKey=index<8?'3ba_lm_0'+(index+1):'rank'+(index-7);
 return `<span class="inkGlyph ${cls} ${index<8?'original':''}" aria-hidden="true" style="--mask:url(${art[artKey]})"></span>`
}
function asMark(){return d.byLevel?7+state.rank:d.inkDesign}
function ruleAmounts(n=state.rank){return n<5?0:n<9?10:n===9?20:30}
function ruleText(n=state.rank){
 const a=ruleAmounts(n);
 return a?T(n<8?'最高一项':'三项各')+' '+a+' '+T('点'):T('5 级解锁')
}
