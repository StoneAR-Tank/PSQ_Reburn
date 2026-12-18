from pathlib import Path
import json
d=Path(__file__).resolve().parent
s=(d.parent/'psq-panel51/layout/test_movie.cjs').read_text('utf8')
s=s.replace("'../../psq-energybar-styles-20261023","'../psq-energybar-styles-20261023").replace("path.join(fixture,'fixture.swf')","path.join(__dirname,'variants',process.argv[2],'fixture.swf')")
a=s.index(' const tabs=');b=s.index('   await call(',a)
s=s[:a]+''' const tabs=["成长概览","变身设置","吸取设置","眷属信息","其他设置"].flatMap((label,i)=>["tab",309+152*i,21,145,43,[90,91,93,94,95][i],label,i===0?"active":""]);
 let ops=[];
 for(const [width,height] of [process.argv[2].split("x").map(Number)]){
'''+s[b:]
a=s.index('   const parts=');b=s.index('\n }\n }finally',a)
s=s[:a]+'''   const out=path.join(__dirname,'previews');
   async function shot(name){
      await delay(200);
      const r=await call('Page.captureScreenshot',{format:'png',clip:{x:0,y:0,width,height,scale:1}});
      fs.writeFileSync(path.join(out,process.argv[2]+'-'+name+'.png'),Buffer.from(r.data,'base64'));
   }
   await render([...views.home7,...tabs],0);
   await js('api("meters",0.57,0.99,0.45,0.6)');await shot('home');
   await click(70);await click(71);await click(72);
   await click(0);await render([...views.skills,...tabs],1);await click(0);
   await render([...views.home7,...tabs],0);await click(1);await render([...views.acquired,...tabs],2);await click(5);
   for(const [name,id] of [['gear',91],['drain',93],['roster',94],['other',95]]){
      await click(id);await render(settingViews[name],4);await shot(name);
   }
   await click(10);
   console.log('Verified '+process.argv[2]);
'''+s[b:]
(d/'render.cjs').write_text(s,'utf8')
