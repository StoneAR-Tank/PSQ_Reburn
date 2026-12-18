// Local, QA-only Ruffle harness. No shipped movie contains these callbacks.
const fs=require("node:fs"),assert=require("node:assert/strict"),crypto=require("node:crypto");
const session=require("../../../ritual-tide-1215/panel-lab/qa/session.cjs");
const check=process.env.PSQ_PANEL_CANDIDATE==="1"||process.argv.includes("--candidate")?"-check":"", Q="qa"+check, M="movies"+check;
const hashes=require("./"+M+"/verified.json");
const all=require("./"+Q+"/movies.json");
process.chdir(__dirname);
const hash=p=>crypto.createHash("sha256").update(fs.readFileSync(p)).digest("hex");
const names=["sc","en","ja","tw","ko"];
const titles=["魅魔面板","Succubus Panel","サキュバスパネル","魅魔面板","서큐버스 패널"];
const pick=process.argv.slice(2).find(v=>v!=="--candidate"),cases=all.filter(m=>!pick||pick==="sample"&&m.index===2||pick===m.language+"-"+m.index);
const rows=[];
function record(){
 const views=rows.flatMap(row=>Object.values(row.views));
 const result={movies:rows.length,screens:views.length,fields:views.reduce((n,v)=>n+v.checked,0),
    overflow:views.flatMap(v=>v.overflow).length,ellipses:views.flatMap(v=>v.ellipsis).length,
    clicks:rows.reduce((n,v)=>n+v.clicks,0),wheelTicks:rows.reduce((n,v)=>n+v.wheel,0),
    rails:rows.reduce((n,v)=>n+v.rails,0),heightDrags:rows.reduce((n,v)=>n+v.drags,0),rows};
 fs.writeFileSync(pick?Q+"/smoke-"+pick+".json":M+"/smoke.json",JSON.stringify(result,null,2));
 return result;
}
session(Q+"/movie.html",async({c,js,size,snap,delay})=>{
 assert(cases.length);
 for(const m of cases){
   const {language:l,index:i}=m,w=i===0?2560:m.width,h=i===0?1600:m.height;
   const source=hashes.find(v=>v.sha256===m.sha256);
   assert(source && hash(M+"/"+source.src)===m.sha256);
   const scale=Math.min(w/1280,h/720);
   const idx=names.indexOf(l),file=Q+"/fixtures/views-"+l+".json",views=JSON.parse(fs.readFileSync(file,"utf8"));
   const row={language:l,stage:[m.width,m.height],viewport:[w,h],sha256:m.sha256,fixture:hash(file),views:{},clicks:0,wheel:0,rails:0,drags:0};
   console.log("Start",l,w,h);
   await size(w,h);
   await js("playVariant("+JSON.stringify(m.url)+")");
   const api=(...a)=>js("api(..."+JSON.stringify(a)+")");
   let ready;
   for(let j=0;j<100&&!ready;j++){await delay(120);try{ready=await api("probe")}catch{}}
   assert.equal(ready,"ready|function");
   const meta=(await api("qaLocale")).split("|");
   assert.equal(meta[0],l);assert.equal(+meta[1],idx);assert.equal(meta[2].split("~")[8],titles[idx]);
   assert.equal(+meta[6],m.width/1280);
   assert(meta[3].indexOf("Ctrl")<meta[3].indexOf("Shift"));
   if(l==="ko")assert.equal(meta[7],"psqKoreanHeading0");
   await api("qaLiveWheel",true);
   const mouse=(type,x,y,opt={})=>c("Input.dispatchMouseEvent",{type,x:w/2+(x-640)*scale,y:h/2+(y-360)*scale,...opt});
   let active;
   const hover=async(id,f=.58)=>{
      const [x,y,tw,th]=active.get(id);
      const xx=x+tw*f,yy=y+th*(id===260||id===261?.62:.5);
      await mouse("mouseMoved",xx,yy);await delay(66);return [xx,yy];
   };
   const click=async(id)=>{
      const [x,y]=await hover(id);
      await mouse("mousePressed",x,y,{button:"left",buttons:1,clickCount:1});
      await mouse("mouseReleased",x,y,{button:"left",buttons:0,clickCount:1});
      let got=-1;
      for(let j=0;j<6 && got<0;j++){await delay(65);got=Number(await api("next"));}
      assert.equal(got,id,[l,w,id,got].join(" "));
      assert.equal(Number(await api("next")),-1);row.clicks++;
   };
   const screens=["home","progress","rankMax","souls","soulsOne","soulsEmpty","spell0","spell1","spell2","spell3","spellNone",
       "chestList","head","shapeMin","shape","shapeMax","number","picker","color","gallery","ink","TRX","audio","ui","rosterFirst",
       "roster","rosterDead","drain","full","synth","brewReceipt","allEyesMiddle"];
   if(i===2)screens.push(...Object.keys(views).filter(n=>!screens.includes(n)));
   for(const n of screens){
      const [pg,ops,focus,roles]=views[n];
      active=new Map();
      const rails=[];
      for(let j=0;j<ops.length;j+=8){
         const [k,x,y,rw,rh,id]=ops.slice(j,j+6);
         if(id<0 || k==="emblem" || k==="meter")continue;
         assert(!active.has(id),n+" duplicate control "+id);
         active.set(id,[x,y,rw,rh]);if(k==="range")rails.push(id);
      }
      await mouse("mouseMoved",4,4);
      await api("paint",ops,pg,w/h,focus,roles);
      await delay(225);
      const info=(await api("qaExpand")).split("|");
      assert.equal(info[0],["sc","tw"].includes(l)?"false":"true");
      assert.equal(info[1],"true");
      const [sx,sy,x,y]=info.slice(3).map(Number);
      assert(Math.abs(sx*w/m.width/100-scale)<.001,info);
      assert(Math.abs(sy*h/m.height/100-scale)<.001,info);
      assert(Math.abs(x*w/m.width-(w-1280*scale)/2)<.12,info);
      assert(Math.abs(y*h/m.height-(h-720*scale)/2)<.12,info);
      const labels=(await api("qaLabels")).split("|"),title=labels.at(-1),picked=labels.slice(0,-1).join("|");
      const bounds=(await api("qaBounds501")).split("\t"),checked=+bounds.shift(),overflow=bounds.filter(Boolean);
      if(!["sc","tw"].includes(l))assert.ok(title.includes(titles[idx]),title);
      assert(!/龙裔魅魔|为龙系列|常规服装/.test(picked));
      if(l==="en"||l==="ko")assert(!/滚轮|切换标签|恢复默认|魅魔面板|已选/.test(picked+title));
      assert(checked>0,l+" "+n);
      row.views[n]={checked,overflow,ellipsis:picked.split("\t").filter(t=>t.endsWith("…"))};
      if(overflow.length)console.log("Overflow",l,w,n,overflow);
      if(i===2&&["progress","spell0","shape","TRX","picker","souls","drain","roster","rosterFirst"].includes(n))
         await snap(Q+"/"+l+"-"+n+".png",1280/w);
      if(["shape","shapeMin","shapeMax"].includes(n)){
         const expected=n==="shape"?110:n==="shapeMin"?1:600;
         const height=async()=>{
            const [down,text,card]=(await api("qaLiveHeight")).split("|");
            assert.equal(text.replaceAll(" ",""),card,n+" "+text+" + "+card);
            return +card.replace("%","");
         };
         assert.equal(await height(),expected,n+" first frame");
         if(n==="shape"){
            for(const id of [41,44,47]){
               const [x,y]=await hover(id,.22);
               await mouse("mousePressed",x,y,{button:"left",buttons:1,clickCount:1});
               await delay(72);
               for(const move of [80,164,188]){
                  await mouse("mouseMoved",x+move,y,{button:"left",buttons:1});await delay(86);
               }
               const v=await height();
               if(id===41)assert(v>200,"card did not track height: "+v);
               else assert.equal(v,expected,"unrelated slider modified height");
               if(l==="sc" && i===2 && id===41)await snap(Q+"/sc-shape-drag.png",1280/w);
               await mouse("mouseMoved",3,3,{button:"left",buttons:1});await delay(62);
               await mouse("mouseReleased",3,3,{button:"left",buttons:0,clickCount:1});
               await delay(76);
               assert.equal(await height(),expected,"drag outside did not restore");
               assert.equal(+await api("next"),-1,"cancelled drag posted a write");
               if(l==="sc" && i===2 && id===41)await snap(Q+"/sc-shape-cancel.png",1280/w);
               row.drags++;
            }
         }
      }
      for(const id of rails){
         const [saved,span,inset,pos,width,height,target,hint]=(await api("qaRail",id)).split("|");
         assert(+saved>=0 && +saved<=1 && +span>0 && +inset>0 && +height>0,n+" "+id+" "+saved);
         assert(+pos>=+inset-.1 && +pos<=+width-inset+.1,n+" "+id+" "+pos);
         assert(hint.includes("Ctrl")&&hint.includes("Shift"));
         row.rails++;
         if(i===2 && !["shapeMax","shapeMin"].includes(n)){
            await hover(id);
            assert.equal(+(await api("pointer")).split("|")[0],id,n+" "+id);
            await api("zero");
            const vals=[];
            for(const [mode,d] of [[0,.5],[0,.5],[1,.5],[2,1],[2,1],[2,1],[2,-1],[2,-1],[1,-1]])
               vals.push(+await api("wheelTick",mode,d));
            assert.deepEqual(vals,[0,-1,-2,-2,-3,-3,-3,-2,-1],n+" "+id+" "+vals);
            assert.equal(+await api("next"),-1,"wheel produced duplicate click");
            row.wheel+=vals.length;
            await api("zero");
         }
      }
      if(n==="rosterFirst")assert(!roles.some((k,j)=>k.startsWith("sgChoice|Thrall")&&ops[8*j+5]>=0));
      if(n==="roster"&&i===2)for(const [j,k] of roles.entries()){
         if(k.startsWith("sgChoice|Thrall"))await click(ops[j*8+5]);
      }
      if(n==="drain"||n==="brewReceipt"){
         const data=await api("qaBrew");
         assert.notEqual(data,"none",n);
         const [power,speed,burst,alpha,receipt]=data.split("|");
         assert(+power>0 && +speed>0 && +alpha>=0,data);
         assert.equal(burst,n==="brewReceipt"?"true":"false",n+" "+data);
         assert.equal(+receipt,n==="brewReceipt"?1:0);
      }
      if(n==="spell0"){assert(active.has(87));await click(87);}
      if(n==="spellNone")assert(!active.has(87));
      if(n==="home"){await click(84);await click(77);}
      if(n==="TRX"){
         for(const id of [265,266,305,306,260,261,280,92])await click(id);
      }
      if(n==="allEyesMiddle")for(const id of [24,25,32,29])await click(id);
      if(n==="allEyes"){
          assert(!active.has(24));await click(25);
      }
      if(n==="allEyesLast"){
          assert(!active.has(25));await click(24);
      }
      if(n==="galleryAuto")assert(!roles.some(x=>x.startsWith("sgMark0|")));
      if(n==="gallery"){
         assert(!roles.some(x=>x.startsWith("sgMark19|")));
         assert(roles.some(x=>x.startsWith("sgMark18|")));
         if(i===2)await click(18);
      }
      if(n==="audio"&&i===2){await click(290);await click(296);}
      if(n==="head"&&i===2)for(const id of [10,12,13,14,15,303,160])await click(id);
   }
   rows.push(row);
   record();
   console.log("PASS",l,w,h,Object.keys(row.views).length,row.clicks,row.rails);
 }
 assert.equal(rows.length,cases.length);
 const result=record();
 console.log("Views",result.screens,"fields",result.fields,"overflow",result.overflow);
 assert.equal(result.overflow,0);
}).catch(error=>{console.error(error);process.exitCode=1});
