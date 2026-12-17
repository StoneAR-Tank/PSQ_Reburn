const offers=[
 ['生命上限',10,1000],['法力上限',10,1000],['耐力上限',10,1000],['负重上限',50,1000],['天赋点',1,3000]
];
const addText=(v)=>'+'+fmt(v);
function profile(){
 const {rank,xp,nextXp,energy,capacity}=state;
 const seal=(id,key,label)=>b(key,label,'crestAction',tip(label),img('psqGrowthArt'+id)+'<span>'+T(label)+'</span>');
 const top=skillGains.map((v,i)=>[i,v]).sort((a,b)=>b[1]-a[1]).slice(0,5);
 return `<section class="feature sheet overview">
 <div class="insignia">${seal(7,'spells','法术学习')}${badge('rank'+rank)}${seal(6,'soul','吸收龙魂')}</div>
 <span>${T('魅魔等级')}　${rank}</span><h1>${T(ranks[rank-1])}</h1>${use('ornament')}
 ${bar('成长经验',xp,nextXp)}${bar('魅魔能量',energy,capacity)}${readRow('距下一级',fmt(nextXp-xp))}${readRow('每日能量消耗','0')}
 ${btn('unlocks','等级加成与下一级解锁')}</section>
 <section class="sheet detail growthPage">${corners()}<div class="scroller"><div class="cols"><div>${rowHead('属性成长与强化')}
 ${offers.map(([label,gain,cost],i)=>b('upgrade:'+i,label,'growthStat',tip(T('强化')+' +'+gain+' · '+fmt(cost)+' '+T('能量')),
 `<span>${T(label)}<small>${i<3?T('吸取')+' +'+state.received[i]+'　':''}${T('强化')} +${state.plus[i]}</small></span><strong>${addText(state.received[i]+state.plus[i])}</strong>${img(stages[i])}`)).join('')}
 ${readRow('三项合计',addText(state.received.slice(0,3).reduce((v,x,i)=>v+x+state.plus[i],0)))}</div>
 <div>${rowHead('累计吸取技能')}${top.map(([i,v])=>`<div class="skillBar" style="--score:${v/top[0][1]*100}%">${readRow(skillLabels[i],addText(v))}</div>`).join('')}
 ${readRow('累计技能等级',String(skillGains.reduce((s,v)=>s+v,0)))}${btn('skills','查看全部技能')}
 ${rowHead('种族特性')}`+b('traits:0','已获种族特性','metal','',T('已获种族特性')+'　'+traitCount(0)+' '+T('项')+icon('right'))+`</div></div></div></section>`;
}
function showSkills(){
 const member=state.tab===3;
 const values=member?skillLabels.map((_,i)=>15+((i%9)*7+(i>=9?31:0)+19*state.thrall)%75):skillGains;
 dialog('skills',member?T(targets[state.thrall])+' · '+T('技能等级'):'累计吸取技能',`<div class="cols compactColumns">${[0,1].map((_,i)=>'<div>'+skillLabels.slice(i*9,i*9+9).map((s,n)=>readRow(s,(member?'':'+')+values[i*9+n])).join('')+'</div>').join('')}</div>`,true)
}
const traitList=catalog.traits.map(([name,race],i)=>[name,race,[0,7,13].includes(i)?0:[3,8].includes(i)?2:1]);
const traitCount=i=>traitList.filter(x=>x[2]===i).length;
function traits(selected){
 dialog('traits','种族特性',smallTabs(['已获取','未获取','其他来源持有'].map((s,i)=>T(s)+' · '+traitCount(i)),selected,'traits')+traitList.filter(a=>a[2]===selected).map(([name,race])=>readRow(name,race)).join(''),true)
}
function unlocks(){
 const r=state.rank;
 dialog('unlocks','等级加成与下一级解锁',rowHead('当前等级加成')+readRow('龙吼冷却缩减',(r-1)*5+'%')+
 readRow('当前法术减耗',(state.form?100:50)+'%')+readRow('普通形态移速','+'+(r-1)*2+'%')+
 readRow('变身形态移速','+'+(r-1)*4+'%')+rowHead('下一等级解锁')+readRow('属性吸取',ruleText(r+1))+
 readRow('眷属容量',String(r-5)),true)
}
function qtyBar(type,amount,max,label){
 const key=type+'Qty:';
 return `<div class="qtyBar"><span>${T(label)}</span>${b(key+'minus','减少','mini',amount<=1?'disabled':'',icon('minus'))}<output>${max?amount:0}</output>${b(key+'plus','增加','mini',amount>=max?'disabled':'',icon('plus'))}${b(key+'all','全部','metal',max===0||max===amount?'disabled':'')}</div>`;
}
function newQty(id,amount,max){return clamp(id==='all'?max:amount+(id==='plus'?1:-1),1,Math.max(1,max))}
function soulMenu(n=1){
 const max=state.souls;n=clamp(n,0,max);
 const gain=Math.min(n*state.capacity/4,state.capacity-state.energy);
 dialog('soul','吸收龙魂',`<div class="magicPrice">${img('psqGrowthArt6')}${T('持有龙魂')}　${max}</div>`+
 qtyBar('soul',n,max,'吸收数量')+readRow('魅魔经验',addText(n*1000))+readRow('可恢复能量',addText(gain))+
 `<p>${T('每个龙魂提供 1,000 经验，恢复能量上限的 25%。')}</p><div class="pairbtn">${btn('back','返回')}${b('confirm','确认吸收','metal chosen',n?'':'disabled')}</div>`,false,{amount:n})
}
function offerMenu(i){
 const [label,gain,cost]=offers[i],enough=state.energy>=cost&&state.rank>=4;
 dialog('offer',label,`<div class="magicPrice">${img(stages[i])}${T('强化')} +${gain}</div>`+readRow('消耗能量',fmt(cost))+readRow('魅魔能量',fmt(state.energy))+
 `<div class="pairbtn">${btn('back','返回')}${b('confirm',enough?'确认强化':'能量不足','metal chosen',enough?'':'disabled')}</div>`,false,{index:i})
}
const spellGem=j=>['fire','frost','shock','illusion','alteration','restoration'][j[1]===0?j[2]:j[1]+2];
function spellReason(i){
 const [name,school,col,tier,rank,skill,cost]=catalog.spells[i];
 return state.learned.includes(i)?'已学会':state.rank<rank?'魅魔等级不足':gradeValues[school]<skill?'技能等级不足':state.energy<cost?'能量不足':'';
}
function spellMenu(school=state.school,index=state.spell){
 state.school=school;
 const rows=catalog.spells.map((j,i)=>[j,i]).filter(([j])=>j[1]===school);
 if(!rows.some(([j,i])=>i===index))index=(rows.find(([,i])=>!spellReason(i))||rows[0])[1];
 state.spell=index;
 const [name,kind,col,tier,rank,skill,cost]=catalog.spells[index];
 const lock=spellReason(index),nw=[3,4,2,2][school];
 const content=rows.map(([j,i])=>{
  const reason=spellReason(i),learned=state.learned.includes(i);
  return b('spell:'+i,j[0],'artNode '+(i===index?'current ':'')+(learned?'known':reason?'locked':''),`style="grid-column:${1+j[2]};grid-row:${1+j[3]}" aria-pressed="${i===index}"`,img('psqSpellGem'+spellGem(j))+`<span>${T(j[0])}</span>`+(reason?img(learned?'psqSpellGemknown':'psqSpellGemlocked','statusArt'):''))
 }).join('');
 dialog('spells','法术学习',smallTabs(gradeNames,school,'school')+`<div class="spellBudget"><span>${T(gradeNames[school])}　${gradeValues[school]}</span><span>${T('魅魔能量')}　${fmt(state.energy)}</span></div>
 <div class="spellNodes" style="--cols:${nw}">${content}</div>
 <div class="spellDetail">${img('psqSpellGem'+spellGem(catalog.spells[index]))}<div><h3>${T(name)}</h3><small>${T('魅魔等级')} ${rank}　·　${T(gradeNames[kind])} ${skill}　·　${fmt(cost)} ${T('能量')}</small></div>
 ${b('learn:'+index,lock||'学习','metal chosen',lock?'disabled':'')}</div>`,true);
}
function handleGrowth(k,id,n){
 switch(k){
 case 'spells':spellMenu();break;
 case 'school':spellMenu(n,-1);break;
 case 'spell':spellMenu(state.school,n);focusBack('[data-do="spell:'+n+'"]');break;
 case 'learn':{
  if(spellReason(n))return true;
  state.energy-=catalog.spells[n][6];state.learned.push(n);paint(true);spellMenu(state.school,n);notify(T('已学会')+' · '+catalog.spells[n][0]);break
 }
 case 'unlocks':unlocks();break;
 case 'skills':showSkills();break;
 case 'traits':traits(n);break;
 case 'upgrade':offerMenu(n);break;
 case 'soul':soulMenu();break;
 case 'soulQty':soulMenu(newQty(id,state.modal.amount,state.souls));break;
 default:return false
 }
 sound('accept');return true
}
