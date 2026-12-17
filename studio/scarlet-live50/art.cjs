/* Rasterize only the non-interactive artwork from the accepted local design.
   Controls and live text are drawn separately by ActionScript. */
const session=require('../scarlet-local50/browser.cjs'),fs=require('node:fs');
fs.mkdirSync('art',{recursive:true});
session('../../outputs/PSQ-Scarlet-Sigil-UI/PSQ-Scarlet-Sigil.html',async({js,c,delay})=>{
  await c('Emulation.setDefaultBackgroundColorOverride',{color:{r:0,g:0,b:0,a:0}});
  const el=async(expression,x,y,width,height,scale=2)=>{
    const result=await js(expression);
    await delay(120);
    return Buffer.from((await c('Page.captureScreenshot',{format:'png',clip:{x,y,width,height,scale}})).data,'base64');
  };
  const init=await js("(()=>{const root=document.documentElement;root.style.cssText+=';font-size:14.2px!important;background:none!important';document.body.style.cssText='background:none!important';let s=document.createElement('style');s.innerText='*,*:before,*:after{animation:none!important;transition:none!important} #shell>*:not(.defs){visibility:hidden} #shell{background:none;box-shadow:none}#frameArt{visibility:visible!important;position:absolute;left:0;top:0;width:1280px;height:720px;display:block}';document.head.append(s);let box=document.createElement('div');box.id='frameArt';document.getElementById('shell').append(box);window.fillArt=(markup)=>{box.innerHTML=markup;return box.querySelectorAll('button,input').length};return [document.querySelector('.brand').innerText,box.getBoundingClientRect().x]})()");
  console.log('Frame',init);
  for(const [name,expr,width,height,scale] of [
    ['sgInscription',"fillArt('<div style=\"position:absolute;left:8px;top:5px\">'+document.querySelector('#mast .brand').outerHTML+'</div>')",239,77,3],
    ['sgSky',"fillArt('<div id=\"mast\" style=\"width:1280px;height:77px\"></div>')",1280,77,1.5],
    ['sgPage',"fillArt('<div class=\"sheet\" style=\"position:absolute;left:5px;top:5px;width:650px;height:572px\">'+corners()+'</div>')",660,582,1.5],
    ['sgAura',"fillArt('<div class=\"doll\" style=\"width:572px;height:572px;position:absolute;left:0;top:0;background:none\"><div class=\"aura\"></div>'+orbit+'</div>')",572,572,1.5],
    ['sgFigure',"fillArt('<div style=\"position:absolute;width:400px;height:572px\">'+img('psqTransform_portrait','portrait')+'</div>');hydrate(document.getElementById('frameArt'));true",400,572,1.5],
    ['sgOrnament',"fillArt('<div style=\"position:absolute;left:6px;top:6px\">'+use('ornament')+'</div>')",126,32,2]
  ]){
    let data=await el(expr,0,0,width,height,scale);
    fs.writeFileSync('art/'+name+'.png',data);console.log(name,data.length);
  }

  await js("(()=>{let s=document.createElement('style');s.textContent='#frameArt .inkGlyph{display:block;position:absolute;width:202px;height:202px;top:9px;left:9px;--ink:#fff;--op:1;filter:none!important}';document.head.append(s);return true})()");
  // 1..18 are abdominal designs, 20..23 are the original body/face/hands/feet.
  for(const id of [...Array.from({length:18},(_,i)=>i+1),20,21,22,23]){
    const expr=id<20?'fillArt(regionArt(inkRegions[0],'+(id-1)+'))':'fillArt(regionArt(inkRegions['+(id-19)+'],0))';
    const data=await el(expr,0,0,220,220,1);
    if(data.length<1200)throw Error('Missing mark '+id);
    fs.writeFileSync('art/sgMark'+id+'.png',data);
  }

},1280,720).catch(e=>{console.error(e);process.exitCode=1});
