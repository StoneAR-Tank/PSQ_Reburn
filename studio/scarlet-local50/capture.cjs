const fs=require('node:fs'),session=require('./browser.cjs'),dir=process.argv.includes('--trial')?'trial/':'../../outputs/PSQ-Scarlet-Sigil-UI/',page=dir+'PSQ-Scarlet-Sigil.html';
const scenes={
 Growth:'tab:0',Spells:'tab:0,spells',TRX:'tab:1,part:3',
 WeiLong:'tab:1,part:1,pick:torso:9',
 Horns:'tab:1,part:5,pick:horn:11',
 Headwear:'tab:1,part:5,sub:1,bundle:3:0,pick:wl44:1,pick:wl43:8,pick:blindfold:1',
 Tattoos:'tab:1,side:3',BodyInk:'legacySet,region:1',InkGallery:'region:0,list:inkDesign',Drain:'tab:2,drain:0',
 Concentration:'tab:2,drain:3,mix:2',Thralls:'tab:3,pick:eyes0:2',
 Sound:'tab:4,settings:5'
};
session(page,async({js,c,snap,delay})=>{
 const shots={};
 for(const [file,actions] of Object.entries(scenes)){
  await js('if(state.modal)dismiss(false)');
  for(const a of actions.split(','))await js('handle('+JSON.stringify(a)+')');
  await js('Promise.all([...document.images].map(i=>i.decode())).then(()=>true)');
  await delay(540);
  const ext=['TRX','Sound','Tattoos'].includes(file)?'.png':'.webp';
  await snap(dir+file+ext);await snap('proof/final-'+file+'.png',.54);
  shots[file+ext]=require('node:crypto').createHash('sha256').update(fs.readFileSync(dir+file+ext)).digest('hex');
  if(file==='Growth'){
   const clip=await js('(()=>{const {x,width}=document.querySelector(".brand").getBoundingClientRect();return {x:0,y:0,width:x+width+20,height:document.querySelector("#mast").getBoundingClientRect().height,scale:1.5}})()');
   fs.writeFileSync(dir+'Title.png',Buffer.from((await c('Page.captureScreenshot',{format:'png',clip})).data,'base64'))
  }
  if(file==='Drain'){
   for(const value of [0,2500,4999,3100]){
    const clip=await js('(()=>{state.reserve='+value+';updateAlchemy();const {x,y,width,height}=document.querySelector(".dose").getBoundingClientRect();return {x,y,width,height,scale:1}})()');
    await delay(350);
    fs.writeFileSync('proof/tube-'+value+'.png',Buffer.from((await c('Page.captureScreenshot',{format:'png',clip})).data,'base64'))
   }
   await js('state.reserve=53100;updateAlchemy()')
  }
  console.log(file);
 }
 fs.writeFileSync('proof/captures.json',JSON.stringify(shots,null,2))
},1920,1080).catch(e=>{console.error(e);process.exitCode=1})
