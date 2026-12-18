// Each region has a stable ID, a texture space and optional legacy set membership.
// A design uses either a seal index or a DDS thumbnail with a UV preview crop.
const inkRegions=[
 {id:'belly',name:'腹部',space:'Body',designs:catalog.tattoos.slice(1).map((name,seal)=>({name,seal}))},
 {id:'body',name:'身体',space:'Body',legacy:true,designs:[{name:'原版 · 身体纹',art:'body_0'}]},
 {id:'face',name:'面部',space:'Face',legacy:true,designs:[{name:'原版 · 面纹',art:'face_0',crop:'140% 140%',at:'50% 100%'}]},
 {id:'hands',name:'双手',space:'Hands',legacy:true,designs:[{name:'原版 · 手纹',art:'hand_0',crop:'224% 112%',at:'0% 100%'}]},
 {id:'feet',name:'双脚',space:'Feet',legacy:true,designs:[{name:'原版 · 足纹',art:'feet_0',crop:'360% 360%',at:'5% 5%'}]}
];
const inkFields='ink inkDesign inkColor glowMode glowColor opacity intensity dynamic inkTint glowTint glowAlpha inkHigh inkLow shineHigh shineLow'.split(' ');
function regionKey(key,r=inkRegions[state.region]){return r.id==='belly'?key:r.id+'_'+key}
function registerRegions(){
 for(const r of inkRegions){
  for(const field of inkFields){
   const id=regionKey(field,r);
   if(field==='inkDesign')choose(id,'纹身图案',r.designs.map(x=>x.name),r.id==='belly'?16:0);
   else if(id!==field){
    options[id]={...options[field]};init[id]=field==='ink'?false:init[field];
   }
  }
 }
}
function inkRestriction(key){
 const [r,k]=key.includes('_')?key.split('_'):['belly',key];
 const region=inkRegions.find(x=>x.id===r);
 if(!region||!inkFields.includes(k))return '';
 const mode=d[regionKey('glowMode',region)];
 if(!d[regionKey('ink',region)]&&!['ink','inkDesign'].includes(k))return '请先启用本部位';
 if(['glowColor','glowTint'].includes(k)&&mode!==2)return '仅自定义色发光时生效';
 if(['intensity','glowAlpha'].includes(k)&&!mode)return '请先打开发光';
 return ''
}
function selectedInk(r){return r.id==='belly'?asMark():d[regionKey('inkDesign',r)]}
function regionArt(r,index=selectedInk(r),cls='sealThumb'){
 const a=r.designs[index];
 if(a.seal!==undefined)return sealArt(a.seal,cls);
 return `<span aria-hidden="true" class="inkGlyph atlas ${cls}" style="--mask:url(${art[a.art]});--crop:${a.crop||'contain'};--at:${a.at||'50% 50%'}"></span>`
}
function regionBar(){
 return '<div class="regionBar">'+inkRegions.map((r,i)=>{
  const enabled=d[regionKey('ink',r)],sel=state.region===i;
  return b('region:'+i,r.name,'regionItem '+(sel?'chosen ':'')+(enabled?' lit':''),`aria-pressed="${sel}" `+tip(r.name+' · '+(enabled?r.designs[selectedInk(r)].name:'关闭')),regionArt(r)+`<span>${r.name}</span><i></i>`)
 }).join('')+'</div>'
}
function legacySet(){
 const ids=inkRegions.filter(r=>r.legacy).map(r=>regionKey('ink',r));
 const enable=!ids.every(id=>d[id]);
 storeGroup(Object.fromEntries(ids.map(id=>[id,enable])));paint(true);sound('accept')
}
function regionPicker(id){
 const r=inkRegions.find(x=>regionKey('inkDesign',x)===id);
 if(!r)return false;
 const cards=r.designs.map((entry,i)=>b('pick:'+id+':'+i,entry.name,'item '+(d[id]===i?'chosen':''),`aria-pressed="${d[id]===i}"`,regionArt(r,i)+'<span>'+T(entry.name)+'</span>'+(d[id]===i?icon('check'):''))).join('');
 dialog('list',r.name+' · 纹身图案','<div class="items artList">'+cards+'</div>',r.designs.length>4,{id});return true
}
