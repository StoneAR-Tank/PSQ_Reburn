const SMALL=0xe1b,MID=0xe1c,LARGE=0xe1d;
const perBottle=5000;
const available=()=>Math.floor(state.reserve/perBottle);
const automatic=()=>d.autoBottle&&state.energy*100>state.capacity*d.autoThreshold;
const efficiency=()=>catalog.boost[state.rank-1]*d.drain/100;
const efficiencyLabel=()=>efficiency().toFixed(2)+' ×';
function dispense(auto){
 if(auto!==d.autoBottle||auto&&!automatic())return 0;
 const n=available();
 state.reserve-=n*perBottle;state.stock[SMALL]+=n;return n
}
function drainReceipt(request){
 // The sample is a post-target drain request. Credit in hundredths, like PotionReserve.h.
 const take=Math.max(0,Math.round(request*efficiency()*100));
 const room=Math.round(Math.max(0,state.capacity-state.energy)*100);
 const divert=automatic()||(!d.autoBottle&&d.divert);
 const credit=divert?take:Math.max(0,take-room);
 state.reserve+=credit;state.energy=Math.min(state.capacity,state.energy+(take-credit)/100);
 const n=dispense(true);
 state.lastFeed={credit,recovered:take-credit,n};
 return n
}
function storeAlchemyMessage(){
 return d.autoBottle?(automatic()?'自动获取已开启':'等待能量超过自动获取阈值'):d.divert?'每满 50 点可领取一瓶，余量结转':'能量优先用于恢复，仅累计溢出部分'
}
function updateAlchemy(){
 if(state.tab!==2||!$('.kettle'))return;
 const n=available(),rem=state.reserve%perBottle,claim=$('[data-do=claim]');
 $('#remainder').textContent=fmt(rem/100)+' / 50';
 $('#liquid').style.setProperty('--fill',rem/perBottle*100+'%');
 $('#ready').textContent='× '+n;
 $('#smallBottles').textContent=state.stock[SMALL];
 claim.disabled=d.autoBottle||!n;$('.yield',claim).textContent='× '+n;
 $('#eff').textContent=efficiencyLabel();$('#alchemyHint').textContent=T(storeAlchemyMessage());
 $('#vial').setAttribute('aria-valuenow',rem/100);
}
function kettle(){
 return `<section class="feature sheet kettle">
 <div class="kettleHead"><h1>${T('精液药剂提取')}</h1>${b('rateInfo','当前吸取效率','rate',tip('查看计算方式'),T('当前吸取效率')+' <strong id="eff"></strong>'+icon('help'))}</div>
 <div class="kettleArt"><div class="dose"><b id="ready"></b>
 <div class="vial" id="vial" role="meter" aria-label="${T('精液药剂原料')}" aria-valuemin="0" aria-valuemax="50">
 <div class="vialFrame">${img('psqAlchemy_meter')}<div class="glass"><i id="liquid"></i></div></div></div><span id="remainder"></span></div>
 <div class="forge">${img('psqAlchemy_cauldron','cauldron')}<div class="ember"></div></div></div>
 <div class="kettleFoot"><div class="pantry">${img('psqAlchemy_bottle')}${T('背包小瓶')} <b id="smallBottles"></b>${b('simulate','模拟吸取','textbtn',tip('按当前倍率结算一次示例吸取'),icon('plus')+T('模拟吸取'))}</div>
 ${b('claim','领取精液药剂','metal claim','',T('领取精液药剂')+'<strong class="yield"></strong>')}
 ${twin('autoBottle','divert')}<p id="alchemyHint"></p></div></section>`;
}
function recipeAt(group,index){
 const input=group===0?0xe2f+index:group===1?0xf18+index:SMALL+index;
 const output=group===0?0xf18+index:group===1?0xe2f+index:MID+index;
 const cost=group!==2?1:index===0?10:2;
 return {input,output,cost,max:Math.floor(state.stock[input]/cost)}
}
function craftNow(){
 const {input,output,cost,max}=recipeAt(state.group,state.recipe),n=state.qty;
 if(!Number.isInteger(n)||n<1||n>max)return;
 state.stock[input]-=cost*n;state.stock[output]+=n;
 state.qty=1;paint(true);notify(T('已炼制')+' · '+catalog.potions[output]+' × '+n);sound('accept',true)
}
function inventoryCard(id,qty,isInput){
 const ico=id>=0xf18?'juice':id>=0xe2f?'venom':'bottle';
 return `<div class="stockItem">${img('psqAlchemy_'+ico)}<div><b>${catalog.potions[id]}</b><small>${T('持有')} ${state.stock[id]}</small></div><strong>${isInput?'−':'+'}${qty}</strong></div>`
}
function recipes(){
 const {group:g,recipe:i}=state,spec=recipeAt(g,i),{input,output,cost,max}=spec;
 const q=max?Math.min(state.qty,max):1;
 const cards=Array.from({length:g===2?2:8},(_,j)=>{
  const r=recipeAt(g,j);
  return b('recipe:'+j,catalog.potions[r.output],'recipe '+(i===j?'selected':''),`aria-pressed="${i===j}"`,
   g===2?img('psqAlchemy_bottle')+`<div><strong>${T(j?'中瓶浓缩为大瓶':'小瓶浓缩为中瓶')}</strong><small>${r.cost} → 1　·　${T('可制')} ${r.max}</small></div>`:
    `${T('等级')} ${j+1}<small>× ${r.max}</small>`)
 }).join('');
 return `<div class="recipePane">
 <div class="mixGroups">${['魅魔汁液','魅魔毒液','浓缩装瓶'].map((s,j)=>b('mix:'+j,s,'metal '+(g===j?'chosen':''),`aria-pressed="${g===j}"`,img('psqAlchemy_'+['juice','venom','bottle'][j])+T(s))).join('')}</div>
 <div class="recipeList ${g===2?'condense':''}">${cards}</div>
 <div class="formula">${inventoryCard(input,cost*q,true)}${icon('arrow')}${inventoryCard(output,q,false)}</div>
 ${qtyBar('craft',q,max,'合成数量')}
 ${b('brew',max?(g===2?'确认浓缩':'确认合成'):'原料不足','metal craftAction '+(max?'chosen':''),max?'':'disabled')}
 ${rowHead('毒液获取')}<div class="sourceSetting">${toggle('needArousal')}${slider('required',true)}</div></div>`
}
function drainView(){
 const g=state.drain;
 let main='';
 if(!g)main=`<div class="drainOptions">
 ${twin('lethal','protect')}${toggle('hetero')}`+slider('drain',true)+
 `<div class="rules">
  <div><span>${T('技能吸取')}</span><b>${T('最高技能')} · ${T('至多')} ${state.rank} ${T('级')}</b></div>
  <div><span>${T('属性吸取')}</span><b>${ruleText()}</b></div>
  ${b('readRules','吸取规则','mini',tip('按魅魔等级自动生效'),icon('help'))}</div>
 ${selector('raceDrain')}${twin('female','beast')}${twin('undead','fast')}
 <div class="duo">${slider('autoThreshold',true)}${slider('fastTime',true)}</div></div>`;
 if(g===1)main=rowHead('目标能量')+`<div class="duo">${rows('maxHealth','love')}</div><div class="duo">${rows('minHuman','minEnergy')}</div>`+
 rowHead('死亡与灵魂')+group('killCond','soulCond')+twin('captive','arousal');
 if(g===2)main=rowHead('进食方式')+twin('sneak','sleep')+twin('forceFeed','team')+toggle('starve')+rowHead('体内储量')+toggle('internal')+twin('anal','oral')+selector('digest')+slider('increment',true)+readRow('每游戏小时消化',String(d.digest===2||!d.internal?0:d.increment*state.rank));
 if(g===3)main=recipes();
 return kettle()+`<section class="sheet detail feeding">${corners()}<nav class="subnav">${feedGroups.map((s,i)=>b('drain:'+i,s,'navitem '+(g===i?'active':''),`aria-pressed="${g===i}"`,img('psqAlchemy_'+['growth','souls','feed','alchemy'][i])+T(s))).join('')}</nav><div class="scroller">${main}</div>${journal()}</section>`;
}
function afterAlchemy(){
 const n=dispense(true);if(n)notify(T('自动获取')+' · '+T('精液药剂·小瓶')+' × '+n);
 if(n&&state.tab===2&&state.drain===3){state.qty=1;paint(true)}
 updateAlchemy()
}
function handleAlchemy(k,id,n){
 switch(k){
 case 'rateInfo':dialog('rateInfo','当前吸取效率',readRow('魅魔等级',String(state.rank))+readRow('等级增幅',catalog.boost[state.rank-1].toFixed(2)+' ×')+readRow('吸取倍率',display('drain'))+readRow('当前吸取效率',efficiencyLabel())+'<p>'+T('此处显示等级增幅与吸取倍率的乘积。实得量还取决于目标余量与唤醒度。模拟吸取以 10 点为基数，用于试验原料分配。')+'</p>');break;
 case 'readRules':dialog('readRules','吸取规则',rowHead('技能吸取')+'<p>'+T('成功吸取时，转移目标最高技能，每级魅魔等级至多转移一级。目标至少保留 1 级，玩家最高 100 级。')+'</p>'+rowHead('属性吸取')+
 readRow('1–4 级','未解锁')+readRow('5–7 级',ruleText(5))+readRow('8 级',ruleText(8))+readRow('9 级',ruleText(9))+readRow('10 级',ruleText(10))+
 '<p>'+T('仅转移可用的基础属性上限。并列最高时随机择一。随从、队友和眷属的属性上限受保护。')+'</p>',true);break;
 case 'claim':{
  const q=dispense(false);if(!q)return true;
  paint(true);notify(T('已领取')+' · '+T('精液药剂·小瓶')+' × '+q);break
 }
 case 'simulate':{
  drainReceipt(10);const {credit,recovered,n}=state.lastFeed;
  if(state.drain===3&&n)paint(true);else updateAlchemy();
  notify([credit?T('原料')+' +'+fmt(credit/100):'',recovered?T('恢复')+' +'+fmt(recovered/100):'',n?T('自动获取')+' × '+n:''].filter(Boolean).join('　'));break
 }
 case 'mix':state.group=n;state.recipe=0;state.qty=1;paint(true);break;
 case 'recipe':state.recipe=n;state.qty=1;paint(true);break;
 case 'craftQty':state.qty=newQty(id,state.qty,recipeAt(state.group,state.recipe).max);paint(true);break;
 case 'brew':craftNow();return true;
 default:return false
 }
 sound('accept');return true
}
