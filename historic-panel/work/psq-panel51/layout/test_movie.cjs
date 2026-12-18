// Exercise the built movie with real pointer input in a local Flash emulator.
const http=require('node:http'), fs=require('node:fs'), path=require('node:path');
const {spawn}=require('node:child_process'), os=require('node:os'), assert=require('node:assert/strict');
const fixture=path.join(__dirname,'test');
const runtime=path.resolve(__dirname,'../../psq-energybar-styles-20261023/swf/ruffle/package');
const html='<style>*{margin:0}html,body{overflow:hidden}body{background:#403d40}ruffle-player{width:100vw;height:100vh;display:block}</style><script src="/ruffle/ruffle.js"></script><script>onload=async()=>{window.player=RufflePlayer.newest().createPlayer();document.body.appendChild(player);await player.ruffle().load({url:"/fixture.swf",allowScriptAccess:true,autoplay:"on",unmuteOverlay:"hidden",letterbox:"off",scale:"exactFit",backgroundColor:"#403d40"});window.api=(n,...a)=>player.ruffle().callExternalInterface(n,...a);}</script>';
const server=http.createServer((req,res)=>{
 const url=new URL(req.url,'http://localhost').pathname;
 if(url=='/'){res.setHeader('Content-Type','text/html');return res.end(html);}
 let f=url=='/fixture.swf'?path.join(fixture,'fixture.swf'):path.join(runtime,path.basename(url));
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
 const tabs=["成长概览","变身设置","吸取设置","眷属信息"].flatMap((label,i)=>["tab",311+177*i,21,163,43,[90,91,93,94][i],label,i===0?"active":""]);
 let ops=[];
 for(const [width,height] of [[1280,720],[2560,1600],[2560,1080],[1024,768]]){
   await call('Emulation.setDeviceMetricsOverride',{width,height,deviceScaleFactor:1,mobile:false});
   await delay(260);
   const render=async(rows,page)=>{
     ops=rows;
     return (await js('api("paint",'+JSON.stringify(rows)+','+page+','+JSON.stringify(width/height)+')')).split('|');
   };
   const click=async(id)=>{
     const idx=ops.findIndex((value,i)=>i%8===5 && value===id && ['option','button','range','tab'].includes(ops[i-5]));
     assert(idx>=0,'unknown visible control '+id);
     const x=(ops[idx-4]+ops[idx-2]/2)*width/1280,y=(ops[idx-3]+ops[idx-1]/2)*height/720;
     for(const type of ['mouseMoved','mousePressed','mouseReleased'])await call('Input.dispatchMouseEvent',{type,x,y,button:type==='mouseMoved'?'none':'left',clickCount:1});
     // After page redraw Ruffle's display list advances on the browser's next tick.
     let hit;
     for(let i=0;i<15;++i){await delay(35);hit=(await status()).split('|')[1];if(hit===String(id))break;}
     assert.equal(hit,String(id),'hit '+id+' at '+x+','+y+' on '+width+'x'+height);
   };
   const parts=await render([...views.home7,...tabs],0);
   assert.equal(+parts[8],0);assert.equal(+parts[9],0);
   const screenUnit=Math.min(width/1280,height/720);
   assert(Math.abs(+parts[3]*Number(parts[10])/100*width/1280-152*screenUnit)<2.5,'emblem width');
   assert(Math.abs(+parts[3]*Number(parts[11])/100*height/720-152*screenUnit)<2.5,'emblem height');
   assert(+parts[12]>=1279 && +parts[13]>=719,'backdrop must cover the entire viewport');
   await click(1);await render(views.acquired,2);await click(4);await render(views.second,2);await click(5);
   await render([...views.home7,...tabs],0);await click(0);await render(views.skills,1);await click(0);
   await render([...views.home7,...tabs],0);const filled=await js('api("meters",0.3,0.5,0.25,0.75)');assert.equal(filled.split('|')[4],'30');assert.equal(filled.split('|')[5],'50');
   await click(91);await render(settingViews.gear,4);await click(11);await render(settingViews.boots,4);await click(11);
   await render(settingViews.appearance,4);await click(13);await render(settingViews.color,4);await click(41);assert(Math.abs(Number((await status()).split('|')[7])-.5)<.008);
   await click(31);await render(settingViews.dense,4);await click(113);await click(25);await render(settingViews.denseChoices,4);await click(113);await click(29);
   await render(settingViews.drain,4);await click(94);await render(settingViews.thralls,4);await click(11);await render(settingViews.release,4);await click(29);
   await render(settingViews.dense,4);
   if(width===2560&&height===1600 || width===1280){
     const shot=await call('Page.captureScreenshot',{format:'png',clip:{x:0,y:0,width,height,scale:1}});
     fs.writeFileSync(path.join(fixture,'settings-'+width+'x'+height+'.png'),Buffer.from(shot.data,'base64'));
   }
   if(width===2560 && height===1600){
     await render([...views.home7,...tabs],0);
     await js('api("meters",113346/200000,8364/8417,0.35,0.6)');
     await delay(160);
     const home=await call('Page.captureScreenshot',{format:'png',clip:{x:0,y:0,width,height,scale:1}});
     fs.writeFileSync(path.join(fixture,'growth-overview-2560x1600.png'),Buffer.from(home.data,'base64'));
   }
   console.log('PASS full surface, undistorted emblem, navigation and actual dense last-row/slider hits at '+width+'x'+height);
 }
 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});

