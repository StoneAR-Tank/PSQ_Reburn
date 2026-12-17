const fs=require('node:fs'),path=require('node:path'),url=require('node:url'),{spawn}=require('node:child_process');
const delay=ms=>new Promise(r=>setTimeout(r,ms));
async function session(f,work,w=1440,h=900){
 const temp=fs.mkdtempSync(path.join(require('node:os').tmpdir(),'PSQ-Offline-demo-'));
 const chrome=spawn('PROGRAM_FILES/Google/Chrome/Application/chrome.exe',['--headless=new','--allow-file-access-from-files','--enable-unsafe-swiftshader','--no-first-run','--disable-extensions','--disable-sync','--disable-background-networking','--disable-component-update','--disable-default-apps','--no-default-browser-check','--mute-audio','--remote-debugging-pipe','--user-data-dir='+temp,'about:blank'],{windowsHide:true,stdio:['ignore','ignore','pipe','pipe','pipe']});
 let buf='',sid,seq=0,exit,errors=[],requests=[];
 const q=new Map();
 chrome.stderr.on('data',d=>{if(process.env.PSQ_DEBUG)console.log(String(d))});
 chrome.on('exit',code=>{exit=code;for(let [_,r] of q)r[1](Error('Chrome exit '+code))});
 chrome.stdio[4].on('data',d=>{buf+=d.toString();for(let k;(k=buf.indexOf('\0'))>=0;){
  const m=JSON.parse(buf.slice(0,k));buf=buf.slice(k+1);
  if(m.method==='Runtime.exceptionThrown')errors.push(m.params.exceptionDetails.exception?.description||m.params.exceptionDetails.text);
  if(m.method==='Network.requestWillBeSent'&&/^https?:/.test(m.params.request.url))requests.push(m.params.request.url);
  const r=q.get(m.id);if(r){q.delete(m.id);m.error?r[1](Error(m.error.message)):r[0](m.result)}
 }});
 const c=(method,params={})=>new Promise((resolve,reject)=>{
  if(exit!==undefined)return reject(Error('browser stopped'));
  const id=++seq,t=setTimeout(()=>{q.delete(id);reject(Error('timeout '+method))},18000);
  q.set(id,[v=>{clearTimeout(t);resolve(v)},e=>{clearTimeout(t);reject(e)}]);
  chrome.stdio[3].write(JSON.stringify({id,method,params,sessionId:sid})+'\0')
 });
 const js=async expression=>{const r=await c('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true});if(r.exceptionDetails)throw Error(r.exceptionDetails.exception?.description||r.exceptionDetails.text);return r.result.value};
 const size=(width,height)=>c('Emulation.setDeviceMetricsOverride',{width,height,deviceScaleFactor:1,mobile:false});
 const snap=async (dest,scale=1)=>{const [width,height]=await js('[innerWidth,innerHeight]');const shot=await c('Page.captureScreenshot',{...(dest.endsWith('.webp')?{format:'webp',quality:93}:{format:'png'}),clip:{x:0,y:0,width,height,scale}});fs.writeFileSync(dest,Buffer.from(shot.data,'base64'))};
 try{
  const t=(await c('Target.getTargets')).targetInfos.find(x=>x.type==='page');
  sid=(await c('Target.attachToTarget',{targetId:t.targetId,flatten:true})).sessionId;
  await c('Runtime.enable');await c('Network.enable');await c('Page.enable');await size(w,h);
  await c('Page.navigate',{url:url.pathToFileURL(path.resolve(f)).href});
  for(let i=0;i<60;i++){await delay(80);if(await js('document.readyState==="complete"&&location.protocol==="file:"'))break;}
  await js('document.fonts.ready.then(()=>true)');await delay(320);
  await work({c,js,size,snap,delay,errors,requests});
  if(errors.length||requests.length)throw Error(JSON.stringify({errors,requests}));
 }finally{if(errors.length)console.log(errors);await c('Browser.close').catch(()=>{});}
}
module.exports=session;
if(require.main===module)session(process.argv[2]||'art.html',async({snap})=>snap(process.argv[3]||'art.png'),Number(process.argv[4])||1420,Number(process.argv[5])||1270).catch(e=>{console.error(e);process.exitCode=1});
