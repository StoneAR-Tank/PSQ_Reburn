const session=require("../../qa/session.cjs"),assert=require("node:assert/strict"),fs=require("node:fs");
const views=JSON.parse(fs.readFileSync("../../../ink-lab/locale/views-sc.json","utf8"));
session("movie.html",async({c,js,size,snap,delay})=>{
 await js("playVariant('preview-sc-2.swf')");
 const api=(...args)=>js("api(..."+JSON.stringify(args)+")");
 for(let j=0;j<100;j++){await delay(100);try{if(await api("probe")==="ready|function")break}catch{}}
 let [pg,ops,focus,roles]=views.chest;
 ops[29*8+6]="shape"; ops[30*8+6]="身体形态";
 let rows=['tab',744,226,239,34,182,'比例','active','tab',989,226,239,34,183,'原有配件',''];
 let data=[[110,1,600],[100,50,200],[200,1,400]];
 data.forEach(([v,l,h],i)=>rows.push('range',744,279+i*63,484,46,41+i*3,['身高','胸部缩放','臀部比例'][i]+' (%)',[v,(v-l)/(h-l),l,h,1,(100-l)/(h-l)].join('|')));
 ops.splice(256,8,...rows);roles.splice(32,1,'sgSubOn|','sgSub|','|','|','|');
 await api("paint",ops,pg,16/9,-1,roles);await delay(750);
 await snap("body.png");
 const crop=async name=>{
   let shot=await c('Page.captureScreenshot',{format:'png',clip:{x:730,y:219,width:516,height:252,scale:1.5}});
   fs.writeFileSync(name,Buffer.from(shot.data,'base64'));
 };
 await crop("rails.png");
 const move=async(x,y)=>{await c('Input.dispatchMouseEvent',{type:'mouseMoved',x,y});await delay(90)};
 for(let i=0;i<3;i++){
 await move(885,302+i*63);await api("wheelTick",1,1);
 let st=await api("pointer"),key=await api("next");console.log(st,key);
 assert.equal(+key,41+i*3);
 let [v,l,h]=data[i];assert.equal(Math.round(l+(h-l)*Number(st.split('|')[3])),v+1);
 }
 await move(640,500);
 for(let i=0;i<3;i++){
   let [v,l,h]=data[i],f=[0,1,.5][i];
   ops[34*8+7+i*8]=[Math.round(l+f*(h-l)),f,l,h,1,(100-l)/(h-l)].join('|');
 }
 await api("paint",ops,pg,16/9,-1,roles);await delay(500);
 await crop("bounds.png");
 for(let i=0;i<2;i++){
   let x=770+432*i,y=312+i*63;
   await move(x,y);
   for(const type of ['mousePressed','mouseReleased']){await c('Input.dispatchMouseEvent',{type,x,y,button:'left',clickCount:1});await delay(100)}
   let state=await api('pointer');console.log(state);
   assert(Math.abs(+state.split('|')[3]-i)<0.001);
 }
 await api("paint",['range',241,255,596,46,41,'吸收数量','1|0|1|1|1'],pg,16/9,-1,['|']);await delay(300);
 const txt=await api("qaLabels");console.log(txt.slice(-100));assert(!/NaN|Infinity/.test(txt));assert(txt.includes('吸收数量'));
},1280,720).catch(e=>{console.error(e);process.exitCode=1})
