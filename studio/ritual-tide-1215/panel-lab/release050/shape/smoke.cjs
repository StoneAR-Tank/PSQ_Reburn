// Exercise each release movie with a separate, non-shipping AS2 probe.
const session=require("../../qa/session.cjs"),fs=require("node:fs"),crypto=require("node:crypto"),assert=require("node:assert/strict");
const hash=p=>crypto.createHash("sha256").update(fs.readFileSync(p)).digest("hex");
const grid=require("./movies.json");
const names=["sc","en","ja","tw","ko"],titles=["魅魔面板","Succubus Panel","サキュバスパネル","魅魔面板","서큐버스 패널"];
const targets=require("../../qa/targets.json");
const chosen=process.argv[2]||"all",partial=chosen!=="all",out=partial?"shape/test-"+chosen+".json":"shape/smoke.json";
const cases=grid.filter(x=>!partial || chosen=="sample"&&x.index==2 || chosen==x.language+"-"+x.index);
const folder="../../ink-lab/locale/";
const rows=[];
function write(){
 fs.writeFileSync(out,JSON.stringify({movies:rows.length,screens:rows.reduce((n,q)=>n+Object.keys(q.views).length,0),clicks:rows.reduce((n,q)=>n+q.clicks.length,0),wheelTicks:rows.reduce((n,q)=>n+q.wheel.length,0),rows},null,2));
}
session("shape/movie.html",async({c,js,size,snap,delay})=>{
  assert(cases.length>0);
  for(const v of cases){
    const {language:l,index:i}=v,idx=names.indexOf(l);
    const w=i===0?2560:v.width,h=i===0?1600:v.height,scale=Math.min(w/1280,h/720);
    const file=folder+"views-"+l+".json",views=JSON.parse(fs.readFileSync(file,"utf8"));
    console.log("Start",l,w,h);
    await size(w,h);
    await js("playVariant("+JSON.stringify(v.url)+")");
    let ready;
    const api=(...args)=>js("api(..."+JSON.stringify(args)+")");
    for(let j=0;j<120&&!ready;j++){await delay(110);try{ready=await api("probe")}catch{}}
    assert.equal(ready,"ready|function");
    const meta=(await api("qaLocale")).split("|");
    assert.equal(meta[0],l);
    assert.equal(+meta[1],idx);
    assert.equal(meta[2].split("~")[8],titles[idx]);
    assert.equal(+meta[6],v.width/1280);
    if(l=="ko")assert.equal(meta[7],"psqKoreanHeading0");
    const record={language:l,stage:[v.width,v.height],viewport:[w,h],sha256:v.sha256,fixture:hash(file),meta,views:{},clicks:[],wheel:[]};
    const mouse=(type,x,y,opt={})=>c("Input.dispatchMouseEvent",{type,x:w/2+(x-640)*scale,y:h/2+(y-360)*scale,...opt});
    const pointer=async(n,id,delta)=>{
       const [x,y,tw,th]=targets[n][id];
       const X=x+(delta===-1?tw*.25+13:delta===1?tw-13:tw*.59),Y=y+th*(id===260?.62:.5);
       await mouse("mouseMoved",X,Y);
       await delay(72);
       return [X,Y];
    };
    const click=async(n,id,delta)=>{
       const [X,Y]=await pointer(n,id,delta);
       await mouse("mousePressed",X,Y,{button:"left",buttons:1,clickCount:1});
       await mouse("mouseReleased",X,Y,{button:"left",buttons:0,clickCount:1});
       await delay(85);
       let got=Number(await api("next"));if(got<0){await delay(160);got=Number(await api("next"))}
       const step=Number((await api("pointer")).split("|").at(-1));
       assert.equal(got,id,[l,w,n,id,got,step].join(" "));
       if(delta!==undefined)assert.equal(step,delta);
       assert.equal(Number(await api("next")),-1);
       record.clicks.push({n,id,got,step});
    };
    const screens=i===2?["picker","color","home","chest","chestList","head","horn","gloveList","bootList","tailList","ink","gallery","retired","ube","TRX","ui","roster","audio"]:["home","chestList","head","gallery","TRX"];
    for(const n of screens){
      const [pg,ops,focus,roles]=views[n];
      await mouse("mouseMoved",4,4);
      const result=await api("paint",ops,pg,w/h,focus,roles);
      await delay(560);
      const info=await api("qaExpand");
      assert.equal(info.split("|")[0],["sc","tw"].includes(l)?"false":"true");
      assert.equal(info.split("|")[1],"true");
      const [sx,sy,x,y]=info.split("|").slice(3).map(Number);
      assert(Math.abs((sx*w/v.width)/100-scale)<.001,info);
      assert(Math.abs((sy*h/v.height)/100-scale)<.001,info);
      assert(Math.abs(x*w/v.width-(w-1280*scale)/2)<.12,info);
      assert(Math.abs(y*h/v.height-(h-720*scale)/2)<.12,info);
      const labels=(await api("qaLabels")).split("|");
      const label=labels.at(-1),picked=labels.slice(0,-1).join("|");
      if(!["sc","tw"].includes(l))assert.ok(label.includes(titles[idx]),JSON.stringify(label));
      assert(!/龙裔魅魔|为龙系列|常规服装/.test(picked));
      if(l=="en"||l=="ko")assert(!/滚轮|切换标签|恢复默认|魅魔面板|已选/.test(picked+label));
      const bounds=(await api("qaBounds501")).split("\t");record.views[n]={checked:Number(bounds.shift()),overflow:bounds.filter(Boolean),result,info,fields:picked.split("\t").length-1,title:label,ellipsis:picked.split("\t").filter(t=>t.endsWith("…"))};
      if(i===2 || n==="chestList" || n==="head")await snap("shape/"+l+"-"+i+"-"+n+".png",1280/w);
      if(n==="home"){await click(n,84);await click(n,77);await click(n,91)}
      if(["chestList","bootList","gloveList"].includes(n)){await click(n,14);await click(n,11)}
      if(n==="tailList"){await click(n,16);await click(n,11)}
      if(n==="horn")await click(n,10);
      if(n==="gallery"){
        assert(!roles.some(x=>x.startsWith("sgMark19|")));
        assert(roles.some(x=>x.startsWith("sgMark18|")));
        await click(n,18);await click(n,10);
      }
      if(n==="head"){
        for(const step of [-1,1,0])await click(n,11,step);
        for(const id of [10,12,13,14,15,303,160])await click(n,id);
      }
      if(n==="ink")await click(n,11);
      if(n==="retired")assert(!roles.some(x=>x.startsWith("sgMark19|")));
      if(n==="roster"){await click(n,18);await click(n,19)}
      if(n==="ui"){await click(n,285);await click(n,289)}
      if(n==="audio"){await click(n,290);await click(n,296)}
      if(n==="TRX"){
        await pointer(n,260);
        await api("zero");
        for(const [m,delta] of [[0,.5],[0,.5],[1,.5],[2,1],[2,1],[2,1],[2,-1],[2,-1],[1,-1]])record.wheel.push(+await api("wheelTick",m,delta));
        assert.deepEqual(record.wheel,[0,-1,-2,-2,-3,-3,-3,-2,-1]);
        await api("zero");await click(n,280);await click(n,298);await click(n,92);
      }
    }
    rows.push(record);
    write();
    console.log("OK",l,w,h,record.clicks.length,Object.keys(record.views).length,record.views.chestList.fields);
  }
  assert.equal(rows.length,cases.length);
  if(!partial)assert.equal(rows.length,20);
}).catch(e=>{console.error(e);process.exitCode=1});

