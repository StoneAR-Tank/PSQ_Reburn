const session=require('./session.cjs');
const fs=require('node:fs');
const views=require('./views.json'),targets=require('./targets.json');
const sizes=(process.argv[3]||'1920x1080').split(','),names=process.argv[2]&&process.argv[2]!=='all'?process.argv[2].split(','):Object.keys(views);
let [w,h]=sizes[0].split('x').map(Number);
session('qa/movie.html',async({c,js,size,snap,delay})=>{
 let ready;
 for(let i=0;i<100&&!ready;i++){await delay(120);try{ready=await js('window.api?.("probe")')}catch{}}
 if(ready!=="ready|function")throw Error("Cannot render "+ready+' '+await js('window.movieError'));
 const api=(...a)=>js('api(...'+JSON.stringify(a)+')');
 const mouse=(type,x,y,v={})=>c('Input.dispatchMouseEvent',{type,x:w*.5+(x-640)*Math.min(w/1280,h/720),y:h*.5+(y-360)*Math.min(w/1280,h/720),...v});
 for(let dim of sizes){
  [w,h]=dim.split('x').map(Number);await size(w,h);await delay(250);
  for(let n of names){
   const [pg,ops,f,roles]=views[n];
   await mouse('mouseMoved',1,1);
   const report=await api('paint',ops,pg,w/h,f,roles);
   await delay(520);
   const dest='qa/'+n+(dim==='1920x1080'?'':'-'+dim)+'.png';
   await snap(dest,process.env.HIRES?1:1280/w);
   console.log(n,dim,report);
   if(n==='TRX'&&!process.env.NO_INPUT){
     const [x,y,tw,th]=targets[n][260];
     const X=x+tw*.7,Y=y+th*.6;
     await mouse('mouseMoved',X,Y);await delay(190);
     await api('zero');
     console.log("hover",await api("pointer"));
     for(const dy of [-120,120,120]){
       await mouse('mouseWheel',X,Y,{deltaX:0,deltaY:dy});await delay(115);
     }
     console.log("wheel",await api("pointer"));
     await mouse('mousePressed',X,Y,{button:'left',buttons:1,clickCount:1});
     await delay(120);
     await mouse('mouseMoved',X+26,Y,{button:'left',buttons:1});
     await delay(100);
     await mouse('mouseReleased',X+26,Y,{button:'left',buttons:0,clickCount:1});
     await delay(120);
     console.log("drag",await api("pointer"),await api('next'));
     await snap('qa/drag-'+dim+'.png',1280/w);
   }
  }
 }
},w,h).catch(e=>{console.error(e);process.exitCode=1});
