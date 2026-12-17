function inkState(){
 const r=inkRegions[state.region];
 if(!d[regionKey('ink')])return '未启用';
 if(r.legacy&&d.preset>=3)return '原版纹身暂不支持 UBE';
 if(!state.form&&d.transformOnly)return '仅变身时显示';
 if(d.slot===1)return '槽位已满 (0/24)';
 if(d.slot===2)return '装备遮挡或节点缺失';
 if(d.slot===3)return '未安装 SKEE';
 const others=inkRegions.filter(x=>x.space===r.space&&!(x.legacy&&d.preset>=3)&&d[regionKey('ink',x)]).sort((a,b)=>Number(!!b.legacy)-Number(!!a.legacy));
 const slot=others.indexOf(r);
 return '生效中 · '+(r.space==='Body'?'身体':r.name)+'槽 '+(slot?slot-1:r.space==='Body'?5:2)
}
function mixHex(a,b,t){
 return '#'+[1,3,5].map(i=>Math.round(parseInt(a.slice(i,i+2),16)*(1-t)+parseInt(b.slice(i,i+2),16)*t).toString(16).padStart(2,'0')).join('')
}
function refreshGlyph(){
 const el=$('.inner:has(.inkNote)');if(!el)return;
 const t=state.energy/state.capacity,v=k=>d[regionKey(k)];
 const ink=v('inkTint')?mixHex(v('inkLow'),v('inkHigh'),t):v('inkColor');
 const shine=v('glowMode')===1?ink:v('glowTint')?mixHex(v('shineLow'),v('shineHigh'),t):v('glowColor');
 const visible=inkState().startsWith('生效');
 for(const [key,value] of Object.entries({'--ink':ink,'--glow':v('glowMode')?shine:'transparent','--op':visible?Math.max(v('dynamic')?.15:0,v('opacity')/100*(v('dynamic')?t:1)):.12,'--amount':v('intensity')/190*(v('glowAlpha')?t:1)+'rem'}))el.style.setProperty(key,value)
}
function inkView(){
 const r=inkRegions[state.region],k=name=>regionKey(name,r),belly=r.id==='belly',item=r.designs[selectedInk(r)];
 const banner=`<div class="sectionHead">${regionArt(r,selectedInk(r),'inkMark')}<h2>${r.name}</h2>${smallTabs(['纹身图案','颜色与发光','动态变化'],state.sub)}</div>`;
 const all=inkRegions.filter(x=>x.legacy).every(x=>d[regionKey('ink',x)]);
 let view='';
 if(state.sub===0)view=regionBar()+`<div class="inkCurrent${d[k('ink')]?'':' sampleOnly'}">${regionArt(r,selectedInk(r),'largeInk')}<div>
 ${toggle(k('ink'))}${r.designs.length>1?selector(k('inkDesign'),true):b('list:'+k('inkDesign'),item.name,'metal singleMark','data-control="'+k('inkDesign')+'"')}
 <small>${belly&&d.byLevel?'等级联动 · '+item.name:belly?'固定图案 · '+r.designs.length+' 款':r.name+' · 原版图案'}</small></div></div>`+
 (belly?twin('byLevel','transformOnly'):toggle('transformOnly'))+
 `<div class="inkPack"><span>原版套组　身体 · 面部 · 双手 · 双脚</span>${btn('legacySet',all?'关闭原版套组':'启用原版套组')}</div>`;
 else if(state.sub===1)view=group(...['inkColor','opacity','glowMode','glowColor','intensity'].map(k));
 else view=twin(k('inkTint'),k('dynamic'))+twin(k('glowTint'),k('glowAlpha'))+rowHead('能量色阶')+
 ['High','Low'].map((key,i)=>`<div class="tonePair"><i style="background:${d[k('ink'+key)]}"></i><i style="background:${d[k('shine'+key)]}"></i>${b('tone:'+key,i?'设置当前颜色为最小':'设置当前颜色为最大','metal',d[k('ink')]?'':'disabled')}</div>`).join('')+
 selector('slot')+b('form',state.form?'切换至人类形态':'切换至魅魔形态','metal');
 return banner+view+`<div class="inkNote">${T('纹身状态')}<span>${T(inkState())}</span>${btn('repaint','强制刷新纹身')}</div>`
}
