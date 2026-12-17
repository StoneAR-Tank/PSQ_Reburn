const session=require('./browser.cjs'),fs=require('node:fs'),assert=require('node:assert/strict');
const page=process.env.FILE||'../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html';
session(page,async({js,c,errors,requests,delay})=>{
 const report=await js(String.raw`(()=>{
 const passes=[],ok=(a,msg)=>{if(!a)throw Error(msg);passes.push(msg)};
 const find=a=>document.querySelector((state.modal?'#layer ':'')+'[data-do="'+a+'"]');
 const press=a=>{const el=find(a);if(!el||el.disabled||el.closest('[inert]')||!el.offsetWidth)throw Error('Not actionable: '+a);el.click()};
 const wheel=(name,direction)=>{const el=$('[data-wheel="'+name+'"]');if(!el)throw Error('No wheel '+name);el.dispatchEvent(new WheelEvent('wheel',{deltaY:120*direction,bubbles:true,cancelable:true}))};
 const tab=n=>press('tab:'+n);
 const item=(name,i)=>{press('list:'+name);press('pick:'+name+':'+i)};
 const restart=()=>{tab(4);press('settings:6');press('restart');press('confirm')};
 d.motion=false;
 ok(state.tab===0&&find('spells').querySelector('img').dataset.art==='psqGrowthArt7'&&find('soul').querySelector('img').dataset.art==='psqGrowthArt6','Original book and dragon activators on home');
 press('spells');let seen=new Set();
 for(let i=0;i<4;i++){
  press('school:'+i);for(let b of $$('.artNode',layer)){seen.add(b.dataset.do);press(b.dataset.do);if(!find('learn:'+state.spell))throw Error('missing spell detail')}
 }
 ok(seen.size===34,'34 usable spell details across four schools');
 press('school:0');press('spell:11');ok(find('learn:11').disabled,'Skill lock');
 press('spell:1');press('learn:1');ok(find('learn:1').disabled&&state.energy===6580,'Energy deducted once on learning');press('back');
 press('upgrade:0');press('confirm');ok(state.plus[0]===40&&state.energy===5580,'Growth icon activation');
 press('soul');press('soulQty:plus');press('confirm');ok(state.souls===3&&state.xp===515346&&state.energy===8417,'Dragon quantity, 1000 XP each, energy capped');
 press('soul');press('soulQty:all');press('confirm');press('soul');ok(state.souls===0&&state.modal.amount===0&&find('confirm').disabled,'No dragon souls left');press('back');
 press('unlocks');press('back');press('skills');ok($$('.reading',layer).length===18,'All 18 skill gains');press('back');
 press('traits:0');for(let n=0;n<3;n++){press('traits:'+n);ok($$('.reading',layer).length===traitCount(n),'Trait filter '+n)}press('back');
 tab(1);
 const visited=new Set(),count=[];
 for(let g of [0,1,2,4]){
  press('part:'+[1,4,2,5,7][g]);const id=wlKeys[g];
  count[g]=catalog.bundles[g].length;
  ok(options[id].items.length===outfits.length+count[g]&&$$('[data-options="'+id+'"] .item').length===options[id].items.length&&!$('[data-do^="list:wl"]',pane),'Unified regular and complete WeiLong choices '+id);
  for(let j=0;j<count[g];j++){
   press('pick:'+id+':'+(outfits.length+j));
   let ids=wornSet(g);if(ids.toSorted().join()!==catalog.bundles[g][j][1].toSorted().join())throw Error('Weilong mismatch '+g+'/'+j);
   ids.forEach(id=>visited.add(id));
  }
  press('inc:'+id);ok(d[id]===0&&!wornSet(g).length,'Wrap to off '+id);
  press('dec:'+id);ok(d[id]===outfits.length+count[g]-1,'Wrap to last bundle '+id);
  item(id,1);ok(!wornSet(g).length,'Regular option clears previous bundle '+id);
 }
 ok(Object.keys(options).filter(k=>/^wl\d+$/.test(k)).sort().join()==='wl42,wl43,wl44','No non-head subpart controls');
 press('part:5');press('sub:1');press('bundleList:3');count[3]=$$('[data-do^="bundle:3:"]',layer).length;
 press('back');
 for(let i=0;i<15;i++){
  const list=catalog.bundles[3][i][1];if(list.includes(hornIds[0])||list.includes(hornIds[1])||list.includes(hornIds[2]))continue;
  press('bundleList:3');press('bundle:3:'+i);const ids=wornSet(3);
  if(ids.toSorted().join()!==list.toSorted().join())throw Error('headwear '+i);
  ids.forEach(id=>visited.add(id));
 }
 item('wl42',1);item('wl43',3);item('wl44',5);
 const head=()=>[d.wl42,d.wl43,d.wl44].join();
 ok(head()==='1,3,5'&&wornSet(3).length===3,'Crown + earrings + veil');
 press('sub:0');
 for(let i=0;i<3;i++){press('pick:horn:'+(hornBase+i));visited.add(wlId(48));ok(wlId(48)===hornIds[i]&&head()==='1,3,5','Independent demon horn '+i)}
 press('sub:1');wheel('wl43',-1);
 ok(head()==='1,2,5'&&wlId(48)===hornIds[2],'Changing earrings leaves veil, crown, horn alone');
 press('clearWL:3');ok(head()==='0,0,0'&&wlId(48)===hornIds[2],'Clearing headwear preserves horn');
 press('undo');ok(head()==='1,2,5'&&wlId(48)===hornIds[2],'Atomic outfit undo');
 ok(count.join()==='12,10,7,12,3'&&visited.size===80,'44 bundles + 3 dragon horns, all 80 WeiLong pieces reached');
 const offset=options.wl43.items.length-19;
 for(let v=1;v<=8;v++)item('blindfold',v);
 for(let v=offset;v<offset+19;v++){item('wl43',v);if(wlId(43)||headCount()!==4||d.blindfold!==8||wlId(48)!==hornIds[2])throw Error('Cosplay slot collision')}
 ok(cosplayEar()&&d.wl42===1&&d.wl44===5,'8 blindfolds and 19 earrings, only ear slot replaced');
 press('bundleList:3');press('bundle:3:0');ok(!cosplayEar()&&d.blindfold===8,'WeiLong preset preserves Cosplay blindfold');
 press('clearWL:3');ok(!headCount()&&wlId(48)===hornIds[2],'Clear headwear preserves demon horn');
 press('undo');ok(d.blindfold===8,'Headwear undo restores blindfold');
 press('part:1');item('torso',outfits.length+6);
 ok(wlId(57)===0x87c,'Outfit with a private body');
 item('torso',outfits.length);ok(wlId(57)===0x8dc&&wlId(32)===0x8d8&&!wornSet(0).includes(0x87c),'Whole body preset replaces both shared and primary slots');
 press('undo');ok(wlId(57)===0x87c&&!wlId(32),'Conflict undo restores previous pieces');
 ok(!JSON.stringify(options).toLowerCase().includes('shattered'),'Pre-transform test outfit excluded');
 press('part:6');press('list:wings');ok($$('.item',layer).length===92,'All static + dynamic wing choices');press('back');
 const wingOptions=[];
 for(let p=0;p<=9;p++){
  press('wingPage:'+p);
  for(const b of $$('[data-options=wings] .item'))wingOptions.push(+b.dataset.entry);
 }
 ok(wingOptions.length===92&&wingOptions.every((i,k)=>i===k),'Every static and AWU wing appears once across 10 pages');
 press('pick:wings:91');ok(d.wings===91&&state.wingPage===9,'Last dynamic wing selected');
 wheel('wings',1);ok(!d.wings&&state.wingPage===0,'Wing wrap back to static');
 press('side:3');
 press('legacySet');ok(inkRegions.every(r=>d[regionKey('ink',r)])&&inkState()==='生效中 · 身体槽 0','Legacy set alongside custom abdomen');
 for(const i of [1,2,3,4]){
  press('region:'+i);const key=k=>regionKey(k);press('list:'+key('inkDesign'));press('back');
  press('sub:1');press('color:'+key('inkColor')+':'+i);item(key('glowMode'),1);
  ok(d[key('inkColor')]===auras[i]&&find('custom:'+key('glowColor')).disabled&&d.inkColor==='#e82e66','Independent ink and glow '+i);
  press('sub:0')
 }
 press('sub:1');press('resetPage');press('confirm');
 ok(d.feet_inkColor===init.inkColor&&d.face_inkColor===auras[2],'Color reset isolated to feet');
 press('undo');ok(d.feet_inkColor===auras[4],'Undo restores foot settings');
 press('sub:0');d.preset=3;ok(inkState().includes('UBE'),'UBE does not show original as active');d.preset=1;
 press('toggle:feet_ink');ok(d.hands_ink&&!d.feet_ink,'Feet independent from hands');press('undo');
 press('legacySet');ok(d.ink&&!d.body_ink&&d.face_inkColor===auras[2],'Legacy off preserves abdominal design and face color');
 press('region:0');item('inkDesign',17);ok(asMark()===17&&options.inkDesign.items.length===18,'18 standalone designs end with the level 10 seal');item('inkDesign',0);press('toggle:byLevel');ok(asMark()===16&&find('list:inkDesign').disabled,'Evolving tattoo uses actual demo rank');
 press('sub:1');item('glowMode',1);ok(find('custom:glowColor').disabled&&!find('number:intensity').disabled,'Original glow disables custom color only');
 press('sub:2');press('tone:Low');press('optionHelp');press('back');
 restart();tab(2);
 ok(!('skill' in options)&&!('attribute' in options)&&!!$('.rules')&&!$('.kettle .progress'),'Read-only skill and attribute rules, no generic energy bar');
 ok([4,5,7,8,9,10].map(ruleAmounts).join()==='0,10,10,10,20,30'&&ruleText(7)!==ruleText(8),'Fixed attribute brackets');
 for(let n=0;n<4;n++){press('drain:'+n);ok(!!$('.cauldron')&&$('#remainder').textContent==='31 / 50'&&available()===10,'Crucible and vial on section '+n)}
 press('claim');ok(state.stock[SMALL]===22&&state.reserve===3100&&find('claim').disabled,'Claim 10 bottles and carry 31');
 press('craftQty:all');press('brew');
 ok(state.stock[SMALL]===2&&state.stock[MID]===4&&find('brew').disabled,'10 small to 1 medium, all batches, insufficient ingredients disabled');
 find('brew').click();press('recipe:1');press('craftQty:all');press('brew');
 ok(state.stock[MID]===0&&state.stock[LARGE]===2&&state.stock[SMALL]===2,'2 medium to 1 large, no double spend');
 press('simulate');ok(state.reserve===5430&&available()===1&&$('#remainder').textContent==='4.3 / 50'&&state.energy===7580,'23.30 credited, bottle boundary 4.30');
 press('toggle:autoBottle');ok(state.stock[SMALL]===3&&state.reserve===430&&find('toggle:divert').disabled&&find('toggle:divert').ariaChecked==='false','Auto-claim above threshold; manual gate visibly off');
 press('toggle:autoBottle');ok(d.divert&&find('toggle:divert').ariaChecked==='true','Preserve previously chosen accumulation');
 press('toggle:divert');press('simulate');ok(state.reserve===430&&state.energy===7603.3,'Recovery priority');
 state.energy=state.capacity-1;press('simulate');ok(state.reserve===2660&&state.energy===state.capacity,'Overflow only, no loss');
 state.energy=state.capacity*.90;press('toggle:autoBottle');ok(!automatic(),'Threshold is strict greater than');
 press('drain:0');wheel('drain',-1);ok(d.drain===125&&$('#eff').textContent==='2.91 ×','Efficiency reacts to quarter-step multiplier');
 press('readRules');press('back');press('rateInfo');press('back');
 press('drain:3');let pairs=0;
 for(let g=0;g<2;g++){press('mix:'+g);for(let j=0;j<8;j++){
  press('recipe:'+j);const {input,output}=recipeAt(g,j),a=state.stock[input],b=state.stock[output];
  if(!a){if(!find('brew').disabled)throw Error('zero inventory');state.stock[input]=1;paint(true)}
  press('brew');if(state.stock[input]!==Math.max(a,1)-1||state.stock[output]!==b+1)throw Error('bad potion '+g+'/'+j);pairs++
 }}
 ok(pairs===16,'All 16 reversible same-tier conversions');
 tab(3);item('mark0',17);press('list:eyes0');
 const search=$('#quickSearch');search.value=catalog.eyeIds[68];search.dispatchEvent(new Event('input',{bubbles:true}));
 ok(!find('pick:eyes0:69').hidden&&find('pick:eyes0:4').hidden,'Search eye material by original ID');press('pick:eyes0:69');
 press('thrall:1');item('eyes1',5);press('list:mark1');ok($$('.item',layer).length===18&&!layer.textContent.includes('进化淫纹'),'18 fixed marks, no evolving option');press('pick:mark1:2');
 press('thrall:0');press('recall');press('refreshMembers');ok(d.mark0===17&&d.eyes0===69&&d.eyes1===5&&d.mark1===2&&state.near.includes(0),'Independent member choices after recall');
 item('eyes0',0);ok(!d.eyes0&&d.eyes1===5,'Restore one member original eye material');
 press('release');press('back');ok(state.members.length===3,'Release cancelled');
 for(let i=0;i<3;i++){press('release');press('confirm')}ok(state.members.length===0&&!!find('rosterReset'),'Release members, safe empty state');press('rosterReset');
 tab(4);for(let i=0;i<7;i++){press('settings:'+i);if(find('list:lang')||pane.textContent.includes('界面语言'))throw Error('language exposed');press('optionHelp');press('back')}
 ok(!('lang' in options)&&!('lang' in d),'No in-panel language control');
 press('settings:0');press('sample:90');item('hud',0);ok($('.sampleHud').hidden&&find('number:hudX').disabled,'Energy bar switch gate');
 press('settings:2');press('toggle:onHit');ok(!find('number:onHitHP').disabled,'Enabled encounter conditions');
 press('settingPage:1');press('toggle:autoFlight');ok(find('number:flightLv').disabled,'Flight level follows automatic unlock');
 press('settingPage:2');press('toggle:fullCharge');ok(find('number:charge').disabled,'Full charge disables numeric charge');
 press('settings:3');
 const key=k=>document.dispatchEvent(new KeyboardEvent('keydown',{key:k,bubbles:true,cancelable:true}));
 press('bind:0');key('P');press('bind:1');key('P');ok(d.key0==='P'&&d.key1===''&&state.modal.type==='bind','Hotkey conflicts block duplicate assignment');
 key('Escape');press('bind:0');key('Delete');ok(!d.key0&&!state.modal,'Hotkey cancellation and unbind');
 restart();ok(state.stock[SMALL]===12&&state.souls===5&&state.members.length===3&&state.reserve===53100&&!state.modal,'Full demo reset');
 return {passes,weiLongPieces:visited.size,weiLongPresets:count,potions:pairs+2,spells:seen.size};
 })()`);
 const dests=await js('Object.keys(destinations)');
 for(const key of dests){
  const worked=await js(`new Promise(resolve=>{
   addEventListener('hashchange',()=>resolve(Object.entries(destinations['${key}']).every(([k,v])=>state[k]===v)&&!state.modal&&!pane.inert),{once:true});
   location.hash='${key}'
  })`);
  assert.ok(worked,key);
 }
 report.passes.push('All '+dests.length+' local panel shortcuts');
 console.log(report.passes.length,report.passes.at(-1));assert.deepEqual(errors,[]);assert.deepEqual(requests,[]);
 fs.writeFileSync('proof/parity.json',JSON.stringify(report,null,2));
},1440,810).catch(e=>{console.error(e);process.exitCode=1})
