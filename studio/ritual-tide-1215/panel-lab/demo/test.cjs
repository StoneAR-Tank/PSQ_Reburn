// Drives the self-contained HTML file through an isolated headless Chrome session.
const session=require('./browser.cjs'), fs=require('node:fs'),assert=require('node:assert/strict'),page=process.env.FILE||'../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html';
session(page,async({c,js,delay,errors,requests})=>{
 const log=[],record=s=>{console.log(s);log.push(s)};
 const pos=async(sel,p=.5)=>{const r=await js(`(()=>{const e=document.querySelector(${JSON.stringify(sel)});if(!e)throw Error('no '+${JSON.stringify(sel)});const r=e.getBoundingClientRect();return {x:r.left+${p}*r.width,y:r.top+r.height*.5}})()`);return r};
 const m=(type,point,props={})=>c('Input.dispatchMouseEvent',{type,...point,...props});
 const press=(p,button='left')=>m('mousePressed',p,{button,buttons:button==='left'?1:4,clickCount:1});
 const release=(p,button='left')=>m('mouseReleased',p,{button,buttons:0,clickCount:1});
 const click=async(what,button='left',ratio=.5)=>{
 const p=await pos(what.startsWith('[')||what.startsWith('.')||what.startsWith('#')?what:'[data-do="'+what+'"]',ratio);
 await m('mouseMoved',p);await press(p,button);await release(p,button);await delay(25)
 };
 const key=async(key,code,modifiers=0)=>{
 for(const type of ['keyDown','keyUp'])await c('Input.dispatchKeyEvent',{type,key,windowsVirtualKeyCode:code,modifiers})
 };
 const wheel=async(sel,deltaY=-120,modifiers=0,x=0)=>{
 const p=await pos(sel);await m('mouseMoved',p);
 await m('mouseWheel',p,{deltaX:x,deltaY,modifiers});await delay(75)
 };
 const eq=async(expr,val)=>assert.deepEqual(await js(expr),val,expr);
 const A='[data-track="sizeA"]',B='[data-track="sizeB"]';
 await click('tab:1');await eq('[d.sizeA,d.sizeB,state.tab,state.part]',[125,110,1,3]);
 await wheel(A);await eq('[d.sizeA,d.sizeB,statsInput.edits]',[130,110,1]);
 await wheel(A,120,8);await eq('d.sizeA',129);
 await wheel(A,0,8,-120);await eq('d.sizeA',130);
 await wheel(B,-120,2);await eq('d.sizeB',120);
 await eq('visualViewport.scale',1);
 await wheel(A,120);await eq('d.sizeA',125);
 record('Native wheel up/down, Shift Y and Shift X, Ctrl, no page zoom, isolated controls');
 await click(A,'middle');await eq('d.sizeA',100);
 await click('inc:sizeA');await eq('d.sizeA',105);
 await click('dec:sizeA');await eq('d.sizeA',100);
 await click('number:sizeB');await eq('state.modal.type','input');
 await c('Input.insertText',{text:'3.01'});await key('Enter',13);await eq('d.sizeB',120);
 await c('Input.insertText',{text:'1.37'});await key('Enter',13);await eq('d.sizeB',137);
 await click('reset:sizeB');await eq('d.sizeB',100);
 record('Middle click, arrows, out-of-range rejection, precise input and individual reset');
 const left=await pos(A,.01),right=await pos(A,.99);
 await press(left);await m('mouseMoved',{x:right.x+60,y:right.y},{button:'left',buttons:1});await release({x:right.x+60,y:right.y});await eq('d.sizeA',300);
 await wheel(A);await eq('[d.sizeA,document.querySelector(".inner").scrollTop]',[300,0]);
 const pt=await pos(A,.4);await press(pt);await key('Escape',27);await release(pt);await eq('d.sizeA',300);
 await click(A,'left',.6);await eq('d.sizeA',190);
 await key('ArrowRight',39);await eq('d.sizeA',195);await key('Home',36);await eq('d.sizeA',100);
 record('Dragging across boundaries, cancellation, click-to-position, end-stop, keyboard');
 await click('toggle:scaleA');await wheel(A);await eq('[d.sizeA,d.scaleA]',[100,false]);
 await click('toggle:scaleA');await click('sub:1');await eq('[d.human,requires("sizeA")!==""]',[0,true]);
 await wheel('.reel',120);await eq('[d.human,d.trx]',[1,1]);
 await wheel(A);await eq('d.sizeA',105);
 await click('sub:0');await eq('d.sizeA',105);
 await click('list:trx');await click('pick:trx:3');await eq('d.trx',3);
 await click('resetRatio');await click('back');await eq('d.sizeA',105);
 await click('resetRatio');await click('confirm');await eq('[d.sizeA,d.sizeB,d.trx]',[100,100,3]);
 await click('undo');await eq('d.sizeA',105);
 record('Toggle gates, human / transformed choices, shared scale, list, reset / cancel / undo');
 await js('flush()');const n=await js('statsInput.commits');
 await js(`(()=>{let a=document.querySelector('[data-track=sizeA]');for(let i=0;i<10;i++)a.dispatchEvent(new WheelEvent('wheel',{deltaY:-120,bubbles:true,cancelable:true}));return true})()`);
 await delay(210);await eq('[statsInput.commits,saved.sizeA,d.sizeA]',[n+1,155,155]);
 await js(`(()=>{for(let i=0;i<6;i++)document.querySelector('[data-track=sizeB]').dispatchEvent(new WheelEvent('wheel',{deltaY:-10,bubbles:true,cancelable:true}));return true})()`);
 await eq('d.sizeB',105);
 await click('part:1');await eq('[pending.size,saved.sizeB]',[0,105]);
 await wheel('.reel',120);await eq('d.torso',3);await click('pick:torso:2');await eq('d.torso',2);
 record('10 synchronous wheel notches → 1 simulated commit, touchpad deltas, navigation flush, equipment');
 await click('side:3');await click('sub:1');await click('color:inkColor:3');await eq('d.inkColor','#a51337');
 await click('custom:glowColor');await c('Input.insertText',{text:'#ffeaac'});await click('save');await eq('d.glowColor','#ffeaac');
 await click('sub:2');await click('list:slot');await click('pick:slot:1');await eq('inkState()','槽位已满 (0/24)');
 await click('fold');await eq('state.fold',true);await click('part:8');await eq('[state.fold,state.part]',[false,8]);
 await click('tab:0');await click('soul');await click('confirm');await eq('[state.souls,state.xp,state.energy]',[4,514346,8417]);
 await click('spells');await click('learn:1');await eq('[state.learned.includes(1),state.energy]',[true,7417]);await key('Escape',27);
 await click('tab:2');await click('drain:3');await click('brew');await eq('[state.stock[SMALL],state.stock[MID]]',[2,3]);
 await click('tab:3');await click('thrall:1');await click('skills');await key('Escape',27);
 record('Ink swatches, HEX input, diagnosis, fold, growth, spell, alchemy, thrall');
 await click('tab:4');await click('settings:5');await click('audio');await eq('d.audio',false);await click('audio');
 for(let i=0;i<7;i++)await click('cue:'+i);
 await eq('music.ready.then(()=>[Object.keys(music.buf).length,music.ctx.state,music.fault])',[7,'running',null]);
 await eq('cueKeys.every(k=>music.played.includes(k))',true);
 await click('close');await eq('state.closed',true);await click('open');await eq('state.closed',false);
 await key('F1',112);await click('preferences');await eq('state.settings',4);
 await click('settings:6');await click('restart');await click('confirm');await eq('[state.tab,state.part,d.sizeA,undo.length]',[0,3,125,0]);
 record('7 WAVs decoded and routed, mute/unmute, close/reopen, help and restart');
 await eq('Array.from(document.images).every(i=>i.complete&&i.naturalWidth>0)',true);
 assert.deepEqual(errors,[]);assert.deepEqual(requests,[]);
 record('No JS exceptions, no external requests, visible bitmaps loaded');
 fs.writeFileSync('proof/test.json',JSON.stringify({checks:log,audio:await js('Object.fromEntries(Object.entries(music.buf).map(([k,v])=>[k,[v.duration,v.numberOfChannels]]))'),errors,requests},null,2));
},1440,810).catch(e=>{console.error(e);process.exitCode=1})

