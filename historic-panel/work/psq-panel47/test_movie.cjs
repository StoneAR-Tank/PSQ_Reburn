// Exercise the built movie with real pointer input in a local Flash emulator.
const http=require('node:http'), fs=require('node:fs'), path=require('node:path');
const {spawn}=require('node:child_process'), os=require('node:os'), assert=require('node:assert/strict');
const fixture=path.join(__dirname,'test');
const runtime=path.resolve(__dirname,'../psq-energybar-styles-20261023/swf/ruffle/package');
const html='<style>*{margin:0}html,body{overflow:hidden}body{background:#403d40}ruffle-player{width:1280px;height:720px;display:block}</style><script src="/ruffle/ruffle.js"></script><script>onload=async()=>{window.player=RufflePlayer.newest().createPlayer();document.body.appendChild(player);await player.ruffle().load({url:"/fixture.swf",allowScriptAccess:true,autoplay:"on",unmuteOverlay:"hidden",letterbox:"off",backgroundColor:"#403d40"});window.api=(n,...a)=>player.ruffle().callExternalInterface(n,...a);}</script>';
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
 const render=(key,page)=>js('api("paint",'+JSON.stringify(views[key])+','+page+')');
 const click=async(x,y,id)=>{for(const type of ['mouseMoved','mousePressed','mouseReleased'])await call('Input.dispatchMouseEvent',{type,x,y,button:type=='mouseMoved'?'none':'left',clickCount:1});await delay(150);assert.equal((await status()).split('|')[1],String(id),'mouse hit at '+x+','+y);};
 const shot=async(file)=>{const s=await call('Page.captureScreenshot',{format:'png',clip:{x:0,y:0,width:1280,height:720,scale:1}});fs.writeFileSync(path.join(fixture,file),Buffer.from(s.data,'base64'));};
 for(let i=0;i<=10;i++){const result=await render('home'+i,0);assert.equal(+result.split('|')[3]>0,i>0,'emblem rank '+i);}
 await render('home7',0);
 assert.equal((await status()).split('|')[4],'0');
 const half=await js('api("meters",0.3,0.5,0.25,0.75)');assert.equal(half.split('|')[4],'30');assert.equal(half.split('|')[5],'50');
 const full=await js('api("meters",0.567,0.994,0.7,0.1)');assert(+full.split('|')[6]>+half.split('|')[6]);
 await delay(120);await shot('overview.png');
 await click(1050,447,0);await render('skills',1);await shot('skills.png');
 await click(1100,620,0);await render('home7',0);
 await click(1050,620,1);await render('loading',2);await render('acquired',2);
 await click(342,620,4);await render('second',2);await click(627,151,1);await render('missing',2);
 await click(1034,151,2);await render('other',2);await shot('traits.png');
 await click(1090,620,5);await render('home7',0);await click(225,620,2);await render('progress',3);await shot('progress.png');
 await click(1100,620,0);await render('home7',0);await click(1140,42,3);
 const settingViews=JSON.parse(fs.readFileSync(path.join(fixture,'settings.json'),'utf8'));
 const tab=["tab",318,21,173,43,90,"成长概览","active","tab",508,21,173,43,91,"变身设置",""];
 const showSettings=k=>js('api("paint",'+JSON.stringify(settingViews[k])+',4)');
 await js('api("paint",'+JSON.stringify([...views.home7,...tab])+',0)');
 await click(588,43,91);await showSettings('appearance');await shot('transform.png');
 await click(492,130,1);await showSettings('gear');await shot('gear.png');
 await click(306,274,11);await showSettings('boots');await click(250,268,11);
 await showSettings('appearance');await click(935,210,13);await showSettings('color');
 await click(529,239,41);await click(818,563,31);
 await showSettings('buff');await click(407,43,90);
 console.log('PASS: growth navigation; both tabs, gear picker, RGB controls, confirmation and back.');
 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});

