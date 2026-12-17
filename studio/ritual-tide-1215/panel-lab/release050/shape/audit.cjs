const session=require("../../qa/session.cjs"),assert=require("node:assert/strict"),fs=require("node:fs");
const views=JSON.parse(fs.readFileSync("../../../ink-lab/locale/views-sc.json","utf8"));
const fixed=process.argv[2]=="fixed";
session("movie.html",async({c,js,size,snap,delay})=>{
 await js("playVariant('preview-sc-2.swf')");
 const api=(...args)=>js("api(..."+JSON.stringify(args)+")");
 for(let j=0;j<100;j++){await delay(100);try{if(await api("probe")==="ready|function")break}catch{}}
 const move=async(x,y)=>{await c('Input.dispatchMouseEvent',{type:'mouseMoved',x,y});await delay(80)};
 const souls=['option',150,260,75,36,78,'−','','range',241,255,596,46,83,'吸收数量','16|1|1|16|1','option',853,260,75,36,79,'+','','option',945,260,185,36,80,'全部',''];
 views.souls=[0,souls,-1,Array(4).fill('|')];
 views.numeric=[0,['range',151,252,766,42,41,'透明度','50|0.5|0|100|1|0.5'],-1,['|']];
 for(let [name,x,y,width,height] of [['TRX',733,350,504,230],['picker',728,201,516,211],['souls',135,245,1005,70],['audio',477,285,760,82],['numeric',140,244,790,66]]){
 let [pg,o,f,r]=views[name],ranges=[];
 for(let i=0;i<o.length;i+=8)if(o[i]=='range'){
   let a=o[i+7].split('|'),v=[1,0,.5][ranges.length];
   a[0]=String(+a[2]+v*(a[3]-a[2]));a[1]=String(v);o[i+7]=a.join('|');ranges.push(o.slice(i,i+8));
 }
 assert(ranges.length);
 await move(50,90);await api('paint',o,pg,16/9,-1,r);await delay(430);
 if(name=='picker'){y-=39;height+=39}
 let shot=await c('Page.captureScreenshot',{format:'png',clip:{x,y,width,height,scale:1.25}});
 fs.writeFileSync((fixed?'final-':'before-')+name+'.png',Buffer.from(shot.data,'base64'));
 if(!fixed)continue;
 for(let [,left,top,w,h,id] of ranges){
   let inset=name=='TRX'?18:name=='audio'?18:26;
   let y=Math.round(top+h*.62);
   if(name=='TRX'){await move(left+180,y);await api('zero');await api('wheelTick',1,1);let t=await api('pointer');console.log('wheel',t);assert.equal(+t.split('|')[0],id);assert.equal(+t.split('|')[4],-1);await api('zero')}
   for(let end of [0,1]){
     let x=left+(end?w-inset:inset);
     await move(left+w/2,y);
     await c('Input.dispatchMouseEvent',{type:'mousePressed',x:left+w/2,y,button:'left',clickCount:1});
     await c('Input.dispatchMouseEvent',{type:'mouseMoved',x,y,buttons:1,button:'left'});await delay(65);
     await c('Input.dispatchMouseEvent',{type:'mouseReleased',x,y,button:'left',clickCount:1});await delay(80);
     let st=await api('pointer'),key=await api('next');
     console.log(name,id,key,st.split('|')[3]);assert.equal(+key,id);assert(Math.abs(+st.split('|')[3]-end)<.001);
   }
 }
 }
},1280,720).catch(e=>{console.error(e);process.exitCode=1})
