// Exercise the built movie with real pointer input in a local Flash emulator.
const http=require('node:http'), fs=require('node:fs'), path=require('node:path');
const {spawn}=require('node:child_process'), os=require('node:os'), assert=require('node:assert/strict');
const fixture=path.join(__dirname,'../psq-panel63/test');
const runtime=path.resolve(__dirname,'../psq-energybar-styles-20261023/swf/ruffle/package');
const html='<style>*{margin:0}html,body{overflow:hidden}body{background:#403d40}ruffle-player{width:100vw;height:100vh;display:block}</style><script src="/ruffle/ruffle.js"></script><script>onload=async()=>{window.player=RufflePlayer.newest().createPlayer();document.body.appendChild(player);await player.ruffle().load({url:"/fixture.swf",allowScriptAccess:true,autoplay:"on",unmuteOverlay:"hidden",letterbox:"off",scale:"exactFit",backgroundColor:"#403d40"});window.api=(n,...a)=>player.ruffle().callExternalInterface(n,...a);}</script>';
const server=http.createServer((req,res)=>{
 const url=new URL(req.url,'http://localhost').pathname;
 if(url=='/'){res.setHeader('Content-Type','text/html');return res.end(html);}
 let f=url=='/fixture.swf'?path.join(__dirname,process.argv[3],process.argv[2],'fixture.swf'):path.join(runtime,path.basename(url));
 if(!fs.existsSync(f)){res.statusCode=404;return res.end();}
 res.setHeader('Content-Type',f.endsWith('.wasm')?'application/wasm':f.endsWith('.js')?'application/javascript':'application/octet-stream');fs.createReadStream(f).pipe(res);
});
const delay=ms=>new Promise(r=>setTimeout(r,ms));
(async()=>{
 await new Promise(r=>server.listen(0,'127.0.0.1',r));const url='http://127.0.0.1:'+server.address().port;
 const profile=fs.mkdtempSync(path.join(os.tmpdir(),'psq-growth-cdp-'));
 const chrome=spawn('PROGRAMS/Google/Chrome/Application/chrome.exe',['--headless=new','--remote-debugging-port=0','--no-first-run','--no-default-browser-check','--disable-extensions','--enable-unsafe-swiftshader','--window-size=1300,810','--user-data-dir='+profile,url],{windowsHide:true,stdio:'ignore'});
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
 const views=JSON.parse(fs.readFileSync(path.join(fixture,'views.json'),'utf8'));
 let state;for(let i=0;i<125;i++){await delay(200);try{state=await status();if(state?.startsWith('-1|'))break;}catch{}}
 assert(state?.startsWith('-1|'),'movie not ready: '+state);
 const settingViews=JSON.parse(fs.readFileSync(path.join(fixture,'settings.json'),'utf8'));
 const tabs=["成长概览","变身设置","吸取设置","眷属信息","其他设置"].flatMap((label,i)=>["tab",309+152*i,21,145,43,[90,91,93,94,95][i],label,i===0?"active":""]);
 let ops=[];
 for(const [width,height] of [process.argv[2].split("x").map(Number)]){
   await call('Emulation.setDeviceMetricsOverride',{width,height,deviceScaleFactor:1,mobile:false});
   await delay(260);
   const render=async(rows,page)=>{
     ops=rows;
     return (await js('api("paint",'+JSON.stringify(rows)+','+page+','+JSON.stringify(width/height)+')')).split('|');
   };
   const click=async(id)=>{
     const idx=ops.findIndex((value,i)=>i%8===5 && value===id && ['option','button','upgradeIcon','range','tab'].includes(ops[i-5]));
     assert(idx>=0,'unknown visible control '+id);
     const x=(ops[idx-4]+ops[idx-2]/2)*width/1280,y=(ops[idx-3]+ops[idx-1]/2)*height/720;
     for(const type of ['mouseMoved','mousePressed','mouseReleased'])await call('Input.dispatchMouseEvent',{type,x,y,button:type==='mouseMoved'?'none':'left',clickCount:1});
     // After page redraw Ruffle's display list advances on the browser's next tick.
     let hit;
     for(let i=0;i<15;++i){await delay(35);hit=(await status()).split('|')[1];if(hit===String(id))break;}
     assert.equal(hit,String(id),'hit '+id+' at '+x+','+y+' on '+width+'x'+height);
   };
   const out=path.join(__dirname,'previews');
   async function shot(){await delay(60);}
   await render([...views.home7,...tabs],0);
   await js('api("meters",0.57,0.99,0.45,0.6)');await shot('home');
   for(let choice=1;choice<=5;choice++){
      await click([70,71,72,75,76][choice-1]);
      const rows=views['purchase'+choice];const first=rows.indexOf('purchaseSheet');
      await render([...rows.slice(0,first),...tabs,...rows.slice(first)],0);
      if(choice==4)await shot('confirm');
      await click(choice==2?73:74);
      await render([...views.home7,...tabs],0);
   }
   for(const [name,id] of [['gear',91],['drain',93],['roster',94],['other',95]]){await click(id);await render(settingViews[name],4);await shot(name);}
   const two=['option',90,150,350,35,200,'A','On','option',90,210,350,35,201,'B','Off'];
   await render(two,4);await js('api("mark")');two[7]='Off';await render(two,4);
   const kept=await js('api("kept")');assert(kept.includes('_201|') && !kept.includes('_200|'),kept);
   let x=200*width/1280,y=165*height/720;
   for(const type of ['mouseMoved','mousePressed'])await call('Input.dispatchMouseEvent',{type,x,y,button:type==='mousePressed'?'left':'none',buttons:type==='mousePressed'?1:0,clickCount:1});
   await delay(100);assert.equal(await js('api("downId")'),200);
   await call('Input.dispatchMouseEvent',{type:'mouseMoved',x:2,y:2,buttons:1});await delay(60);
   await call('Input.dispatchMouseEvent',{type:'mouseReleased',x:2,y:2,button:'left',clickCount:1});await delay(60);
   assert.notEqual((await status()).split('|')[1],'200');
   console.log('Verified '+process.argv[2]);

 }
 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});

