from pathlib import Path
w=Path(__file__).resolve().parent
s=(w.parent/'ironpanel037/movies.py').read_text('utf8')
a=s.index(' colors=dict');b=s.index(' src.write_text',a)
s=s[:a]+''' a=s.index('function sigil(');b=s.index('function purchaseSheet(',a)
 s=s[:a]+(w/'engraving.as').read_text('utf-8-sig')+s[b:]
 # Confirmation uses a double rule and an inset seal. Keep click bounds full width.
 a=s.index('    if(id==73){slot.beginFill');b=s.index('    else{',a)
 s=s[:a]+\'''    if(id==73){box(slot,0,0,w,h,0x292E2C,100);line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);diamond(slot,18,h/2,5,0xB8AB8C);diamond(slot,18,h/2,2,0x303631);}
\'''+s[b:]
 s=s.replace('0x30212B,"center"','ivory,"center"')
 marker='    if(k=="option")box(slot,0,h-1,w,1,0xB28C9C,26);'
 assert marker in s
 s=s.replace(marker,marker+\'''\n    if(id==81){line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);}\n\''')
 s=s.replace('if(k=="tab" && b=="active")box(slot,0,h-3,w,3,0xDFB8A7,100);','if(k=="tab" && b=="active"){line(slot,5,h-2,w/2-6,h-2,0xBAAC92,90);line(slot,w/2+6,h-2,w-5,h-2,0xBAAC92,90);diamond(slot,w/2,h-3,3,0xDDD1B9);}')
'''+s[b:];s=s.replace("b'dragonSoul' in main","b'engravedKey' in main")
(w/'movies.py').write_text(s,'utf8')
