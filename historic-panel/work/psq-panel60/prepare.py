from pathlib import Path
d=Path(__file__).resolve().parent
old=d.parent/'psq-panel59-design'
s=(old/'design.py').read_text('utf8')
s=s[:s.index('s=(BASE')]+"""s=(D.parent/'psq-panel59-design/renderer.as').read_text('utf8')
s=s.replace('function footer()', (D/'icons.as').read_text('utf8')+'\\nfunction footer()')
s=s.replace('else if(k=="swatch")','else if(k=="upgradeIcon")upgradeIcon(c,id,x,y,w,h);\\n        else if(k=="purchaseSheet")purchaseSheet(c,x,y,w,h);\\n        else if(k=="swatch")')
"""+s[s.index("(D/'renderer.as')"):]
(d/'build_icons.py').write_text(s,'utf8')
s=(old/'home.cpp').read_text('utf8')
s=s.replace('for(auto& op:layout(r,s)){','auto ops=layout(r,s);if(key.starts_with("purchase"))purchaseDialog(ops,r,key.back()-48);for(auto& op:ops){').replace('assert(buttons==s.buttons());','if(!key.starts_with("purchase"))assert(buttons==s.buttons());').replace('r.rank=7;assert','r.rank=7;for(int i=1;i<=3;++i)emit("purchase"+std::to_string(i));assert')
(d/'home.cpp').write_text(s,'utf8')
s=(old/'render.cjs').read_text('utf8').replace("'button','range'","'button','upgradeIcon','range'")
a=s.index('   await click(70);');b=s.index("   console.log('Verified",a)
s=s[:a]+'''   for(let choice=1;choice<=3;choice++){
      await click(69+choice);
      const rows=views['purchase'+choice];const first=rows.indexOf('purchaseSheet');
      await render([...rows.slice(0,first),...tabs,...rows.slice(first)],0);
      if(choice==2)await shot('confirm');
      await click(choice==2?73:74);
      await render([...views.home7,...tabs],0);
   }
'''+s[b:]
(d/'render.cjs').write_text(s,'utf8')
