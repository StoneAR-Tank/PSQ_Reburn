from movies import *
aux=BASE/'test/scripts/frame_1/DoAction.as'
act=D/'testcompile/scripts/frame_1/DoAction.as';act.parent.mkdir(parents=True,exist_ok=True)
act.write_text(aux.read_text('utf8')+"""
function mark(){for(var k in cached)cached[k].mc.marked=true;}
function kept(){var s="";for(var k in cached)if(cached[k].mc.marked)s+=k+"|";return s;}
function downId(){return _root.pressID;}
api.addCallback("mark",_root,mark);api.addCallback("kept",_root,kept);api.addCallback("downId",_root,downId);
""",'utf8')
ff('-importScript',BASE/'test/aux.swf',D/'aux.swf',D/'testcompile')
extra,=[v for _,c,v in records(unpack((D/'aux.swf').read_bytes())) if c==12]
for p in D.glob('*/*/panel.swf'):
 src=p.read_bytes();raw=unpack(src);at,=[i for i,c,v in records(raw) if c==1]
 p.with_name('fixture.swf').write_bytes(pack(src[3],raw[:at]+tag(12,extra)+raw[at:]))
s=(W/'psq-panel63/render.cjs').read_text('utf8').replace("path.join(__dirname,'test')","path.join(__dirname,'../psq-panel63/test')").replace("'variants',process.argv[2]","process.argv[3],process.argv[2]")
a=s.index('   async function shot');b=s.index('   await render',a);s=s[:a]+'   async function shot(){await delay(60);}\n'+s[b:]
s=s.replace("   console.log('Verified", """   const two=['option',90,150,350,35,200,'A','On','option',90,210,350,35,201,'B','Off'];
   await render(two,4);await js('api("mark")');two[7]='Off';await render(two,4);
   const kept=await js('api("kept")');assert(kept.includes('_201|') && !kept.includes('_200|'),kept);
   let x=200*width/1280,y=165*height/720;
   for(const type of ['mouseMoved','mousePressed'])await call('Input.dispatchMouseEvent',{type,x,y,button:type==='mousePressed'?'left':'none',buttons:type==='mousePressed'?1:0,clickCount:1});
   await delay(100);assert.equal(await js('api("downId")'),200);
   await call('Input.dispatchMouseEvent',{type:'mouseMoved',x:2,y:2,buttons:1});await delay(60);
   await call('Input.dispatchMouseEvent',{type:'mouseReleased',x:2,y:2,button:'left',clickCount:1});await delay(60);
   assert.notEqual((await status()).split('|')[1],'200');
   console.log('Verified""")
(D/'render.cjs').write_text(s,'utf8')
