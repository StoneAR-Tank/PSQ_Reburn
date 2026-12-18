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
   const out=path.resolve(__dirname,'../../outputs/PSQ-v0.37-panel');fs.mkdirSync(out,{recursive:true});
   const shot=async name=>{await delay(500);const img=await call('Page.captureScreenshot',{format:'png'});fs.writeFileSync(path.join(out,name+'.png'),Buffer.from(img.data,'base64'));};
   const home=[...views.home7];home[home.indexOf('emblem')+1]=138;for(let i=0;i<home.length;i+=8)if(home[i]==='meter' && home[i+5]===1)home[i+7]='600 / 1000';
   await render([...home,...tabs,'upgradeIcon',314,164,60,60,77,'3','','centerSmall',266,228,156,26,-1,'吸收龙魂',''],0);
   await js('api("meters",0.57,0.60,0.45,0.6)');if(process.argv[3]==='sc')await shot('dragon-home');for(const id of [75,70,76,71,72,77])await click(id);
   await render(['header',0,0,1280,86,-1,'吸收龙魂','','head',150,127,980,40,-1,'吸收龙魂','','row',150,192,980,36,-1,'持有龙魂','5','option',150,260,75,36,78,'−','','range',241,255,596,46,83,'吸收数量','3|0.5|1|5|1','option',853,260,75,36,79,'+','','option',945,260,185,36,80,'全部','','row',150,346,980,36,-1,'魅魔经验','+3000','row',150,401,980,36,-1,'可恢复能量','+400','small',150,466,980,32,-1,'每个龙魂提供 1000 经验，恢复能量上限的 25%。','','option',682,550,210,40,82,'返回','','option',918,550,212,40,81,'确认吸收',''],4);if(process.argv[3]==='sc')await shot('dragon-confirm');for(const id of [79,78,83,80,81,82])await click(id);console.log(process.argv[3],width,height,'icon and six dialog controls pass');

 }
 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});


