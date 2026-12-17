function eyeInfo(id){
 return `<div class="eyeHint">${img('psqTransform_eye')}<span>${d[id]?esc(catalog.eyeIds[d[id]-1]):T(options[id].items[0])}</span><small>${d[id]} / ${catalog.eyeNames.length}</small></div>`
}
function thrall(){
 const idx=state.thrall,available=state.members,cap=state.rank-6;
 const roster=`<section class="feature sheet roster"><h1>${T('我的魅魔眷属')}</h1>${use('ornament')}
 ${readRow('眷属数量／容量',available.length+' / '+cap)}
 <div class="capacityLegend">${T('7级1名，8级2名，9级3名，10级4名')}</div>
 <div class="rosterList">${available.map(i=>b('thrall:'+i,targets[i],'metal '+(idx===i?'chosen':''),`aria-pressed="${idx===i}"`,sealArt(d['mark'+i])+`<strong>${T(targets[i])}</strong><small>Lv. ${[32,27,41][i]}</small>`)).join('')}</div>
 ${btn('refreshMembers','刷新眷属信息')}
 <p>${T('保留原种族，不会自动加入随从队伍。')}</p></section>`;
 if(idx<0||!available.length)return roster+`<section class="sheet detail blankRoster">${corners()}${title('psqTransform_crown','暂无眷属')}${btn('rosterReset','恢复演示名单')}</section>`;
 const mark='mark'+idx,eyes='eyes'+idx;
 const vitals=[[230,160,200],[150,325,180],[300,100,260]][idx];
 return roster+`<section class="sheet detail member">${corners()}
 ${title('psqTransform_crown',targets[idx],`<span class="memberLvl">${T(['诺德人','布莱顿人','帝国人'][idx])}　·　Lv. ${[32,27,41][idx]}　·　${T(state.near.includes(idx)?'已召回':'存活')}</span>`)}
 <div class="scroller"><div class="vitals">${vitals.map((max,i)=>bar(stats[i].slice(0,2),max-(idx+i)*7,max)).join('')}</div>
 ${rowHead('眷属外观')}<div class="memberStyle">
 <div class="appearanceControl">${b('list:'+mark,'选择纹身','sealButton',tip('选择纹身'),sealArt(d[mark],'memberSeal'))}${selector(mark)}</div>
 <div class="appearanceControl">${b('list:'+eyes,'选择眼睛材质','sealButton',tip('选择眼睛材质'),img('psqTransform_eye'))}${selector(eyes)}</div>
 <div class="eyeDetail">${d[eyes]?esc(catalog.eyeIds[d[eyes]-1]):T('原有材质')}</div></div>
 ${rowHead('眷属信息')}<div class="duo">${readRow('成为眷属时长',[22,8,4][idx]+' '+T('天'))}${readRow('技能成长加速','+50%')}</div>
 <div class="pairbtn memberActions">${btn('skills','查看全部技能')}`+
 btn('recall','召回眷属')+btn('release','解除眷属关系','danger')+`</div></div>${journal()}</section>`
}
function memberAction(k){
 const idx=state.thrall;
 switch(k){
 case 'refreshMembers':paint(true);notify(T('已刷新眷属信息'));break;
 case 'recall':if(idx>=0&&!state.near.includes(idx))state.near.push(idx);paint(true);notify(T('已召回')+' · '+T(targets[idx]));break;
 case 'release':ask('release','解除眷属关系',T('确认解除与这名眷属的关系？')+'　'+T(targets[idx]),[idx]);break;
 case 'rosterReset':state.members=[0,1,2];state.thrall=0;state.near=[];paint();break;
 default:return false
 }
 sound('accept');return true
}
function appearanceList(id){
 if(regionPicker(id))return true;
 const mark=/^(?:mark\d|inkDesign)$/.test(id),eye=/^eye(s\d)?$/.test(id);
 if(!mark&&!eye)return false;
 const choices=options[id].items.map((s,i)=>b('pick:'+id+':'+i,s,'item '+(d[id]===i?'chosen':''),`aria-pressed="${d[id]===i}"`,
 (mark?sealArt(i):img('psqTransform_eye'))+`<span>${T(s)}${eye&&i?'<small>'+esc(catalog.eyeIds[i-1])+'</small>':''}</span>${d[id]===i?icon('check'):''}`)).join('');
 dialog('list',options[id].label,pickerSearch(id)+`<div class="items artList">${choices}</div>`,true,{id});return true
}
function syncLive(id){
 if(state.tab===2){
  updateAlchemy();
  if(id==='increment'){const e=$('.feeding .reading strong');if(e)e.textContent=d.digest===2||!d.internal?'0':d.increment*state.rank}
 }
 if(state.tab===4&&state.settings===0)syncHud();
}
function syncHud(){
 const meter=$('.sampleHud');if(!meter)return;
 const p=state.hudDemo,tier=[d.split0,d.split1,d.split2].filter(x=>p>=x).length;
 const v=$('.hudFill',meter);
 meter.classList.toggle('angular',d.hud===2);
 meter.style.left=(23+d.hudX*.54)+'%';meter.style.top=(8+d.hudY*.84)+'%';
 meter.hidden=!d.hud;
 v.style.width=p+'%';v.style.marginLeft=['0','auto','auto'][d.dir];v.style.marginRight=d.dir===2?'auto':'0';
 v.style.background='linear-gradient(90deg,'+d['hudC'+tier*2]+','+d['hudC'+(tier*2+1)]+')'
}
function hudView(){
 return `<div class="hudBoard"><div class="sampleHud"><i class="hudFill"></i></div></div>
 <div class="sampleValues">${[10,35,60,90].map(n=>b('sample:'+n,n+'%','textbtn '+(state.hudDemo===n?'active':''))).join('')}</div>`+
 smallTabs(['位置与样式','颜色阈值','渐变颜色'],state.settingPage,'settingPage')+
 [()=>group('hud','dir')+`<div class="duo">${rows('hudX','hudY')}</div>`,
 ()=>rows('split0','split1','split2'),
 ()=>`<div class="hudPalette">${Array.from({length:8},(_,i)=>colors('hudC'+i)).join('')}</div>`][state.settingPage]()
}
function settingsView(){
 const n=state.settings;
 let view;
 if(!n)view=hudView();
 if(n===1)view=slider('night')+keyButton(0)+rowHead('界面反馈')+twin('motion','glints');
 if(n===2)view=smallTabs(['互动与诱惑','飞行','使魔与框架'],state.settingPage,'settingPage')+
 [()=>rowHead('低生命值互动')+group('onHit')+`<div class="duo">${rows('onHitHP','onHitArousal')}</div>`+slider('onHitChance',true)+rowHead('诱惑目标')+
 twin('lureM','lureF')+twin('lureBeast','lureUndead'),
 ()=>rowHead('飞行兼容')+readRow('WingFlight 0.4.5',T('静态翅膀')+' / AWU')+readRow('OSYRN 0.2.3',d.wings>=outfits.length?display('wings'):T('需要 AWU 动态翅膀'))+
 group('autoFlight','flightLv')+`<div class="duo">${rows('jumpMax','jumpBase')}</div>`,
 ()=>rowHead('使魔充能')+group('fullCharge','charge')+rowHead('互动框架')+toggle('gender')][state.settingPage]();
 if(n===3)view=[0,1,2,3].map(keyButton).join('')+`<p class="muted">${T('选择一项后按下新按键。Delete 解除绑定，Esc 取消。')}</p>`;
 if(n===4)view=group('sens','wheel','reverse','tips','motion','glints')+btn('help','操作说明');
 if(n===5)view=group('audio','hover','volume')+rowHead('绯夜回响')+`<div class="cueGrid">${cueNames.map((s,i)=>b('cue:'+i,s,'metal',d.audio?'':'disabled',icon('volume')+T(s))).join('')}</div>`;
 if(n===6)view=group('lab')+readRow('滚轮',fmt(statsInput.wheel))+readRow('变化',fmt(statsInput.edits))+readRow('提交',fmt(statsInput.commits))+`<div class="pairbtn">${btn('help','操作说明')}${btn('restart','重置演示')}</div>`;
 return `<section class="feature sheet prefList"><h1>${T('其他设置')}</h1>${use('ornament')}${settingNames.map((s,i)=>b('settings:'+i,s,'metal '+(i===n?'chosen':''),`aria-pressed="${i===n}"`)).join('')}</section>
 <section class="sheet detail prefs">${corners()}${title(['psqGrowthArt1','psqTransform_eye','psqTransform_wings','psqTransform_hands','psqTransform_shape','psqAlchemy_juice','psqGrowthArt7'][n],settingNames[n])}<div class="scroller">${view}</div>${journal()}</section>`;
}
function keyButton(i){
 const id='key'+i,label=options[id].label;
 return b('bind:'+i,label,'hotkey','data-control="'+id+'"',T(label)+'<kbd>'+esc(d[id]||T('未绑定'))+'</kbd>')
}
function captureKey(e){
 const k=e.key,id='key'+state.modal.index;
 if(['Control','Shift','Alt','Meta','Tab'].includes(k)||e.ctrlKey||e.metaKey||e.altKey)return;
 e.preventDefault();
 if(k==='Escape'){dismiss();sound('back');return}
 const value=k==='Delete'?'':k===' '?'Space':k.length===1?k.toUpperCase():k;
 if(value&&[0,1,2,3].some(i=>'key'+i!==id&&d['key'+i]===value)){notify(T('此键已用于另一项能力。'));return}
 dismiss();change(id,value);paint(true);sound('accept')
}

function optionHelp(){
 const {tab,side,part,sub,drain,settings,thrall}=state;
 let label=labels[tab],body=[];
 if(tab===1){
  label=side?sides[side]:parts[part];
  if(side===3)body=['选中部位后可独立启用、换图、调整颜色和发光。原版套组控制身体、面部、双手和双脚，保留腹部设置。仅变身时显示对全部部位生效。腹部可选择按等级进化。','发光可选原色或自定义色。动态变化页可分别记录高、低能量时的颜色。','覆层环境用于演练异常提示。强制刷新只重绘当前演示。'];
  else if(side===2)body=['按等级时，四项基础值每级增加 10%，护甲每级增加 50 点。手动模式可查看各项实际加成。','属性强化会改变基础值。此处的变身加成与吸取设置里的固定规则相互独立。'];
  else if(side===1)body=['手动变身按设置扣除能量，外部形态结束后的自动恢复免费。','隐藏原有附加装备只针对人类形态的配件。'];
  else if(part===5)body=['恶魔角包括紫、黑、白三种龙角。换角不清除头冠、耳饰或面纱。','Cosplay Basics 眼罩可独立搭配。Casual 和 Gala 耳环与为龙耳饰共用 43 号槽，同一时间仅能佩戴一件。切换头饰组合会保留眼罩和恶魔角。','眼睛材质可以按显示名和材质编号检索。'];
  else if(part===3)body=['鼠标放在滑轨或数值上滚动。按住 Shift 精调，Ctrl 快调。中键还原默认值。','魅魔与人类形态分别选择装备。两种形态共用尺寸设置。关闭装备后，数值保留。'];
  else if(part===6)body=['静态翅膀和 AWU 动态翅膀共用一个选择。点名称可搜索动态翼。','OSYRN 分支起飞需要 AWU 动态翅膀。'];
  else if(part===0)body=['身形与皮肤使用演示预设，不读取存档或本地 Body Change 的个人设置。'];
  else if(part===8)body=['可以滚动、拖动宝石或输入数值。隐藏配件与进阶设置共用同一开关。'];
  else body=['胸甲、手套和鞋靴各选一款。为龙套装和其他服装列在一起，配套饰件随主件切换。','龙角在头部的恶魔角中选择。头冠、耳饰、面纱和眼罩可单独搭配。'];
 }else if(tab===2){
  label=feedGroups[drain];
  body=['量管只显示下一瓶的原料进度，上方数字为可领取的整瓶数。每满 50 点装一瓶，余量结转。','自动获取要求当前能量严格高于阈值。未达阈值时优先恢复能量，只有溢出部分进入量管。'];
  if(drain===0)body.push('技能和属性按魅魔等级结算。点击规则旁的问号可查看等级、上限与保护条件。');
  if(drain===1)body.push('爱人与眷属保护只影响致死判定，不禁止正常吸取。死亡条件和灵魂捕获条件分开设置。');
  if(drain===2)body.push('自动消化量为膨胀增量乘以魅魔等级。仅主动消化时不会补算未消化的时间。');
  if(drain===3)body.push('同级汁液与毒液一比一互换。10 小瓶浓缩为 1 中瓶，2 中瓶浓缩为 1 大瓶。配方使用背包里的药剂，请先领取。');
 }else if(tab===3){
  label=targets[thrall]||label;
  body=['每名眷属单独设置纹身和眼睛材质。选择原有材质可还原该成员的眼睛。','召回、解除和刷新只更改本次演示的名单。每名眷属的技能成长加速 50%。'];
 }else if(tab===4){
  label=settingNames[settings];
  body=[
   ['选择上方百分比可测试能量条的四段颜色。位置和充能方向在预览图中实时变化。'],
   ['调整夜视强度和快捷键，按键与热键页共用。'],
   ['此页集中管理互动、诱惑目标、飞行和使魔充能。飞行后端由游戏环境决定。'],
   ['选择一项后按下新按键。Delete 解除绑定，Esc 取消。'],
   ['滚轮步长只影响 TRX 常规调整。机械滚轮按格响应，触控板累积小幅输入。'],
   ['七个按钮使用绯夜回响原始音效。首次单击后才能播放声音。'],
   ['输入统计展示滚轮步数、数值变化与合并后的提交次数。重置演示会还原全部样例。']
  ][settings]
 }
 dialog('optionHelp','选项说明',`<div class="guidance">${rowHead(label)}${body.map(t=>'<p>'+T(t)+'</p>').join('')}</div>`+btn('back','返回'),true)
}
function pickerSearch(id){
 const o=options[id];if(o.items.length<20)return '';
 const name=T(id==='wings'?'搜索翅膀名称':id==='wl43'?'搜索耳饰名称或系列':'搜索名称或材质编号');
 return `<div class="searchRow"><input id="quickSearch" type="search" placeholder="${name}" aria-label="${name}" autocomplete="off"><small id="resultCount">${o.items.length} / ${o.items.length}</small></div>`
}
document.addEventListener('input',e=>{
 if(e.target.id!=='quickSearch')return;
 const term=e.target.value.toLowerCase().trim(),items=$$('.items .item',layer);
 let total=0;
 for(const el of items){
  el.hidden=!el.textContent.toLowerCase().includes(term);
  if(!el.hidden)total++
 }
 $('#resultCount').textContent=total+' / '+items.length;
 $('.items',layer).scrollTop=0
});

