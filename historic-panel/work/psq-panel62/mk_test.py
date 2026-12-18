from probe import *
old=(d.parent/'psq-settings59/test_settings.cpp').read_text('utf8')
s=old.replace('unsigned owner{};std::string member;','unsigned owner{};std::string member;int settingsCategory=-1;')
a=s.index(' for(int tab:');b=s.index(' panel46::Report',a)
p=parse((v.live/'scripts/playersuccubusmenu.pex').read_bytes())
rows=[]
for op,args,_ in decode(p,functions(p)['','panel57_other'])[-1]:
 if op=='static' and args[1][1].lower() in ('textrow','togglerow','sliderrow','colorrow'):
  key=args[4][1];rows.append('{"'+key.lower()+'","'+('read' if key=='Header' else 'toggle')+'","不同译名","",'+('1' if key=='Header' else '0')+'}')
assert len(rows)==53
s=s[:a]+''' ui.enter(4);
 transform47::queued->rows={'''+','.join(rows)+'''};
 ui.poll();
 const int expected[]{15,14,15};
 std::set<std::string> seen;
 for(int group=0;group<3;group++){
   ui.choose(group);int count=0;auto rows=ui.filtered();
   for(auto* r:rows)if(r->key!="Header"){assert(seen.insert(r->key).second);count++;}
   assert(count==expected[group]);std::vector<panel46::Op> ops;ui.paint(ops);
   assert(std::count_if(ops.begin(),ops.end(),[](auto& x){return x.kind=="head";})>0);
 }
 assert(seen.size()==44);
'''+s[b:]
(d/'test_settings.cpp').write_text('#include <set>\n'+s,'utf8')
