from pathlib import Path
import shutil
d=Path(__file__).resolve().parent
old=d.parent/'psq-panel60'
s=(old/'renderer.as').read_text('utf8')
s=s[:s.index('function upgradeIcon')]+(d/'style.as').read_text('utf-8-sig')+'\n'+s[s.index('function footer()'):]
s=s.replace('upgradeIcon(c,id,x,y,w,h);','upgradeIcon(c,id,x,y,w,h,Number(a));').replace('purchaseSheet(c,x,y,w,h);','purchaseSheet(c,x,y,w,h,Number(a));')
a=s.index('        surface(c,38');b=s.index('    for(var i=0;i<ops',a)
s=s[:a]+'''        box(c,50*layoutX,103*layoutY,388*layoutX,545*layoutY,0x2F2231,48);
        line(c,438*layoutX,115*layoutY,438*layoutX,640*layoutY,0x987482,49);
        line(c,846*layoutX,115*layoutY,846*layoutX,640*layoutY,0x987482,35);
    }else{box(c,38*layoutX,96*layoutY,1204*layoutX,552*layoutY,0x2B202D,50);}
'''+s[b:]
s=s.replace('else if(k=="swatch")','''else if(k=="centerSmall")textAt(c,a,x,y,w,17,muted,"center");
        else if(k=="gainHero")textAt(c,a,x,y,w,58,0xF0C9BA,"center");
        else if(k=="rankTitle")textAt(c,a,x,y,w,35,ivory,"center");
        else if(k=="skillTrack"){box(c,x,y,w,h,0x4D3846,100);box(c,x,y,w*Number(a),h,0xB98894,100);}
        else if(k=="swatch")''')
s=s.replace('var emblem=c.attachMovie','var cr=Math.min(w,h)/2;var ex=x+w/2;var ey=y+h/2;orbit(c,ex,ey,cr+8,-80,64);orbit(c,ex,ey,cr+8,90,242);orbit(c,ex,ey,cr+13,128,204);diamond(c,ex,ey-cr-8,3,0xCEA399);var emblem=c.attachMovie').replace('emblem._x=x;emblem._y=y;','emblem._x=ex-cr;emblem._y=ey-cr;')
s=s.replace('0x19161E','0x1A151D').replace('0x221E26','0x241A25')
s=s.replace('k=="tab"?(b=="active"?0x714557:0x342C38):(b=="◆"?0x503547:0x352C39),100','k=="tab"?0x785265:(b=="◆"?0x624554:0x55404E),id==74?2:(b=="active"||b=="◆"?48:21)')
s=s.replace('0xF6ACC5','0xDFB8A7').replace('0xF2AAC2','0xE2B2BA')
s=s.replace('box(slot,0,0,w,h,0x503544,100);box(slot,0,0,3,h,0xC787A0,100);','''if(id==73){slot.beginFill(0xE1B3AC,100);slot.moveTo(9,0);slot.lineTo(w,0);slot.lineTo(w,h-9);slot.lineTo(w-9,h);slot.lineTo(0,h);slot.lineTo(0,9);slot.lineTo(9,0);slot.endFill();line(slot,17,h/2,21,h/2+4,0x39242F,100);line(slot,21,h/2+4,29,h/2-5,0x39242F,100);}
    else{box(slot,0,0,w,h,0x58404F,48);line(slot,0,h-1,w,h-1,0xB18A93,68);}''').replace('textAt(slot,a,14,(h-24)/2,w-61,17,ivory);','if(id==73)textAt(slot,a,32,(h-24)/2,w-44,18,0x30212B,"center");else textAt(slot,a,14,(h-24)/2,w-61,17,ivory);')
(d/'renderer.as').write_text(s,'utf8')
s=(old/'build_icons.py').read_text('utf8')
(d/'build_movie.py').write_text(s[:s.index('s=(D.parent')]+"s=(D/'renderer.as').read_text('utf8')\n"+s[s.index('def build(profile):'):],'utf8')
s=(old/'stage.py').read_text('utf8')
s=s[:s.index('old=json.loads')]+ "old=json.loads((d.parent/'psq-panel60/install-plan.json').read_bytes())\n"+s[s.index('expected='):]
(d/'stage.py').write_text(s.replace('psq-panel59-design/manifest','psq-panel60/manifest').replace('0x0100003c','0x0100003d'),'utf8')
s=(old/'render.cjs').read_text('utf8')
s=s.replace("   console.log('Verified", """   for(const [name,id] of [['gear',91],['drain',93],['roster',94],['other',95]]){await click(id);await render(settingViews[name],4);await shot(name);}
   console.log('Verified""")
(d/'render.cjs').write_text(s,'utf8')
shutil.copy2(old/'test/settings.json',d/'test/settings.json')
