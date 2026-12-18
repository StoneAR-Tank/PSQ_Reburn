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
 let state;for(let i=0;i<150;i++){await delay(150);try{state=await status();if(state?.startsWith('-1|'))break;}catch{}}
 assert(state?.startsWith('-1|'),'missing movie');
 const ff=path.resolve(__dirname,'../../../../2026-11-03/c/outputs/LastOrigin_Previewer/tools/ffmpeg.exe');
 const encoder=spawn(ff,['-hide_banner','-loglevel','error','-y','-f','image2pipe','-framerate','30','-vcodec','png','-i','pipe:0','-c:v','libx264','-preset','veryfast','-crf','16','-pix_fmt','yuv420p','-threads','3',path.join(__dirname,'picture.mp4')],{windowsHide:true,stdio:['pipe','ignore','inherit']});
 const finished=new Promise((resolve,reject)=>{encoder.on('error',reject);encoder.on('close',code=>code===0?resolve():reject(new Error('encoder '+code)));});
 await js(`(()=>{let p=document.createElement("div");p.id="pointer";p.style.cssText="position:fixed;z-index:10;pointer-events:none;width:19px;height:25px;top:0;left:0;display:none;filter:drop-shadow(0 1px 2px #111)";p.innerHTML='<svg viewBox="0 0 19 25"><path d="M1 1 L16 14 L9 14 L12.5 22 L9 24 L5.5 15 L1 19 Z" fill="#f7f1e6" stroke="#312633" stroke-width="1.5"/></svg>';document.body.appendChild(p)})()`);
 const render=(key,page,focus)=>js('api("paint",'+JSON.stringify(views[key])+','+page+','+focus+')');
 const sound=[];const play=(name,frame)=>sound.push({name,frame});
 const points=[[0,800,665],[88,800,665],[110,1020,446],[195,1020,446],[218,1100,620],[271,1100,620],[288,1040,619],[380,1040,619],[408,346,621],[458,346,621],[476,603,154],[535,603,154],[556,1100,622],[580,1100,622],[610,800,665],[725,800,665]];
 const hovers=new Map([[287,[1,'focus']],[407,[4,'focus']],[475,[1,'focus']],[555,[5,'focus']]]);
 const clicks=new Map([[120,[1020,446,0,'skills',1,0,'ok']],[225,[1100,620,0,'home7',0,0,'cancel']],[300,[1040,619,1,'acquired',2,0,'ok']],[420,[346,621,4,'second',2,4,'flip']],[486,[603,154,1,'missing',2,1,'ok']],[566,[1100,622,5,'home7',0,1,'cancel']]]);
 let page=0,lastHome=0,previous='',buf;const total=726;
 const timeline=(frame)=>{let i=1;while(i<points.length-1&&points[i][0]<frame)i++;let [t,x,y]=points[i-1],[u,xx,yy]=points[i];let k=Math.min(1,Math.max(0,(frame-t)/(u-t)));k=k*k*(3-2*k);return [Math.round(x+(xx-x)*k),Math.round(y+(yy-y)*k)];};
 try{
 await render('home7',0,0);play('ok',0);
 for(let frame=0;frame<total;frame++){
  let dirty=false;
  if(clicks.has(frame)){
   const [x,y,id,key,selected,focus,fx]=clicks.get(frame);
   for(const type of ['mouseMoved','mousePressed','mouseReleased'])await call('Input.dispatchMouseEvent',{type,x,y,button:type=='mouseMoved'?'none':'left',clickCount:1});
   await delay(90);assert.equal((await status()).split('|')[1],String(id),'click at frame '+frame);
   await render(key,selected,focus);page=selected;if(!page)lastHome=frame;play(fx,frame);dirty=true;
  }
  if(hovers.has(frame)){const [id,fx]=hovers.get(frame);await js('api("highlight",'+id+')');play(fx,frame);dirty=true;}
  const [x,y]=timeline(frame);const hidden=frame<88||frame>610;const cursor=hidden?'hidden':x+','+y;
  if(previous!==cursor){await js('Object.assign(document.getElementById("pointer").style,'+JSON.stringify({display:hidden?'none':'block',transform:'translate('+x+'px,'+y+'px)'})+')');previous=cursor;dirty=true;}
  if(!page){const t=(frame-lastHome)/30,u=Math.min(1,t/.65),e=u*u*(3-2*u);
   await js('api("meters",'+[e*(113346/200000),e*(8364/8417),(t/3.6)%1,(t/4.4+.35)%1].join(',')+')');dirty=true;}
  if(dirty||!buf){
   await call('Runtime.evaluate',{expression:'new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve)))',awaitPromise:true});
   const snap=await call('Page.captureScreenshot',{format:'png',fromSurface:true,clip:{x:0,y:0,width:1280,height:720,scale:1}});
   buf=Buffer.from(snap.data,'base64');
   if([0,10,40,150,323,500,566,586,640].includes(frame))fs.writeFileSync(path.join(fixture,'check'+frame+'.png'),buf);
  }
  if(!encoder.stdin.write(buf))await new Promise(r=>encoder.stdin.once('drain',r));
 }
 encoder.stdin.end();await finished;
 fs.writeFileSync(path.join(__dirname,'events.json'),JSON.stringify({fps:30,total,sound}));
 console.log('Captured',total,'frames and',sound.length,'sound cues with six verified clicks.');
 }finally{if(!encoder.stdin.writableEnded)encoder.kill();}

 }finally{if(ws)ws.close();chrome.kill();server.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});

