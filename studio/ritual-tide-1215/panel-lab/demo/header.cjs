const session=require('./browser.cjs'),fs=require('node:fs');
session('trial/PSQ-Scarlet-Sigil.html',async({js,c,snap,size,delay})=>{
 for(const n of [5,7,10]){
  await js("document.querySelector('.panelCrest').style.setProperty('--pattern','url('+art.rank"+n+"+')')");
  await delay(240);
  const clip={x:0,y:0,width:410,height:120,scale:1.5};
  fs.writeFileSync('proof/crest'+n+'.png',Buffer.from((await c('Page.captureScreenshot',{format:'png',clip})).data,'base64'))
 }
},1920,1080).catch(e=>{console.error(e);process.exitCode=1})
