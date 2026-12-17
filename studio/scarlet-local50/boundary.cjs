const fs=require('node:fs'),session=require('./browser.cjs'),assert=require('node:assert/strict'),page=process.env.FILE||'../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html';
session(page,async({c,js,delay,requests,errors})=>{
 const result=await js(String.raw`(async()=>{
 const tests=[],check=(v,label)=>{if(!v)throw Error(label);tests.push(label)};
 const A=()=>document.querySelector('[data-track="sizeA"]'),B=()=>document.querySelector('[data-track="sizeB"]');
 function wheel(el,deltaY,extend={}){return !el.dispatchEvent(new WheelEvent('wheel',{deltaY,bubbles:true,cancelable:true,...extend}))}
 const press=act=>document.querySelector('[data-do="'+act+'"]').click();
 const wait=ms=>new Promise(r=>setTimeout(r,ms));
 press('tab:1');for(let i=0;i<50;i++){wheel(A(),-120);wheel(A(),120)}
 check(d.sizeA===125&&statsInput.edits===100,'50 rapid direction reversals');
 await wait(155);check(!pending.size&&statsInput.commits===0,'Zero net delta / skip redundant write');
 for(let i=0;i<25;i++)wheel(B(),-120,{ctrlKey:true});
 check(d.sizeB===300&&d.sizeA===125,'Independent upper bound');
 for(let i=0;i<80;i++)wheel(B(),120);
 check(d.sizeB===25&&$('.inner').scrollTop===0&&state.sub===0,'Lower bound, stationary panel');
 wheel(A(),-3,{deltaMode:1});check(d.sizeA===130,'Line mode');
 wheel(A(),120,{shiftKey:true});check(d.sizeA===129,'Fine direction reverse');
 press('number:sizeA');check(pending.size===0&&saved.sizeB===25&&saved.sizeA===129,'Flush on editor open');
 wheel(A(),-120);check(d.sizeA===129&&document.activeElement.id==='edit','Modal isolates parent wheel / focus');
 press('back');check(state.modal===null,'Dismiss editor');
 const before=statsInput.commits;
 wheel(A(),120);wheel(B(),-120);await wait(160);check(statsInput.commits===before+2&&saved.sizeA===124&&saved.sizeB===30,'Two controls / two transactions');
 press('resetPage');press('confirm');check(d.sizeA===100&&d.sizeB===100,'Restore page');
 press('undo');check(d.sizeA===124&&d.sizeB===30,'Undo composite reset');
 press('tab:4');press('settings:4');press('list:sens');press('pick:sens:2');press('toggle:reverse');press('tab:1');
 wheel(A(),120);check(d.sizeA===134,'Custom wheel step and direction');
 wheel(A(),-120);press('close');check(saved.sizeA===124&&pending.size===0&&state.closed,'Flush on close');press('open');
 for(let i=0;i<7;i++){press('tab:4');press('settings:'+i);check(!document.querySelector('[data-control=lang]')&&!('lang' in options)&&document.documentElement.lang===locales[installedLocale],'Installer locale locked on page '+i)}
 press('tab:1');check(A().ariaValueNow==='1.24','TRX after preference pages')
 press('tab:4');press('settings:6');press('restart');press('confirm');
 press('tab:1');press('side:3');press('sub:1');press('color:inkColor:3');check(getComputedStyle($('.inkGlyph')).getPropertyValue('--ink')==='#a51337','Live ink color');
 press('sub:2');press('form');check(getComputedStyle($('.inkGlyph')).opacity==='0.12','Transform-only status');
 press('part:3');press('toggle:scaleA');wheel(A(),-120);check(A().ariaDisabled==='true'&&d.sizeA===125,'Visual and input gates agree');
 press('toggle:scaleA');
 let frames=[];
 for(let i=0;i<80;i++){let t=performance.now();wheel(A(),i%2?120:-120);A().getBoundingClientRect();frames.push(performance.now()-t)}
 frames.sort((a,b)=>a-b);
 return {tests,milliseconds:{median:frames[40],p95:frames[75]},missing:[...missing]};
 })()`);
 console.log(result);assert.equal(errors.length,0);assert.equal(requests.length,0);
 fs.writeFileSync('proof/boundary.json',JSON.stringify(result,null,2));
},1440,810).catch(e=>{console.error(e);process.exitCode=1})
