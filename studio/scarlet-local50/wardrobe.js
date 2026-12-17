/* Only the crown, earrings, veil and blindfold have independent slots.
   A torso, glove, shoe or tail selection directly indexes its complete bundle.
   The three dragon horns share the ordinary demon horn selector. */
const headSlots=catalog.slots.filter((slot,i)=>catalog.groups[i]===3&&slot!==48);
const wlIndex=(slot,id)=>catalog.items[catalog.slots.indexOf(slot)].indexOf(id)+1;
const wlId=(slot,values=d)=>{
 if(slot===48)return hornIds[values.horn-hornBase]||0;
 const i=catalog.slots.indexOf(slot),g=catalog.groups[i];
 if(g===undefined)return 0;
 if(g===3)return catalog.items[i][values['wl'+slot]-1]||0;
 return wornSet(g,values).find(id=>catalog.pieces[id].slot===slot)||0;
};
function wornSet(g,values=d){
 if(g===3)return headSlots.map(slot=>wlId(slot,values)).filter(Boolean);
 return catalog.bundles[g]?.[values[wlKeys[g]]-outfits.length]?.[1]||[]
}
const cosplayEar=()=>d.wl43>catalog.items[catalog.slots.indexOf(43)].length;
const headCount=()=>wornSet(3).length+Number(cosplayEar())+Number(!!d.blindfold);
const isHeadwear=([name,ids])=>!ids.some(id=>catalog.pieces[id].slot===48);
function presetName(){
 if(!headCount())return '';
 if(!cosplayEar()){
  const ids=wornSet(3);
  const match=catalog.bundles[3].find(([s,list])=>list.length===ids.length&&ids.every(x=>list.includes(x)));
  if(match)return match[0]
 }
 return T('自选')+' · '+headCount()+T('件')
}
function summaryForPart(i){
 if(i!==5||!headCount())return '';
 return d.horn?display('horn')+' · +'+headCount():T('头饰')+' × '+headCount()
}
function chooseHeadwear(index){
 const pack=catalog.bundles[3][index];
 if(!pack||!isHeadwear(pack))return;
 const patch={};
 for(const s of headSlots)patch['wl'+s]=wlIndex(s,pack[1].find(id=>catalog.pieces[id].slot===s));
 storeGroup(patch);paint(true);sound('accept');
}
function changeGarment(id,v){
 if(!(id==='blindfold'||id==='horn'||wlKeys.includes(id)||headSlots.some(slot=>id==='wl'+slot)))return false;
 if(Number.isInteger(v)&&v>=0&&v<options[id].items.length&&v!==d[id]){
  storeGroup({[id]:v});paint(true)
 }
 return true
}
function headwearView(){
 const presetPicker=b('bundleList:3','头饰组合','metal presetDoor','',T('头饰组合')+'<span>'+(presetName()||T('选择预设'))+'</span>'+icon('right'));
 const clear=b('clearWL:3','清空头饰','textbtn',headCount()?'':'disabled',icon('reset')+T('清空头饰'));
 return `<div class="wearPage headMix">
  ${rowHead('头饰搭配',clear)}${presetPicker}
  <div class="pieces">${headSlots.map(n=>selector('wl'+n)).join('')}${selector('blindfold')}</div>
  <div class="wearFoot">${img('psqTransform_horn')}<div><b>${T('恶魔角')}　${display('horn')}</b>
  <small>${T('耳饰同槽互斥，眼罩可单独搭配。')}</small></div>${btn('sub:0','换角')}</div></div>`;
}
function bundleList(){
 const choices=catalog.bundles[3].map((pack,i)=>{
  if(!isHeadwear(pack))return '';
  const [s,ids]=pack;
  return b('bundle:3:'+i,s,'item '+(presetName()===s?'chosen':''),tip(ids.map(x=>catalog.pieces[x].name).join(' · ')),img('psqTransform_crown')+'<span>'+T(s)+'</span>')
 }).join('');
 dialog('bundles','头饰组合',`<div class="items gearList">${choices}</div><p>${T('套装预设会替换本组的头冠、耳饰和面纱，保留恶魔角和眼罩。')}</p>`,true)
}
function equipmentGrid(id,indices=null){
 const items=options[id].items;
 const ids=indices||items.map((_,i)=>i);
 return `<div class="items" data-options="${id}">${ids.map(j=>b('pick:'+id+':'+j,items[j],'item '+(j===d[id]?'chosen':''),`data-entry="${j}" aria-pressed="${j===d[id]}"`,`<small>${String(j+1).padStart(2,'0')}</small><span>${T(items[j])}</span>${icon('check')}`)).join('')}</div>`
}
function clothingView(i){
 if(i===6)return wingView();
 const id=summaries[i];
 return selector(id,true)+rowHead('可选装备')+'<div class="outfitChoices">'+equipmentGrid(id)+'</div>'
}
function hornView(){
 return '<div class="hornChoices">'+selector('horn',true)+rowHead('可选装备')+equipmentGrid('horn')+'</div>'
}
function outfitAction(k,id,i,n){
 switch(k){
 case 'wingPage':state.wingPage=n;paint();sound('flip');return true;
 case 'bundleList':if(n===3){bundleList();sound('flip')}return true;
 case 'bundle':if(n===3){if(state.modal)dismiss();chooseHeadwear(Number(i))}return true;
 case 'clearWL':{
  if(n!==3)return true;
  const next=Object.fromEntries(headSlots.map(x=>['wl'+x,0]));
  next.blindfold=0;storeGroup(next);paint(true);sound('reset');return true
 }
 }
 return false
}

function wingPageFor(v){return v<outfits.length?0:1+Math.floor((v-outfits.length)/10)}
function wingView(){
 const n=state.wingPage,top=Math.ceil(catalog.wings.length/10);
 const first=outfits.length+Math.max(0,n-1)*10;
 const offset=first-outfits.length;
 const ids=n?catalog.wings.slice(offset,offset+10).map((_,i)=>first+i):outfits.map((_,i)=>i);
 const links=(i,txt,key)=>b('wingPage:'+i,txt,'mini',i<1||i>top?'disabled':'',icon(key));
 const page=n?`<div class="wingPager">${links(n-1,'上一页','left')}<small>${n} / ${top}</small>${links(n+1,'下一页','right')}</div>`:'';
 return selector('wings',true)+`<div class="wingSection"><div class="smallTabs">${nav(['静态翅膀','AWU 动态翅膀'],'wingPage',n?1:0)}</div>${page}</div>`+equipmentGrid('wings',ids)
}

