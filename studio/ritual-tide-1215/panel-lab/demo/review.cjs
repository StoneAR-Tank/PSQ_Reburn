const session=require('./browser.cjs'),fs=require('node:fs');
const panels={
 home:'tab:0',spell:'tab:0,spells',soul:'tab:0,soul',torso:'tab:1,part:1',wl:'tab:1,part:1,pick:torso:9',
 head:'tab:1,part:5,sub:1,bundle:3:0,pick:wl44:1',horn:'tab:1,part:5,pick:horn:11',wings:'tab:1,part:6',
 trx:'tab:1,part:3',ink:'tab:1,side:3',ink1:'tab:1,side:3,sub:1',ink2:'tab:1,side:3,sub:2',
 drain:'tab:2,drain:0',target:'tab:2,drain:1',feed:'tab:2,drain:2',brew:'tab:2,drain:3,mix:2',juice:'tab:2,drain:3,mix:0',
 roster:'tab:3',seals:'tab:3,list:mark0',eyes:'tab:3,list:eyes0',hud:'tab:4,settings:0',hotkey:'tab:4,settings:3',sound:'tab:4,settings:5'
};
const file=process.env.FILE||'trial/PSQ-Scarlet-Sigil.html';
session(file,async({js,snap,delay})=>{
 let keys=process.argv.slice(2);
 if(!keys.length)keys=Object.keys(panels);
 for(let k of keys){
 const result=await js(`(()=>{if(state.modal)dismiss();for(let a of ${JSON.stringify(panels[k].split(','))})handle(a);return [...document.querySelectorAll('.scroller,.feature,.modalBody,.dialog, .items')].map(x=>x.className.split(' ')[0]+' '+(x.scrollHeight-x.clientHeight)+'/'+(x.scrollWidth-x.clientWidth)).join(' ')})()`);
 console.log(k,result);
 await js('Promise.all([...document.images].map(i=>i.decode())).then(()=>true)');
 await delay(330);await snap('proof/r2-'+k+'.png',Number(process.env.SCALE)||.72);
 }
},Number(process.env.W)||1440,Number(process.env.H)||810).catch(e=>{console.error(e);process.exitCode=1})
