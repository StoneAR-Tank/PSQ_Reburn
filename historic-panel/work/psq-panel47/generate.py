from bridge import *
# Each generated callback receives its own ticket. No temporary MCM state or UI calls.
def enc(a):
 t,x=a
 if t==0:return b'\0'
 if t==1:return sym.ref(x)
 if t==2:return sym.literal(x)
 if t==3:return N(x)
 if t==4:return b'\4'+struct.pack('>f',x)
 return bytes((5,int(x)))
def static(name,ret,args):
 return b'\x19'+sym.ref('PSQPanel47')+sym.ref(name)+enc(ret)+N(len(args))+b''.join(map(enc,args))
T=(1,'request47');V=(1,'::nonevar');Z=(3,0);S=lambda x:(2,x)
def call(name,ret,args):return b'\x17'+sym.ref(name)+sym.ref('self')+enc(ret)+N(len(args))+b''.join(map(enc,args))
def transform(k,op,a,raw):
 if op=='parent' and k[1] in ('onoptionmenuopen','onoptionmenuaccept','onoptionhighlight'):return b'\0'
 if op=='eq' and k[1] in ('onoptionmenuopen','onoptionmenuaccept','onoptionhighlight') and a[-1][1] in ('BodySelectionOption','TransformBuffModeOption'):
  return raw[:-3]+N(701 if a[-1][1]=='BodySelectionOption' else 702)
 if op=='assign' and k==draw and a[0][1] in ('BodySelectionOption','TransformBuffModeOption'):return b'\0'
 if op!='method' or a[1]!=(1,'self'):return raw
 n=a[0][1].lower();r=a[2];args=a[3:]
 if k==draw and n=='addtoggleoptionst' and args[0]==S('HenshinSkin'):return call(cname(('','addtransformskincontrols')),V,[T])
 if n=='getstate':return static('Key',r,[T])
 if n=='showmessage':return static('Message',r,[T,*args[:1]])
 if n=='setinfotext':return static('Info',V,[T,args[0]])
 if n=='addtextoptionst' or n=='addmenuoptionst':return static('TextRow',V,[T,*args,S('menu' if 'menu' in n else 'text')])
 if n in ('addtextoption','addmenuoption'):
  label,val,flags=args;key='BodySelection' if label==S('$PSQ_TransformBodySelection') else 'TransformBuffMode' if n=='addmenuoption' else 'ArmorCurrent'
  return static('TextRow',V,[T,S(key),label,val,flags,S('menu' if n=='addmenuoption' else 'read')])
 if n=='addslideroptionst':return static('SliderRow',V,[T,*args])
 if n=='addtoggleoptionst':return static('ToggleRow',V,[T,*args])
 if n=='addcoloroptionst':return static('ColorRow',V,[T,*args])
 if n=='setmenudialogoptions':return static('Choices',V,[T,args[0]])
 if n in ('setmenudialogdefaultindex','setmenudialogstartindex','setcolordialogdefaultcolor','setcolordialogstartcolor'):return static('DialogInt',V,[T,S('default' if 'default' in n else 'start'),args[0]])
 if n in ('setsliderdialogdefaultvalue','setsliderdialogstartvalue','setsliderdialoginterval'):return static('DialogFloat',V,[T,S('start' if 'start' in n else 'default' if 'default' in n else 'step'),args[0]])
 if n=='setsliderdialogrange':return static('Range',V,[T,*args])
 if n in taps:return b'\0'
 dest=('',n)
 if dest in clones:return call(cname(dest),r,[T,*args])
 return raw
def function(k):
 f=fs[k];name,ret,flags,args,local,la,ca,ops=body(k)
 ops=page if k==draw else ops
 # New callbacks have independent instruction indices. Trim unreachable legacy entry blocks.
 from lower import reachable
 keep=sorted(reachable(ops)); remap={pc:i for i,pc in enumerate(keep)};remap[len(ops)]=len(keep)
 instr=[]
 for i in keep:
  op,a,raw=ops[i]
  if op.startswith('jmp'):out=raw[:-5]+N(remap[i+a[-1][1]]-remap[i])
  else:out=transform(k,op,a,raw)
  instr.append(out)
 # Guard resumed frames from a closed panel before touching a setting.
 guard=static('Valid',(1,'active47'),[T])
 default=b'\0' if ret=='none' else enc((5,False)) if ret=='bool' else enc(Z)
 prologue=[guard,b'\x15'+sym.ref('active47')+N(2),b'\x1a'+default]
 if k==draw:args=[]
 args=[('request47','int'),*args]
 local=[*local,('active47','bool')]
 return sym.index(cname(k))+sym.index(ret)+sym.index('')+bytes(5)+U(len(args))+b''.join(sym.index(n)+sym.index(t) for n,t in args)+U(len(local))+b''.join(sym.index(n)+sym.index(t) for n,t in local)+U(len(instr)+3)+b''.join(prologue+instr)
def make():
 extra=[function(k) for k in sorted(clones)]
 obj,=p['objects'];states=[]
 for st in obj['states']:
  funcs=[]
  for f in st['functions']:
   name=p['strings'][f['name']].decode().lower();raw=blob[f['start']:f['end']]
   if p['strings'][st['name']]==b'' and name in ('onconfiginit','getversion'):
    ops=body(('',name))[-1];prefix=raw[:len(raw)-sum(len(o[2]) for o in ops)];out=[]
    for op,a,bytes_ in ops:
     if name=='getversion':
      assert a==[(3,152)];bytes_=bytes_[:1]+N(153)
     elif op=='create':
      assert a[-1]==(3,11);bytes_=bytes_[:-5]+N(10)
     elif op=='set' and a[-1]==S('$PSQ_Page5'):bytes_=b'\0';removed=a[1][1]
     elif op=='set' and 'removed' in locals() and a[1][1]>removed:bytes_=bytes_[:4]+N(a[1][1]-1)+bytes_[9:]
     out.append(bytes_)
    raw=prefix+b''.join(out)
   funcs.append(raw)
  if p['strings'][st['name']]==b'':funcs+=extra
  states.append(U(st['name'])+U(len(funcs))+b''.join(funcs))
 data=blob[obj['body']:obj['states_start']]+U(len(states))+b''.join(states)
 new=blob[:p['strings_start']]+U(len(sym.strings))+b''.join(U(len(x))+x for x in sym.strings)+blob[p['debug_start']:obj['sizepos']]+struct.pack(obj['size_endian']+'I',len(data)+obj['size_delta'])+data
 q=parse(new);fq=functions(q);assert v.schema(p)[0]==v.schema(q)[0]
 for k,f in fs.items():
  if k not in [('','getversion'),('','onconfiginit')]:
   fn=fq[k];assert new[fn['start']:fn['end']]==blob[f['start']:f['end']]
 for k in clones:
  fn=fq['',cname(k).lower()];ops=decode(q,fn)[-1]
  assert all(not (op=='method' and a[1]==(1,'self') and (a[0][1].lower() in taps or ('',a[0][1].lower()) in clones)) for op,a,_ in ops)
  from lower import reachable
  reachable(ops)
 init=decode(q,fq['','onconfiginit'])[-1]
 assert [a[1][1] for op,a,_ in init if op=='set']==list(range(10))
 (d/'payload/scripts/playersuccubusmenu.pex').write_bytes(new)
 rules=[]
 for key,events in bindings.items():
  def target(ev):return cname(events[ev]) if ev in events else ''
  if key=='HenshinCaution':events['commit']=events['info']
  rules.append('{'+','.join(json.dumps(x) for x in (key,target('open'),target('commit'),target('info')))+'}')
 (d/'native/PanelRoutes47.inc').write_text(',\n'.join(rules),'utf8')
 # Translate exactly the same labels and dynamic option strings as the Chinese MCM.
 src=(v.live/'interface/translations/psq playersuccubusquest_chinese.txt').read_text('utf-16')
 translations={a:b for line in src.splitlines() if '\t' in line for a,b in [line.split('\t',1)]}
 (d/'native/PanelStrings47.inc').write_text(',\n'.join('{'+json.dumps(k,ensure_ascii=False)+','+json.dumps(val,ensure_ascii=False)+'}' for k,val in translations.items() if k.startswith('$')),'utf8')
 print('Saved',len(clones),'ticketed adapters;',len(entries),'setting routes.')
if __name__=='__main__':make()
