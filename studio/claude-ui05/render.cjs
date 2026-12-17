// Render fixture views of a preview movie in Ruffle (headless Chrome).
// usage: node render.cjs <label> <WxH> [view,...]
const fs=require('node:fs'),path=require('node:path'),os=require('node:os'),url=require('node:url');
const {spawn}=require('node:child_process');
const label=process.argv[2],size=process.argv[3]||'1920x1080';
const [width,height]=size.split('x').map(Number);
const views=JSON.parse(fs.readFileSync(path.join(__dirname,'views.json'),'utf8'));
const only=process.argv[4]?process.argv[4].split(','):Object.keys(views);
const ruffle=url.pathToFileURL(path.resolve(__dirname,'../psq-energybar-styles-20261023/swf/ruffle/package/ruffle.js')).href;
const page=path.join(__dirname,'render-'+label+'.html');
fs.writeFileSync(page,`<style>*{margin:0}ruffle-player{width:100vw;height:100vh;display:block}</style><script src="${ruffle}"></script><script>
onload=async()=>{try{const p=RufflePlayer.newest().createPlayer();document.body.appendChild(p);
await p.ruffle().load({url:"preview-${label}.swf",allowScriptAccess:true,autoplay:"on",unmuteOverlay:"hidden",letterbox:"off",scale:"exactFit"});
window.api=(n,...a)=>p.ruffle().callExternalInterface(n,...a);}catch(e){window.movieError=String(e);}};</script>`);
const delay=ms=>new Promise(r=>setTimeout(r,ms));
(async()=>{
 const profile=fs.mkdtempSync(path.join(os.tmpdir(),'psq-ui05-'));
 const chrome=spawn('PROGRAM_FILES/Google/Chrome/Application/chrome.exe',['--headless=new','--no-sandbox','--allow-file-access-from-files','--remote-debugging-pipe','--no-first-run','--disable-extensions','--enable-unsafe-swiftshader','--user-data-dir='+profile,'about:blank'],{windowsHide:true,stdio:['ignore','ignore','ignore','pipe','pipe']});
 let session,pending='',seq=0;const replies=new Map();
 chrome.stdio[4].on('data',d=>{pending+=d.toString();for(let at;(at=pending.indexOf('\0'))>=0;){const m=JSON.parse(pending.slice(0,at));pending=pending.slice(at+1);const r=replies.get(m.id);if(r){replies.delete(m.id);m.error?r[1](Error(m.error.message)):r[0](m.result);}}});
 const send=(method,params={})=>new Promise((res,rej)=>{const id=++seq;replies.set(id,[res,rej]);chrome.stdio[3].write(JSON.stringify({id,method,params,sessionId:session})+'\0');});
 const call=(m,p)=>Promise.race([send(m,p),delay(20000).then(()=>{throw Error(m+' timed out')})]);
 try{
  const t=await call('Target.getTargets');
  session=(await call('Target.attachToTarget',{targetId:t.targetInfos.find(x=>x.type==='page').targetId,flatten:true})).sessionId;
  const js=async e=>{const r=await call('Runtime.evaluate',{expression:e,returnByValue:true});if(r.exceptionDetails)throw Error(r.exceptionDetails.exception?.description);return r.result.value;};
  await call('Page.navigate',{url:url.pathToFileURL(page).href});
  await call('Emulation.setDeviceMetricsOverride',{width,height,deviceScaleFactor:1,mobile:false});
  let ok;for(let i=0;i<150&&!ok;i++){await delay(200);try{ok=await js('window.api?.("probe")');}catch{}}
  if(!ok)throw Error('movie not ready '+await js('window.movieError'));
  for(const name of only){
    const [pg,ops,focus]=views[name];
    await js('api("paint",[],9,'+(width/height)+',-1)');
    const r=await js('api("paint",'+JSON.stringify(ops)+','+pg+','+(width/height)+','+focus+')');
    await delay(900);
    const shot=await call('Page.captureScreenshot',{format:'png'});
    fs.writeFileSync(path.join(__dirname,'shots',label+'-'+name+'.png'),Buffer.from(shot.data,'base64'));
    console.log(name,r,await js('api("dbg")'));
    if(process.env.WHEEL){for(const dy of [120,120,-120]){await call('Input.dispatchMouseEvent',{type:'mouseWheel',x:width/2,y:height/2,deltaX:0,deltaY:dy});await delay(150);}console.log('wheel test (expect 1 = two down, one up):',await js('api("dbg")'));}
  }
 }finally{chrome.kill();}
})().catch(e=>{console.error(e);process.exitCode=1;});
