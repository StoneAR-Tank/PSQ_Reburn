

let hintTimer,toastTimer,hot,buffer={key:'',amount:0,ts:0},mouseUsed=false,keyboardUsed=false;
const cloneStart=structuredClone(state);
function notify(s){
 clearTimeout(toastTimer);const n=$('#notice');n.textContent=s;n.classList.add('show');
 toastTimer=setTimeout(()=>n.classList.remove('show'),1450)
}
function hideHint(){clearTimeout(hintTimer);$('#hint').hidden=true}
function showHint(el){
 hideHint();if(!d.tips||!el?.dataset.hint||drag)return;
 if(el.dataset.item&&$('small',el)?.scrollWidth<=$('small',el)?.clientWidth)return;
 hintTimer=setTimeout(()=>{
  if(!el.isConnected||!el.matches(':hover'))return;
  const h=$('#hint');h.textContent=el.dataset.hint;h.hidden=false;
  const r=el.getBoundingClientRect(),p=shell.getBoundingClientRect();
  h.style.left=clamp(r.x+r.width/2-p.x-h.offsetWidth/2,4,p.width-h.offsetWidth-4)+'px';
  h.style.top=(r.bottom+h.offsetHeight+14<p.bottom?r.bottom-p.top+6:r.top-h.offsetHeight-p.top-6)+'px'
 },500)
}
function dialog(type,head,body,wide=false,extra={}){
 flush();hideHint();if(!state.modal)lastFocus=focusKey();
 state.modal={type,...extra};layer.hidden=false;
 for(const e of [mast,pane,keys])e.inert=true;
 layer.innerHTML=`<section role="dialog" aria-modal="true" aria-labelledby="dlgTitle" class="sheet dialog ${wide?'wide':''}">${corners()}<div class="modalHead">${use('jewel')}<h2 id="dlgTitle">${T(head)}</h2>${mini('close','back','返回')}</div><div class="modalBody">${body}</div></section>`;
 hydrate(layer);
 const first=$('input:not([type=color])',layer)||$('.item.chosen',layer)||$('.modalBody button:not(:disabled)',layer)||$('button',layer);
 first.focus({preventScroll:true});
 if(first instanceof HTMLInputElement)first.select();else first.scrollIntoView({block:'nearest'});
 if($('#quickSearch')&&$('.item.chosen',layer))$('.item.chosen',layer).scrollIntoView({block:'nearest'});
}
function dismiss(focus=true){
 hideHint();layer.hidden=true;layer.replaceChildren();state.modal=null;
 for(const e of [mast,pane,keys])e.inert=false;
 if(focus)focusBack(lastFocus);lastFocus=''
}
function list(id){
 const o=options[id];if(requires(id)||appearanceList(id))return;
 dialog('list',o.label,pickerSearch(id)+`<div class="items ${o.items.length<9?'single':''}">${o.items.map((s,i)=>b('pick:'+id+':'+i,s,'item '+(i===d[id]?'chosen':''),`aria-pressed="${i===d[id]}"`,`<small>${String(i+1).padStart(2,0)}</small><span>${T(s)}</span>${icon('check')}`)).join('')}</div>`,o.items.length>=9,{id});
}
function editor(id){
 if(requires(id))return;
 const o=options[id],c=o.kind==='color',min=numberValue(id,o.lo),max=numberValue(id,o.hi);
 dialog('input',o.label,`<div class="field">${c?`<input type="color" id="gradient" value="${d[id]}" aria-label="${T('自定义颜色')}">`:''}
 <input type="text" id="edit" aria-label="${T(o.label)}" maxlength="10" autocomplete="off" inputmode="${c?'text':'decimal'}" value="${c?display(id):numberValue(id,d[id])}"><span>${c?'HEX':o.unit}</span></div>
 <div class="error" role="alert">${c?'#RRGGBB':min+' – '+max+' '+o.unit}</div>
 <div class="pairbtn">${btn('back','取消')}${btn('save','确认','chosen')}</div>`,false,{id});
 if(c){
  $('#gradient').oninput=e=>$('#edit').value=e.target.value.toUpperCase();
  $('#edit').oninput=e=>{if(/^#[0-9a-f]{6}$/i.test(e.target.value))$('#gradient').value=e.target.value}
 }
}
function saveInput(){
 const id=state.modal.id,o=options[id],field=$('#edit'),s=field.value.trim().replace(',','.');
 let val;
 if(o.kind==='color'){
  if(/^#?[a-f0-9]{6}$/i.test(s))val='#'+s.slice(-6).toLowerCase()
 }else{
  const scale=o.unit==='×'?100:1;
  if((scale===100?/^(?:\d+(?:\.\d{0,2})?|\.\d{1,2})$/:/^\d+$/).test(s)){
   const n=Math.round(Number(s)*scale);
   if(n>=o.lo&&n<=o.hi)val=n
  }
 }
 if(val===undefined){
  $('.error').textContent=T('请输入有效数值')+'　'+(o.kind==='color'?'#RRGGBB':numberValue(id,o.lo)+' – '+numberValue(id,o.hi));
  field.focus();field.select();return
 }
 if(o.quantum&&val%o.quantum){$('.error').textContent=T('请使用 0.25 的倍数');return}
 dismiss();change(id,val);if(id==='autoThreshold')afterAlchemy();if(o.kind==='color')paint(true);else updateOne(id);sound('accept')
}
function ask(type,head,copy,ids=[]){
 dialog(type,head,`<p>${T(copy)}</p><div class="pairbtn">${btn('back','取消')}${btn('confirm','确认','chosen')}</div>`,false,{ids})
}
function help(){
 dialog('help','操作说明',`<p>${T('这是本地交互演示，所有数值均为样例。刷新页面将还原初始状态。')}</p>
 ${readRow('轨道与数值','滚轮调整 · 拖动宝石')}
 ${readRow('Shift / Ctrl','精调 0.01 · 快调 0.10')}
 ${readRow('中键','恢复默认')}
 ${readRow('点击数值','精确输入')}
 ${readRow('装备名称','滚轮切换 · 点击展开')}
 ${readRow('Q / E · Esc','切换标签 · 返回')}
 ${readRow('← / → · Enter','单步调整 · 确认')}
 ${readRow('Ctrl + Z','撤销')}
 ${readRow('F1 / F2','操作说明 · 输入统计')}
 ${readRow('LB / RB · A / B','切换标签 · 确认或返回')}
 <div class="pairbtn">${btn('preferences','界面与操作')}${btn('listen','音效试听')}${btn('back','返回','chosen')}</div>`,true)
}
function closePanel(){
 flush();hideHint();sound('close');state.closed=true;gamePad=false;
 for(const e of [mast,pane,keys])e.inert=true;
 layer.hidden=false;layer.innerHTML=`<div class="closed">${crest()}<h1>${inscription(T('魅魔面板'))}</h1>${btn('open','重新打开','chosen')}</div>`;hydrate(layer);$('button',layer).focus();
}
function openPanel(){
 state.closed=false;dismiss(false);sound('open');paint()
}
function go(k,n=0){
 flush();if(state.modal)dismiss(false);
 if(k==='tab'){state.tab=n}
 if(k==='settings')state.settingPage=0;
 if(k==='part'&&n===6)state.wingPage=wingPageFor(d.wings);
 if(k==='side'||k==='part'){state.fold=false;state.sub=0;state.side=k==='part'?0:n}
 if(k!=='side')state[k]=n;
 if(k==='fold')state.fold=!!n;
 paint();sound(k==='tab'?'tab':'flip',true);
 if(gamePad||keyboardUsed)focusBack('[data-do="'+(k==='fold'?'fold':k+':'+n)+'"]')
}
function undoOnce(){
 flush();const r=undo.pop();if(!r)return;
 if(!r.items)r.items={[r.id]:r.prev};
 for(const [k,v] of Object.entries(r.items))d[k]=saved[k]=v;
 if('wings' in r.items)state.wingPage=wingPageFor(d.wings);
 if('autoBottle' in r.items||'autoThreshold' in r.items)afterAlchemy();
 music.level();paint();sound('back');notify(T('已撤销'))
}
function resetGroup(ids){
 flush();const items={};
 for(const k of ids)if(k in options&&d[k]!==init[k]){items[k]=d[k];d[k]=saved[k]=init[k];statsInput.commits++}
 if('wings' in items)state.wingPage=wingPageFor(d.wings);
 if(Object.keys(items).length)undo.push({items});
 music.level();paint();sound('reset');notify(T('已恢复默认'))
}
function confirmModal(){
 const {type,ids,amount,index}=state.modal;dismiss();
 if(type==='resetPage'||type==='resetRatio'){resetGroup(ids);return}
 if(type==='restart'){
  Object.assign(state,structuredClone(cloneStart));Object.assign(d,start);Object.assign(saved,start);undo=[];
  for(const k in statsInput)statsInput[k]=0;
  music.level();paint();notify(T('已重置演示'))
 }
 if(type==='soul'&&amount>0&&state.souls>=amount){
  state.souls-=amount;state.xp+=1000*amount;state.energy=Math.min(state.capacity,state.energy+state.capacity*amount/4);
  afterAlchemy();paint(true);notify(T('已吸收龙魂')+'  ·  +'+fmt(1000*amount)+' XP')
 }
 if(type==='offer'&&state.energy>=offers[index][2]&&state.rank>=4){
  state.energy-=offers[index][2];state.plus[index]+=offers[index][1];paint(true);notify(T('已强化')+' · '+T(offers[index][0]))
 }
 if(type==='release'&&state.members.includes(ids[0])){
  state.members=state.members.filter(i=>i!==ids[0]);state.near=state.near.filter(i=>i!==ids[0]);state.thrall=state.members[0]??-1;
  paint();notify(T('已解除眷属关系')+' · '+T(targets[ids[0]]))
 }
 sound('accept')
}
function selectChoice(id,v,delayed=false){
 if(requires(id))return;
 if(changeGarment(id,v))return;
 const from=d[id];if(!change(id,v,delayed))return;
 if(id==='wings'){state.wingPage=wingPageFor(v);paint(true);return}
 if(id.endsWith('_inkDesign')||id.endsWith('_glowMode')||wlKeys.includes(id)||['trx','human'].includes(id)&&(v===0||from===0)||['bonus','slot','inkDesign','lab','eye','horn','glowMode','hud','dir','digest'].includes(id)||/^(?:eyes|mark)\d$/.test(id))paint(true);
 else updateOne(id)
}
function adjust(id,dir,shift,ctrl,quiet=false){
 if(requires(id))return;
 const o=options[id];
 if(o.kind==='number'){
  const prev=d[id];
  if(change(id,prev+dir*step(id,shift,ctrl),true)){
   updateOne(id);if(id==='autoThreshold')afterAlchemy();if(!quiet)sound(d[id]===init[id]?'reset':'tick')
  }
 }else if(o.kind==='choice'){
  const prev=d[id];selectChoice(id,(prev+dir+o.items.length)%o.items.length,true);
  if(!quiet)sound('flip')
 }
}
function resetOne(id){
 if(requires(id))return;
 if(change(id,init[id])){updateOne(id);if(id==='autoThreshold')afterAlchemy();sound('reset');const r=$('[data-control="'+id+'"] .anchor');if(r&&d.motion)r.animate([{filter:'brightness(3)'},{filter:'brightness(1)'}],{duration:250})}
}
function handle(action){
 hideHint();const [k,id,i]=action.split(':'),n=Number(id);
 if(state.closed){if(k==='open')openPanel();return}
 if(handleGrowth(k,id,n)||handleAlchemy(k,id,n)||memberAction(k)||outfitAction(k,id,i,n))return;
 switch(k){
 case 'optionHelp':optionHelp();break;
 case 'totals':dialog('totals','变身属性加成',bonusNumbers().map((v,i)=>readRow(stats[i],addText(v),stages[i])).join(''));break;
 case 'copyHair':case 'copySkin':{
  const hair=k==='copyHair',key=hair?'hairColor':'skinColor';
  if(change(key,hair?'#efe9dd':'#e9b598'))paint(true);
  if(!requires(key))notify(T('已采用演示角色的当前颜色'));else notify(T(requires(key)));break
 }
 case 'region':go('region',n);return;
 case 'legacySet':legacySet();return;
 case 'tone':if(!d[regionKey('ink')])return;storeGroup({[regionKey('ink'+id)]:d[regionKey('inkColor')],[regionKey('shine'+id)]:d[regionKey('glowColor')]});paint(true);notify(T('已记录当前颜色'));break;
 case 'sample':state.hudDemo=n;paint(true);break;
 case 'bind':dialog('bind',options['key'+n].label,'<p>'+T('请按键…')+'</p><p>'+T('选择一项后按下新按键。Delete 解除绑定，Esc 取消。')+'</p>',false,{index:n});break;
 case 'tab':case 'side':case 'part':case 'sub':case 'adv':case 'settingPage':case 'drain':case 'settings':case 'thrall':go(k,n);return;
 case 'fold':go('fold',Number(!state.fold));return;
 case 'close':closePanel();return;
 case 'back':dismiss();sound('back');return;
 case 'preferences':case 'listen':state.settings=k==='listen'?5:4;go('tab',4);return;
 case 'fullscreen':{
  const fp=document.fullscreenElement?document.exitFullscreen():document.documentElement.requestFullscreen?.();
  fp?.catch(()=>notify(T('请使用浏览器全屏')));return
 }
 case 'audio':case 'toggle':{
  const key=k==='audio'?'audio':id;
  if(!change(key,!d[key]))return;
  if(key==='audio')drawTop();
  if(key==='autoBottle')afterAlchemy();
  paint(true);sound(d[key]?'on':'off');return
 }
 case 'reset':resetOne(id);return;
 case 'inc':case 'dec':adjust(id,k==='inc'?1:-1,false,false);return;
 case 'list':list(id);break;
 case 'pick':if(state.modal)dismiss();selectChoice(id,Number(i));break;
 case 'number':case 'custom':editor(id);break;
 case 'save':saveInput();return;
 case 'color':if(change(id,auras[Number(i)]))paint(true);break;
 case 'repaint':refreshGlyph();if(d.motion&&inkState().startsWith('生效'))$$('.inkGlyph').forEach(e=>e.animate([{transform:'scale(.88)',opacity:.1},{transform:'scale(1.07)',opacity:1},{transform:'scale(1)'}],{duration:380}));notify(T(inkState()));break;
 case 'form':state.form=!state.form;paint(true);break;
 case 'undo':undoOnce();return;
 case 'resetPage':{
 const ids=[...new Set([...$$('[data-control]',pane).map(x=>x.dataset.control),...$$('[data-do^="toggle:"]',pane).map(x=>x.dataset.do.split(':')[1])])];
 if(state.tab===1&&state.side===3&&state.sub===2)ids.push(...['inkHigh','inkLow','shineHigh','shineLow'].map(k=>regionKey(k)));
 ask('resetPage','恢复本页默认','将当前页面的选项恢复为默认值。其他页面保持不变。',ids);break
 }
 case 'resetRatio':ask('resetRatio','恢复本组默认','将两项缩放恢复至 1.00 ×，保留开关和装备选择。',['sizeA','sizeB']);break;
 case 'restart':ask('restart','重置演示','将所有选项、示例数据及输入统计还原到首次打开时的状态。');break;
 case 'confirm':confirmModal();return;
 case 'cue':sound(cueKeys[n],true);return;
 case 'help':help();break;
 default:return
 }
 sound('accept')
}

function arm(){music.enable()}
document.addEventListener('fullscreenchange',drawTop);
document.addEventListener('click',e=>{
 const target=e.target.closest('button[data-do]');
 if(target&&!target.disabled){arm();handle(target.dataset.do)}
 else if(e.target===layer&&state.modal){dismiss();sound('back')}
});
document.addEventListener('pointerover',e=>{
 const hint=e.target.closest('[data-hint]');
 if(hint!==hot){hot=hint;showHint(hint)}
 const el=e.target.closest('button:not(:disabled),.hitbox[aria-disabled=false]');
 if(!el||drag||e.pointerType==='touch'||(e.relatedTarget&&el.contains(e.relatedTarget)))return;
 if(mouseUsed)sound('focus');
});
document.addEventListener('pointerout',e=>{if(hot&&(!e.relatedTarget||!hot.contains(e.relatedTarget))){hot=null;hideHint()}});
function trackSet(x){
 if(!drag)return;
 const {id,left,width}=drag,o=options[id];
 const v=o.lo+clamp((x-left)/width,0,1)*(o.hi-o.lo);
 if(change(id,v,true)){updateOne(id);sound('tick')}
}
function endTrack(cancel=false){
 if(!drag)return;
 const {id,el,startValue,pointer}=drag;
 drag=null;el.classList.remove('holding');if(el.hasPointerCapture(pointer))el.releasePointerCapture(pointer);
 if(cancel){d[id]=startValue;updateOne(id);if(id==='volume')music.level()}
 if(startValue!==d[id]){
  undo.push({id,prev:startValue,t:0});if(undo.length>100)undo.shift();
  schedule(id);apply(id)
 }
 updateInput();
 if(id==='autoThreshold'&&!cancel)afterAlchemy();
 const ui=$('[data-do="undo"]');if(ui)ui.disabled=!undo.length;
}
document.addEventListener('pointerdown',e=>{
 arm();mouseUsed=true;keyboardUsed=false;if(gamePad){gamePad=false;footer()}
 if(e.button===1&&e.target.closest('[data-control]')&&!state.modal){
  const id=e.target.closest('[data-control]').dataset.control;
  e.preventDefault();if(options[id]?.kind==='number')resetOne(id);return
 }
 const el=e.target.closest('[data-track]');
 if(!el||e.button!==0||state.modal||state.closed||drag)return;
 const id=el.dataset.track;
 if(requires(id))return;
 hideHint();e.preventDefault();el.focus({preventScroll:true});
 const r=el.getBoundingClientRect();
 apply(id);drag={el,id,startValue:d[id],left:r.left,width:r.width,pointer:e.pointerId};
 el.setPointerCapture(e.pointerId);el.classList.add('holding');trackSet(e.clientX)
});
document.addEventListener('pointermove',e=>{
 if(gamePad){gamePad=false;footer()}
 if(drag&&e.pointerId===drag.pointer)trackSet(e.clientX)
});
document.addEventListener('pointerup',e=>{if(drag&&e.pointerId===drag.pointer)endTrack()});
document.addEventListener('pointercancel',()=>endTrack(true));
document.addEventListener('lostpointercapture',()=>endTrack());
document.addEventListener('auxclick',e=>{if(e.button===1&&e.target.closest('[data-control]'))e.preventDefault()});
window.addEventListener('blur',()=>{endTrack();flush();hideHint()});
window.addEventListener('pagehide',flush);
function wheelUnits(e,id){
 const delta=Math.abs(e.deltaY)>=Math.abs(e.deltaX)?e.deltaY:e.deltaX;
 if(!delta)return 0;
 const magnitude=Math.abs(delta),sign=Math.sign(delta),time=performance.now();
 const key=[id,sign,e.shiftKey,e.ctrlKey,e.deltaMode,d.wheel].join(':');
 if(key!==buffer.key||time-buffer.ts>230)buffer={key,amount:0,ts:time};
 buffer.ts=time;
 if(d.wheel===1||e.deltaMode!==0||d.wheel===0&&magnitude>=45){
  return sign*(e.deltaMode===1?clamp(Math.round(magnitude/3),1,8):clamp(Math.round(magnitude/108),1,8))
 }
 buffer.amount+=magnitude;
 const size=d.wheel===2?80:53,steps=Math.floor(buffer.amount/size);buffer.amount%=size;
 return sign*Math.min(steps,5)
}
document.addEventListener('wheel',e=>{
 if(e.ctrlKey)e.preventDefault();
 if(state.closed||state.modal||drag){if(drag)e.preventDefault();return;}
 const target=e.target.closest('[data-wheel]');
 if(!target)return;
 e.preventDefault();e.stopPropagation();hideHint();
 const id=target.dataset.wheel;
 if(requires(id))return;
 const count=wheelUnits(e,id);
 if(!count)return;
 statsInput.wheel+=Math.abs(count);
 const dir=Math.sign(count)*(d.reverse?-1:1)*(options[id].kind==='number'?-1:1);
 for(let i=0;i<Math.abs(count);i++)adjust(id,dir,e.shiftKey,e.ctrlKey,i>0);
 updateInput()
},{passive:false,capture:true});
function focusable(){
 return $$('button:not(:disabled),[role="slider"][tabindex="0"],input',state.modal||state.closed?layer:shell).filter(x=>x.offsetWidth&&x.offsetHeight&&!x.closest('[inert]'))
}
function moveFocus(dir){
 const targets=focusable(),a=document.activeElement;
 if(!targets.includes(a)){(state.closed||state.modal?targets[0]:$('[data-track]:not([aria-disabled=true])')||$('.pick.selected')||targets[0])?.focus();return}
 const r=a.getBoundingClientRect(),horizontal=['left','right'].includes(dir),sign=['left','up'].includes(dir)?-1:1;
 let best=Infinity,el;
 for(const t of targets){
  if(t===a)continue;
  const v=t.getBoundingClientRect(),x=v.x+v.width/2-r.x-r.width/2,y=v.y+v.height/2-r.y-r.height/2;
  const dist=(horizontal?x:y)*sign,offset=Math.abs(horizontal?y:x);
  if(dist<3)continue;
  const cost=dist+offset*2+offset*offset/Math.max(1,dist)*.3;
  if(cost<best){best=cost;el=t}
 }
 if(el){el.focus({preventScroll:true});el.scrollIntoView({block:'nearest'});sound('focus')}
}
function input(key,shift=false,ctrl=false){
 const f=document.activeElement,act=f?.dataset.do?.split(':')||[],id=f?.dataset.track||f?.closest('[data-control]')?.dataset.control;
 if(key==='escape'){
  if(drag)endTrack(true);else if(state.closed)openPanel();else if(state.modal){dismiss();sound('back')}else closePanel();return true
 }
 if(state.closed){if(key==='enter'){openPanel();return true}return false}
 if(drag)return false;
 if(state.modal?.type==='input'&&key!=='tab'){if(key==='enter'&&f.tagName==='INPUT'){saveInput();return true}return false}
 if(key==='tab'){
  const a=focusable();let i=a.indexOf(f)+(shift?-1:1);if(i<0)i=a.length-1;
  a[i%a.length]?.focus();return true
 }
 if(!state.modal){
  if(ctrl&&key==='z'){undoOnce();return true}
  if(key==='q'||key==='e'){go('tab',(state.tab+(key==='q'?4:1))%5);return true}
  if(key==='f1'){help();return true}
  if(key==='f2'){apply('lab');saved.lab=d.lab=1-d.lab;if(state.tab===4&&state.settings===6)paint(true);else footer();return true}
  if(key==='home'&&id&&options[id]?.kind==='number'){resetOne(id);return true}
  if(key==='enter'&&f?.dataset.track){editor(id);return true}
  if((key==='arrowleft'||key==='arrowright')&&id&&['number','choice'].includes(options[id]?.kind)&&act[0]!=='toggle'){
    adjust(id,key==='arrowleft'?-1:1,shift,ctrl);return true
  }
 }
 if(key.startsWith('arrow')){moveFocus(key.slice(5));return true}
 return false
}
document.addEventListener('keydown',e=>{
 arm();keyboardUsed=true;
 if(state.modal?.type==='bind'){captureKey(e);return}
 const k=e.key.toLowerCase();
 if(e.target.id!=='quickSearch'&&e.repeat&&['escape','enter','q','e','f1','f2'].includes(k)){e.preventDefault();return}
 if(e.target.id==='quickSearch'&&!['tab','escape'].includes(k)){
  if(k==='enter'&&!e.isComposing){e.preventDefault();$('.items .item:not([hidden])',layer)?.click()}
  if(k==='arrowdown'){e.preventDefault();$('.items .item:not([hidden])',layer)?.focus()}
  return
 }
 if(input(k,e.shiftKey,e.ctrlKey))e.preventDefault()
});
let padFrame=0,pressed={};
function padPoll(){
 const g=Array.from(navigator.getGamepads?.()||[]).find(p=>p&&p.connected&&p.mapping==='standard');
 if(!g){padFrame=0;if(gamePad){gamePad=false;footer()}return}
 const now=performance.now();
 const down=i=>g.buttons[i]?.pressed;
 const controls=[down(12)||g.axes[1]<-.58,down(13)||g.axes[1]>.58,down(14)||g.axes[0]<-.58,down(15)||g.axes[0]>.58,down(0),down(1),down(4),down(5),down(3)];
 controls.forEach((hit,i)=>{
  if(!hit){pressed[i]=0;return}
  if(pressed[i]&&(i>=4||now<pressed[i]))return;
  pressed[i]=now+(pressed[i]?115:365);
  if(!gamePad){gamePad=true;footer()}
  const k=['arrowup','arrowdown','arrowleft','arrowright','enter','escape','q','e','home'][i];
  if(k==='enter'&&state.modal?.type!=='input'&&!state.closed){
   if(!focusable().includes(document.activeElement))moveFocus('down');
   else if(document.activeElement.dataset.track)input('enter');else document.activeElement.click()
  }else input(k,down(6),down(7))
 });
 padFrame=requestAnimationFrame(padPoll)
}
window.addEventListener('gamepadconnected',()=>{if(!padFrame)padPoll()});
const destinations={
 growth:{tab:0},trx:{tab:1,side:0,sub:0,part:3},horns:{tab:1,side:0,sub:0,part:5},
 headwear:{tab:1,side:0,sub:1,part:5},weilong:{tab:1,side:0,sub:0,part:1},
 tattoos:{tab:1,side:3,sub:0},drain:{tab:2,drain:0},concentrate:{tab:2,drain:3,group:2,recipe:0,qty:1},
 thralls:{tab:3},settings:{tab:4,settings:0,settingPage:0}
};
function openDestination(){
 const key=location.hash.slice(1).toLowerCase();
 if(Object.hasOwn(destinations,key)){
  if(state.modal||state.closed)dismiss(false);flush();
  Object.assign(state,destinations[key],{fold:false,closed:false})
 }
 paint()
}
window.addEventListener('hashchange',openDestination);
openDestination();
if(navigator.getGamepads&&Array.from(navigator.getGamepads()).some(Boolean))padPoll();

