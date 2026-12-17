// Exercise the built movie with real pointer input in a local Flash emulator.
const http=require('node:http'), fs=require('node:fs'), path=require('node:path');
const {spawn}=require('node:child_process'), os=require('node:os'), assert=require('node:assert/strict');
const fixture=__dirname;
const runtime=path.resolve(__dirname,'../psq-energybar-styles-20261023/swf/ruffle/package');
const html='<style>*{margin:0}html,body{overflow:hidden}body{background:#403d40}ruffle-player{width:100vw;height:100vh;display:block}</style><script src="/ruffle/ruffle.js"></script><script>onload=async()=>{window.player=RufflePlayer.newest().createPlayer();document.body.appendChild(player);await player.ruffle().load({url:"/fixture.swf",allowScriptAccess:true,autoplay:"on",unmuteOverlay:"hidden",letterbox:"off",scale:"exactFit",backgroundColor:"#403d40"});window.api=(n,...a)=>player.ruffle().callExternalInterface(n,...a);}</script>';
const server=http.createServer((req,res)=>{
 const url=new URL(req.url,'http://localhost').pathname;
 if(url=='/'){res.setHeader('Content-Type','text/html');return res.end(html);}
 let f=url=='/fixture.swf'?path.join(__dirname,process.argv[3]+'-fixture.swf'):path.join(runtime,path.basename(url));
 if(!fs.existsSync(f)){res.statusCode=404;return res.end();}
 res.setHeader('Content-Type',f.endsWith('.wasm')?'application/wasm':f.endsWith('.js')?'application/javascript':'application/octet-stream');fs.createReadStream(f).pipe(res);
});
const delay=ms=>new Promise(r=>setTimeout(r,ms));
(async()=>{
 await new Promise(r=>server.listen(0,'127.0.0.1',r));const url='http://127.0.0.1:'+server.address().port;
 const profile=fs.mkdtempSync(path.join(os.tmpdir(),'psq-growth-cdp-'));
 const chrome=spawn('PROGRAM_FILES/Google/Chrome/Application/chrome.exe',['--headless=new','--remote-debugging-port=0','--no-first-run','--no-default-browser-check','--disable-extensions','--enable-unsafe-swiftshader','--window-size=1300,810','--user-data-dir='+profile,url],{windowsHide:true,stdio:'ignore'});
 let ws;
 try{
 let port=0;
 for(let i=0;i<100&&!port;i++){await delay(100);try{port=Number(fs.readFileSync(path.join(profile,'DevToolsActivePort'),'utf8').split('\n')[0]);}catch{}}
 assert(port,'headless Chrome did not start');
 const pages=await (await fetch('http://127.0.0.1:'+port+'/json')).json();
 ws=new WebSocket(pages.find(p=>p.type=='page').webSocketDebuggerUrl);
 await new Promise((r,j)=>{ws.onopen=r;ws.onerror=j;});
 let seq=0;const waiting=new Map();
 ws.onmessage=e=>{const p=JSON.parse(e.data);if(waiting.has(p.id)){const r=waiting.get(p.id);waiting.delete(p.id);p.error?r[1](p.error):r[0](p.result);}};
 const call=(method,params={})=>new Promise((r,j)=>{const id=++seq;waiting.set(id,[r,j]);ws.send(JSON.stringify({id,method,params}));});
 async function js(expression){const r=await call('Runtime.evaluate',{expression,returnByValue:true});if(r.exceptionDetails)throw Error(r.exceptionDetails.exception?.description);return r.result.value;}
 await call('Emulation.setDeviceMetricsOverride',{width:1280,height:720,deviceScaleFactor:1,mobile:false});
 const status=()=>js('window.api?.("probe")');
 const views=JSON.parse(fs.readFileSync(path.resolve(fixture,'../spell-jewels040/views.json'),'utf8'));
 let state;for(let i=0;i<125;i++){await delay(200);try{state=await status();if(state?.startsWith('-1|'))break;}catch{}}
 assert(state?.startsWith('-1|'),'movie not ready: '+state);

 const unusedTabs=["成长概览","变身设置","吸取设置","眷属信息","其他设置"].flatMap((label,i)=>["tab",309+152*i,21,145,43,[90,91,93,94,95][i],label,i===0?"active":""]);
 let ops=[];
 for(const [width,height] of [process.argv[2].split("x").map(Number)]){
   await call('Emulation.setDeviceMetricsOverride',{width,height,deviceScaleFactor:1,mobile:false});
   await delay(260);
   const render=async(rows,page)=>{
     ops=rows;
     return (await js('api("paint",'+JSON.stringify(rows)+','+page+','+JSON.stringify(width/height)+')')).split('|');
   };
   const click=async(id)=>{
     const idx=ops.findIndex((value,i)=>i%8===5 && value===id && ['option','button','upgradeIcon','range','tab','spellIcon','spellNode','transformPick','scrollThumb','paletteChip','toggleOn','toggleOff'].includes(ops[i-5]));
     assert(idx>=0,'unknown visible control '+id);
     const x=(ops[idx-4]+ops[idx-2]/2)*width/1280,y=(ops[idx-3]+ops[idx-1]/2)*height/720;
     for(const type of ['mouseMoved','mousePressed','mouseReleased'])await call('Input.dispatchMouseEvent',{type,x,y,button:type==='mouseMoved'?'none':'left',clickCount:1});
     // After page redraw Ruffle's display list advances on the browser's next tick.
     let hit;
     for(let i=0;i<15;++i){await delay(35);hit=(await status()).split('|')[1];if(hit===String(id))break;}
     assert.equal(hit,String(id),'hit '+id+' at '+x+','+y+' on '+width+'x'+height);
   };
   const out=__dirname;
   async function shot(name){
      await delay(200);
      const r=await call('Page.captureScreenshot',{format:'png',clip:{x:0,y:0,width,height,scale:1}});
      fs.writeFileSync(path.join(out,process.argv[3]+'-'+process.argv[2]+'-'+name+'.png'),Buffer.from(r.data,'base64'));
   }
   await render(views.home,0);await delay(700);
   console.log('home metrics',await js('api("stats")'));await shot('entry');
   await render(views.home,0);let same=(await js('api("stats")')).split('|');
   assert.equal(+same[0],0,'unchanged cells rebuilt');assert(+same[1]>12);
   const one=[...views.home];one[one.indexOf('113346 / 200000')]='113347 / 200000';
   await render(one,0);console.log('one change',await js('api("stats")'));assert.equal(+(await js('api("stats")')).split('|')[0],1);
   await click(84);
   for(let school=0;school<4;school++){
      await render(views[String(school)],5);
      await shot('school'+school);
      await click(86);
   }
   await render(views['0'],5);
   await click(87);
   await click(321);
   await render(views.known,5);await shot('known');
   assert(!views.known.some((v,i)=>i%8===5 && v===87));
   await click(85);await render(views['3'],5);
   await click(88);
   await render([...views.home,"purchaseSheet",418,163,444,394,-1,"1","",
     "small",493,191,331,29,-1,"强化生命上限","",
     "gainHero",446,238,388,75,-1,"+10","",
     "centerSmall",444,320,392,28,-1,"累计强化　+0　→　+10","",
     "row",455,386,370,28,-1,"消耗魅魔能量","1000",
     "row",455,426,370,28,-1,"强化后剩余","7364",
     "option",556,492,91,39,74,"取消","",
     "button",669,492,156,39,73,"确认强化",""],0);
   await shot("purchase");
   await click(74);await click(73);
   const trans=JSON.parse(fs.readFileSync(path.resolve(__dirname,'../transform-v04/views.json'),'utf8'));
   for(const [name,id] of Object.entries({part:171,crown:183,closed:160,advanced:162,bonus:163,equipment:10,shape:11,slider:41})){
     await render(trans[name],6);await click(id);
   }
   await render(["scrollThumb",620,125,10,300,209,"5","14","paletteChip",350,300,45,25,211,"#883322","","toggleOn",100,230,180,29,10,"开关","开启"],6);
   await click(209);await click(211);await click(10);
   await render(views.home,0);
   const drain=[...views.home];drain[drain.indexOf("8364 / 8417")]="3000 / 8417";
   await render(drain,0);await delay(120);let first=(await js('api("stats")')).split('|').map(Number);
   await delay(1550);let last=(await js('api("stats")')).split('|').map(Number);
   assert(first[3]>last[3] && Math.abs(last[3]-3000/8417)<.002,'animated energy decrease');
   console.log('Verified entry, arrows, known display and return at '+process.argv[2]);
 }
 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});


