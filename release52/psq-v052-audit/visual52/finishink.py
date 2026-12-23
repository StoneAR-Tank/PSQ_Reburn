from pathlib import Path
def change(p,*pairs):
 p=Path('src52')/p
 s=p.read_bytes()
 for a,b in pairs:
  def enc(t):return t.replace('\n','\r\n').encode()
  assert enc(a) in s,a
  s=s.replace(enc(a),enc(b))
 p.write_bytes(s)
change('main/native/ScarletRender.inc',('std::string state,nodes;int limit;','std::string state,nodes;'),('nodes=appearance22::tattooNodes;limit=appearance22::bodySlotLimit;','nodes=appearance22::tattooNodes;'),('return psq::paneltext::Resolve("$PSQPanel_Ink"+state)+(state=="Full" && limit>=0?std::format(" (0/{})",limit):"");','return psq::paneltext::Resolve("$PSQPanel_Ink"+state)+(state=="Full" && !nodes.empty()?" · "+nodes:"");'))
change('main/native/TattooPaint22.inc',('bodySlotLimit=pass.body.limit;', '''// Do not present a failed hand/face/foot allocation as body exhaustion.
        bodySlotLimit=(pass.selectedMissing || (pass.regions.unavailableSlots&1u))?pass.body.limit:-1;'''),
('if(!missingAsset && !pass.regions.failedDraws){','if(!missingAsset && !pass.regions.failedDraws){'),
('if(!psq::tattoo::sameTexture(current.GetString(),texture))co_return -1;\n            for(unsigned i=0;i<4;++i)changed|=(co_await update(attributes[i+1],values[i]))>0;', '''if(!current.IsString() || !psq::tattoo::sameTexture(current.GetString(),texture))co_return -1;
            for(unsigned i=0;i<4;++i){
                auto owner=co_await read(attributes[0]);
                if(!owner.IsString() || !psq::tattoo::sameTexture(owner.GetString(),texture))co_return -1;
                changed|=(co_await update(attributes[i+1],values[i]))>0;
            }'''),
('if(mask.GetSInt() & (1<<i)){\n            PaintPass40::Scope','''if(mask.GetSInt() & (1<<i)){
            auto owner=co_await read(attributes[0]);
            if(!owner.IsString() || !psq::tattoo::sameTexture(owner.GetString(),texture))co_return -1;
            PaintPass40::Scope'''))
change('lab/current/overlay-test.cpp',('bool explicitTx=false,model=true;', 'bool explicitTx=false,model=true,takeover=false;'),('if(lookup==Hole::reject)', '''if(takeover)nio[{true,std::format("Body [Ovl{}]",slot),9}]=Text("Player/late.dds");
        if(lookup==Hole::reject)'''),('    late.explicitTx=false;','''    late.explicitTx=false;
    late.takeover=true;
    assert(tested.update(attributes[0],ink,&empty,false,"Body",4).await_resume()==-1 && late.writes.empty());
    assert(tested.read(attributes[0]).str=="Player/late.dds");
    late.takeover=false;late.nio.clear();
    MountRetry retry;
    assert(retry.delay(true,true)==250 && retry.delay(false,true)==0);
    assert(retry.fire(0) && retry.delay(false,true)==500);
    assert(retry.fire(0) && retry.delay(false,true)==1000);
    assert(retry.fire(0) && retry.delay(false,true)==0);
    retry.cancel();assert(!retry.fire(0));'''))
