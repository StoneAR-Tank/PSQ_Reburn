const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'})[c]);
function img(id,cls=''){return `<img class="${cls}" data-art="${id}" draggable="false" alt="">`}
function hydrate(root){
 for(const i of $$('img[data-art]',root)){
  const key=i.dataset.art;
  if(!art[key])throw Error('missing art '+key);
  if(!i.hasAttribute('src'))i.src=art[key]
 }
}
const glyphs={
 close:'M5 5L19 19M5 19L19 5',undo:'M8 4L3 9 8 14M4 9H14A6 6 0 1 1 14 21H10',
 reset:'M4 10A8 8 0 1 1 6 18M4 4V10H10',left:'M15 4L7 12 15 20',right:'M9 4L17 12 9 20',
 expand:'M4 9V4H9M15 4H20V9M20 15V20H15M9 20H4V15',compress:'M4 9H9V4M15 4V9H20M20 15H15V20M9 20V15H4',
 check:'M4 12L10 18 21 5',plus:'M5 12H19M12 5V19',minus:'M5 12H19',
 volume:'M3 9H7L12 5V19L7 15H3ZM16 9Q19 12 16 15M19 5Q25 12 19 19',
 mute:'M3 9H7L12 5V19L7 15H3ZM16 9L22 15M16 15L22 9',
 help:'M9 8C9 3 17 3 17 8C17 11 12 11 12 15M12 18V19M12 1A11 11 0 1 1 11.99 1Z',
 mouse:'M5 9A7 7 0 1 1 19 9V15A7 7 0 1 1 5 15ZM12 6V10',
 scroll:'M7 8L12 3 17 8M7 16L12 21 17 16',tick:'M4 12L10 18 20 6',
 arrow:'M4 12H20M14 6L20 12 14 18',swatch:'M12 2L21 12 12 22 3 12Z',
};
function icon(k,cls=''){
 return `<svg class="icon ${cls}" viewBox="0 0 24 24" aria-hidden="true"><path d="${glyphs[k]}"/></svg>`
}
function use(k,cls=k){return `<svg class="${cls}" aria-hidden="true" viewBox="0 0 ${k==='jewel'?'40 40':k==='corner'?'100 100':'140 22'}"><use href="#${k}"/></svg>`}
function corners(){return [0,1,2,3].map(i=>use('corner','corner c'+i)).join('')}
function b(action,label,cls='',attrs='',content=''){
 return `<button class="${cls}" data-do="${action}" aria-label="${esc(T(label))}" ${attrs}>${content||T(label)}</button>`
}
const tip=s=>`data-hint="${esc(T(s))}"`;
const mini=(key,action,label,cls='')=>b(action,label,'mini '+cls,tip(label),icon(key));
function nav(items,key,n){
 return items.map((s,i)=>b(key+':'+i,s,'navitem'+(n===i?' active':''),`aria-pressed="${n===i}"`,`<span>${T(s)}</span>`)).join('')
}
function crest(){return `<span class="panelCrest" aria-hidden="true" style="--pattern:url(${art.rank7})"></span>`}
function inscription(label){return installedLocale?label:`<svg class="sealTitle" role="img" aria-label="${label}" viewBox="0 0 4360 1220"><use href="#sigil"/></svg>`}
function drawTop(){
 mast.innerHTML=`<div class="brand">${crest()}<strong>${inscription(T('魅魔面板'))}</strong></div>
 <nav class="mainnav">${nav(labels,'tab',state.tab)}</nav>
 <div class="tools">${mini(d.audio?'volume':'mute','audio',d.audio?'静音':'开启声音')}${mini(document.fullscreenElement?'compress':'expand','fullscreen','全屏')}${mini('close','close','关闭面板','x')}</div>`;
 hydrate(mast)
}
function footer(){
 let row=gamePad?[['✚','选择'],['LB / RB','切换标签'],['A','确认'],['B','返回']]:
 [[icon('mouse'),'滚轮调整'],['Shift','精调'],['Ctrl','快调'],['中键','恢复默认'],['Q / E','切换标签']];
 keys.innerHTML=`<div class="binds">${row.map(([k,l])=>`<span><kbd>${k==='中键'?T(k):k}</kbd>${T(l)}</span>`).join('')}</div>
 <div id="meter"></div><div class="signature">${b('help','操作说明','help',tip('操作说明'),icon('help')+' '+T('操作说明'))}<i></i>${T('本地演示')}<small>PSQ · II</small></div>`;
 updateInput()
}
function updateInput(){
 const el=$('#meter');if(!el)return;
 el.innerHTML=d.lab?`${T('滚轮')} <strong>${statsInput.wheel}</strong> · ${T('变化')} <strong>${statsInput.edits}</strong> · ${T('提交')} <strong>${statsInput.commits}</strong>`:'';
}
function wheelFace(){
 let m='',seals='';
 const polar=(i,n,r)=>[250+r*Math.sin(2*Math.PI*i/n),250-r*Math.cos(2*Math.PI*i/n)].map(v=>v.toFixed(2)).join(',');
 for(let i=0;i<120;i++){
  m+=`M${polar(i,120,238)}L${polar(i,120,i%10===0?218:i%5===0?224:232)}`;
  if(i%10===0)seals+=`<g transform="rotate(${i*3} 250 250)"><path d="M250 3L254 17 250 29 246 17Z" fill="url(#gold)" stroke="none"/><path d="M243 49L250 34 257 49 250 59Z M250 59V72"/></g>`;
 }
 const poly=(n,s,r,off=0)=>'M'+Array.from({length:n},(_,i)=>polar(s*i+off,n,r)).join('L')+'Z';
 return `<svg class="orbit" viewBox="0 0 500 500" aria-hidden="true"><g fill="none" stroke="currentColor" stroke-width=".85">
 ${[241,238,225,215,211,179,174,129].map(r=>`<circle cx="250" cy="250" r="${r}"/>`).join('')}
 <g class="orbitTicks"><path d="${m}"/>${seals}</g>
 <path d="${poly(5,2,212)} ${poly(5,2,212,.5)} ${poly(10,1,179)}" opacity=".62"/>
 <circle cx="250" cy="250" r="195" stroke-dasharray="2 10" stroke-width="2"/></g></svg>`
}
const orbit=wheelFace();
function getSummary(i){
 const k=(i===3&&state.part===3&&state.sub===1)?'human':summaries[i];
 return summaryForPart(i)||display(k)
}
function stage(){
 const links=[[47,21],[45,29],[37,36],[47,49],[47,86],[54,10],[62,26],[55,47],[55,56]];
 const positions=[16,33.5,51,68.5,86,21,41.5,62,82.5];
 const hilite=i=>state.side===0&&state.part===i;
 const lines=links.map(([x,y],i)=>{
 const left=i<5,a=left?28:72,m=left?33:67,c=positions[i];
 return `<g class="${hilite(i)?'lit':''}"><path d="M${a} ${c}H${m}L${x} ${y}"/><path class="tip" d="M${x} ${y-.63}l.54 .63 -.54 .63 -.54 -.63Z"/></g>`}).join('');
 const picks=parts.map((name,i)=>b('part:'+i,name,'pick '+(i<5?'west ':'east ')+(hilite(i)?'selected':''),`style="--y:${positions[i]}%" data-item="${i}" data-hint="${esc(getSummary(i))}" aria-pressed="${hilite(i)}"`,
  img('psqTransform_'+icons[i])+`<span><strong>${T(name)}</strong><small data-part="${i}">${getSummary(i)}</small></span>`)).join('');
 return `<section id="doll" class="sheet doll">
 <div class="stageTitle">${use('ornament')}<span>${T('变身外观')}</span>${use('ornament')}</div>
 <div class="aura"></div>${orbit}
 ${img('psqTransform_portrait','portrait')}
 <div class="dust">${Array.from({length:29},(_,i)=>`<i style="left:${30+(i*31%41)}%;top:${13+(i*41%78)}%;animation-delay:-${(i*.61).toFixed(2)}s;--a:${(i%5)*.5+3}s"></i>`).join('')}</div>
 <svg class="links" viewBox="0 0 100 100" preserveAspectRatio="none" aria-hidden="true">${lines}</svg>
 ${picks}
 <div class="dollCaption"><i></i>${d.preset>=3?'UBE':'3BA'}<i></i></div>
 </section>`;
}
const rowHead=(s,right='')=>`<div class="rowHead"><span>${T(s)}</span><i></i>${right}</div>`;
function title(id,s,extra=''){
 return `<div class="sectionHead">${img(id)}<h2>${T(s)}</h2>${extra}</div>`
}
function markBlock(id){
 const why=requires(id);
 return why?`aria-disabled="true" disabled`:''
}
function toggle(id,compact=false){
 const o=options[id],v=id==='divert'&&d.autoBottle?false:d[id],on=v?'开启':'关闭',why=requires(id);
 return `<div class="switchbox ${compact?'compact':''}" ${why?tip(why):''}>${b('toggle:'+id,o.label,'switch '+(v?'on':''),`role="switch" aria-checked="${v}" ${markBlock(id)} ${compact?tip(o.label):''}`,
 `${compact?'':'<span>'+T(o.label)+'</span>'}<span class="switchgem">${use('jewel')}<em>${T(on)}</em></span>`)}</div>`;
}
function selector(id,short=false){
 const o=options[id],why=requires(id);
 return `<div class="choice ${short?'short':''}" data-control="${id}" ${why?tip(why):''}>
 ${short?'':`<span class="caption">${T(o.label)}</span>`}
 <div class="reel" data-wheel="${id}">
 ${b('dec:'+id,'上一项','arrow',markBlock(id),icon('left'))}
 ${b('list:'+id,o.label,'choiceValue',markBlock(id)+' '+tip('点击展开列表'),`<span data-choice="${id}">${display(id)}</span>`)}
 ${b('inc:'+id,'下一项','arrow',markBlock(id),icon('right'))}
 </div></div>`
}
function slider(id,small=false){
 const o=options[id],v=d[id],active=init[id]!==v,why=requires(id);
 const at=ratio(id,init[id])*100;
 const n=v=>o.unit==='×'?(v/100).toFixed(2):v+o.unit;
 const reset=b('reset:'+id,'恢复默认','mini reset',`${markBlock(id)} ${tip('恢复默认')}`,icon('reset'));
 return `<div data-control="${id}" class="scale ${small?'small':''} ${why?'locked':''} ${active?'changed':''}" style="--at:${at}%;--pct:${100*ratio(id,v)}%">
 <div class="scaleHead"><span class="scaleName">${T(o.label)}</span>${o.toggle?toggle(o.toggle,true):''}
 <div class="readout" data-wheel="${id}" ${why?tip(why):''}>
 ${b('number:'+id,o.label,'number',markBlock(id)+' '+tip('点击输入数值'),`<strong>${numberValue(id,v)}</strong><i>${o.unit}</i>`)}${reset}
 </div></div>
 <div class="rail" data-wheel="${id}" ${why?tip(why):''}>
 ${b('dec:'+id,'减小','arrow',markBlock(id),icon('left'))}
 <div class="hitbox" data-track="${id}" role="slider" tabindex="${why?-1:0}" aria-label="${esc(T(o.label))}" aria-valuemin="${n(o.lo).toString().replace('%','')}" aria-valuemax="${n(o.hi).toString().replace('%','')}" aria-valuenow="${numberValue(id,v)}" aria-valuetext="${display(id)}" aria-disabled="${!!why}">
 <div class="bar"><div class="flow"></div></div><div class="notches"></div>
 <div class="anchor"></div><div class="thumb">${use('jewel')}</div>
 ${small?'':`<div class="rulers"><span>${n(o.lo)}</span>${at>10&&at<90?`<span>${n(init[id])}</span>`:'<span></span>'}<span>${n(o.hi)}</span></div>`}
 </div>
 ${b('inc:'+id,'增加','arrow',markBlock(id),icon('right'))}
 </div></div>`
}
function colors(id){
 const v=d[id],why=requires(id);
 return `<div class="palette" data-control="${id}" ${why?tip(why):''}><span>${T(options[id].label)}</span>
 <div>${auras.map((c,i)=>b('color:'+id+':'+i,c,'swatch '+(c===v?'picked':''),`style="--sw:${c}" ${markBlock(id)} aria-pressed="${c===v}"`,'<i></i>')).join('')}
 ${b('custom:'+id,'自定义颜色','swatch more '+(!auras.includes(v)?'customColor':''),markBlock(id)+' style="--sw:'+v+'" '+tip('自定义颜色'),icon('plus'))}</div></div>`;
}
function renderRow(id){
 switch(options[id].kind){
 case 'number':return slider(id,true);
 case 'toggle':return toggle(id);
 case 'choice':return selector(id);
 case 'color':return colors(id);
 }
}
const rows=(...ids)=>ids.map(renderRow).join('');
const group=(...ids)=>`<div class="group">${rows(...ids)}</div>`;
const smallTabs=(names,selected,act='sub')=>`<div class="smallTabs">${nav(names,act,selected)}</div>`;
const readRow=(label,text,i='')=>`<div class="reading"><span>${i?img(i):''}${T(label)}</span><strong>${T(text)}</strong></div>`;
const btn=(k,s,style='')=>b(k,s,'metal '+style);

function partView(){
 const i=state.part,n=state.sub,ts=tabs[i];
 const h=title('psqTransform_'+(i===5?['horn','crown','eye','hair','hair'][n]:icons[i]),parts[i],ts&&ts.length===2?smallTabs(ts,n):'')+(ts&&ts.length>2?smallTabs(ts,n):'');
 if(i===3)return h+`<div class="trxBlock">${selector(n?'human':'trx')}${n?'':toggle('transformTrx')}</div>
 ${rowHead('尺寸与比例',mini('reset','resetRatio','恢复本组默认'))}
 <div class="sizeBox">${slider('sizeA')}${slider('sizeB')}</div>`;
 if(i===8)return h+(n===1?group('hide'):slider('height')+slider('chest')+slider('hips'));
 if(i===0)return h+[group('preset'),group('skin'),group('skinActive','skinColor','tint')+b('copySkin','采用当前肤色','metal',markBlock('skinColor'))][n];
 if(i===5)return h+[hornView(),headwearView(),group('eye')+eyeInfo('eye'),group('hair'),group('hairEnable','hairColor')+b('copyHair','采用当前发色','metal',markBlock('hairColor'))][n];
 return h+clothingView(i);
}
function extraView(){
 const n=state.adv;
 return title('psqSpellGemalteration','进阶设置')+smallTabs(advanced,n,'adv')+[
  group('boost','walk','fear','crime'),group('exposure','costEnabled','cost'),group('hide')][n]
}
function bonusNumbers(){
 const active=d.bonus;
 return [100,100,100,300].map((base,i)=>active?(base+state.received[i]+state.plus[i])*(active===1?state.rank*10:d['attr'+i])/100:0).concat(active?state.rank*(active===1?50:d.attr4):0)
}
function bonusView(){
 const manual=d.bonus===2,values=bonusNumbers();
 return title('psqTransform_bonus','变身加成')+selector('bonus')+rowHead('变身属性加成')+
 (manual?stats.map((_,i)=>slider('attr'+i,true)).join('')+btn('totals','查看实际加成'):stats.map((s,i)=>readRow(s,'+'+fmt(values[i]),stages[i])).join(''))
}
function journal(){
 return `<div class="journal">${b('undo','撤销','textbtn',undo.length?'':'disabled',icon('undo')+T('撤销'))}<span class="flourish">${use('ornament')}</span>${b('optionHelp','选项说明','textbtn','',icon('help')+T('选项说明'))}<span class="flourish">${use('ornament')}</span>
 ${b('resetPage','恢复本页默认','textbtn','',icon('reset')+T('恢复本页默认'))}</div>`;
}
function transformView(){
 return stage()+`<section id="inspector" class="sheet inspector">${corners()}<nav class="subnav">${nav(sides,'side',state.side)}${mini(state.fold?'left':'right','fold',state.fold?'展开':'收起','fold')}</nav>${state.fold?'':`<div class="scroller inner ${state.side===0&&state.part===3?'trx':''}">${[partView,extraView,bonusView,inkView][state.side]()}</div>${journal()}`}</section>`;
}
function bar(name,val,limit){
 return `<div class="progress">${readRow(name,fmt(val)+' / '+fmt(limit))}<div><i style="--v:${Math.min(100,100*val/limit)}%"></i></div></div>`
}
function badge(id){
 return `<div class="badge">${img('psqGrowthArt8')}${img(id)}</div>`
}
const stages=['psqGrowthArt4','psqGrowthArt1','psqGrowthArt5','psqGrowthArt2','psqGrowthArt3'];
function focusKey(el=document.activeElement){
 return el?.dataset.do?'[data-do="'+el.dataset.do+'"]':el?.dataset.track?'[data-track="'+el.dataset.track+'"]':''
}
function focusBack(sel,root=document){if(sel)$(sel,root)?.focus({preventScroll:true})}
function paint(same=false){
 hot=null;
 const keep=same?focusKey():'',scroll=same?$('.scroller',pane)?.scrollTop||0:0;
 hideHint();rootVars();
 if(!same||!mast.children.length||state.tab===4)drawTop();
 footer();
 pane.className=state.tab===1?'transform'+(state.fold?' folded':''):'twin';
 if(same&&state.tab===1&&$('#doll')&&$('#inspector')){
  const a=document.createElement('template');a.innerHTML=transformView();$('#inspector').replaceWith(a.content.querySelector('#inspector'));for(let i=0;i<9;i++)updateSummary(i);$('.dollCaption').innerHTML='<i></i>'+(d.preset>=3?'UBE':'3BA')+'<i></i>';
 }else pane.innerHTML=[profile,transformView,drainView,thrall,settingsView][state.tab]();
 hydrate(pane);refreshGlyph();syncLive();focusBack(keep);
 if($('.scroller',pane))$('.scroller',pane).scrollTop=scroll;
 if(!same&&d.motion)pane.animate([{opacity:.55,transform:'translateY(.4rem)'},{opacity:1,transform:'translateY(0)'}],{duration:180,easing:'ease-out'})
}
function updateSummary(i){
 const el=$('[data-part="'+i+'"]');if(el){el.textContent=getSummary(i);el.parentElement.parentElement.dataset.hint=el.textContent}
}
function updateOne(id){
 const o=options[id],el=$('[data-control="'+id+'"]');
 if(el&&o.kind==='number'){
  el.style.setProperty('--pct',100*ratio(id,d[id])+'%');
  el.classList.toggle('changed',d[id]!==init[id]);
  $('.number strong',el).textContent=numberValue(id,d[id]);
  const h=$('.hitbox',el);h.setAttribute('aria-valuenow',numberValue(id,d[id]));h.setAttribute('aria-valuetext',display(id));
  if(d.motion&&!drag)$('.number',el).animate([{color:'#fff8e2'},{color:'#ffbdbe'}],{duration:120})
 }
 if(el&&o.kind==='choice'){
  $('[data-choice]',el).textContent=display(id);
  for(const list of $$('[data-options="'+id+'"]')){
   $$('button',list).forEach(e=>{const chosen=Number(e.dataset.entry)===d[id];e.classList.toggle('chosen',chosen);e.setAttribute('aria-pressed',String(chosen))});
  }
 }
 const i=id==='human'?3:summaries.indexOf(id);if(i!==-1)updateSummary(i);
 const undoBtn=$('[data-do="undo"]');if(undoBtn)undoBtn.disabled=!undo.length;
 if(/(^|_)(intensity|opacity)$/.test(id))refreshGlyph();
 if(id==='preset'&&$('.dollCaption'))$('.dollCaption').innerHTML='<i></i>'+(d.preset>=3?'UBE':'3BA')+'<i></i>';
 syncLive(id)
 updateInput()
}
