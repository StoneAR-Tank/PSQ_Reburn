const session=require('./session.cjs'),fs=require('node:fs');
const views=require('./views.json'),targets=require('./targets.json');
const sizes=(process.argv[3]||'1920x1080').split(','),names=process.argv[2]&&process.argv[2]!=='all'?process.argv[2].split(','):Object.keys(views);
let [w,h]=sizes[0].split('x').map(Number);
session('qa/movie.html',async({c,js,size,snap,delay})=>{
 let ready;
 for(let i=0;i<100&&!ready;i++){await delay(120);try{ready=await js('window.api?.("probe")')}catch{}}
 if(ready!=="ready|function")throw Error("Cannot render "+ready);
 const api=(...a)=>js('api(...'+JSON.stringify(a)+')');
 const mouse=(type,x,y,v={})=>c('Input.dispatchMouseEvent',{type,x:w*.5+(x-640)*Math.min(w/1280,h/720),y:h*.5+(y-360)*Math.min(w/1280,h/720),...v});
 const rows=[],bad=[];
 for(let dim of sizes){
  [w,h]=dim.split('x').map(Number);await size(w,h);await delay(200);
  for(let n of names){
   const [pg,ops,f,roles]=views[n];
   await mouse('mouseMoved',1,1);
   const report=await api('paint',ops,pg,w/h,f,roles);
   await delay(460);
   if(n==='TRX'){
     const [x,y,tw,th]=targets[n][260],X=x+tw*.45,Y=y+th*.61;
     await mouse('mouseMoved',X,Y);await delay(130);
     const res=await js('(()=>{api("zero");const arr=[[0,.5],[0,.5],[1,.5],[2,1],[2,1],[2,1],[2,-1],[2,-1],[1,-1]];return arr.map(([m,d])=>Number(api("wheelTick",m,d)))})()');
     if(res.join(',')!=='0,-1,-2,-2,-3,-3,-3,-2,-1'){console.log('wheel mismatch',res);bad.push({dim,n,wheel:res});}
     else console.log('wheel modes OK',dim);
     await api("zero");
   }
   if(n==='head'||n==='ink'||n==='ui'){
     const id=n==='ui'?285:11;
     const [x,y,tw,th]=targets[n][id];
     for(let step of [-1,1,0]){
       const X=step===1?x+tw-13:step===-1?x+(n==='ink'?0:tw*.25)+13:x+tw*.6,Y=y+th*.5;
       await mouse('mouseMoved',X,Y);await delay(45);
       await mouse('mousePressed',X,Y,{button:'left',buttons:1,clickCount:1});
       await mouse('mouseReleased',X,Y,{button:'left',buttons:0,clickCount:1});await delay(130);
       let got=Number(await api('next')),side=Number((await api("pointer")).split('|').at(-1));
       if(got!==id||side!==step){bad.push({n,id,got,step,side});console.log("arrow error",n,id,got,step,side)}
       rows.push({dim,n,id,got,step,side});
     }
   }
   for(const [k,t] of Object.entries(targets[n])){
     const id=Number(k),[x,y,tw,th,label]=t;
     const X=x+tw*.58,Y=y+th*((id===260||id===261)?.64:.50);
     await mouse('mouseMoved',X,Y);
     await delay(16);
     await mouse('mousePressed',X,Y,{button:'left',buttons:1,clickCount:1});
     await mouse('mouseReleased',X,Y,{button:'left',buttons:0,clickCount:1});
     await delay(42);
     let got=Number(await api('next'));
     if(got===-1){await delay(100);got=Number(await api('next'))}
     const row={dim,n,id,label,got,pointer:await api('pointer')};
     rows.push(row);
     if(got!==id){bad.push(row);console.log('check',n,id,label,got,row.pointer)}
     const repeat=Number(await api('next'));if(repeat>=0){bad.push({...row,repeat});console.log('twice',row,repeat)}
   }
  }
 }
 const sum={checked:rows.length,failures:bad.length,sizes,names};
 console.log(sum);fs.writeFileSync('qa/hit-tests-'+sizes[0]+'.json',JSON.stringify({sum,bad,rows},null,2));
 if(bad.length)process.exitCode=1;
},w,h).catch(e=>{console.error(e);process.exitCode=1});
