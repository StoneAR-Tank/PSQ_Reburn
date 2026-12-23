// Use the same RaceMenu key and cleanup ledger as the enter and exit scale pass.
Task MenuBodyScale04(Job& j){
    if(!j.flag("IsHenshined") || (j.menuPart!=0 && j.menuPart!=1) ||
       !std::isfinite(j.ratio) || j.ratio<=0.f)co_return 0;
    const bool hips=j.menuPart==1;
    if(MenuShapeSlider(nullptr,j.quest,String(hips?"SuccubusButt":"SuccubusHeight"),j.ratio,j.owner,j.epoch,true)!=2)
        co_return 0;
    if(!external33::HasNiOverride(nullptr))co_return 4;
    const bool neutral=j.ratio==1.f;
    const unsigned begin=hips?1u:0u,end=hips?3u:1u;
    if(!neutral){
        auto* root=j.actor->Get3D(false);
        if(!root)co_return 4;
        for(unsigned i=begin;i<end;++i)
            if(!root->GetObjectByName(String(scaleNodes41[i])))co_return 4;
    }
    bool confirmed=true;
    const String key("PSQ");
    for(unsigned i=begin;i<end;++i){
        const String node(scaleNodes41[i]);
        for(unsigned view=0;view<2;++view){
            const unsigned index=2*i+view,bit=1u<<index;
            const bool first=view==0;
            scaleHints49[index]={};
            int stamp;
            {
                std::scoped_lock lock(exit41::lock);
                exit41::scales.add(bit);
                stamp=exit41::scales.version;
            }
            if(neutral){
                const auto removed=co_await j.global("NiOverride","RemoveNodeTransformScale",j.ref(),first,true,node,key);
                if(!removed.IsBool())co_return 4;
            }else{
                co_await j.global("NiOverride","AddNodeTransformScale",j.ref(),first,true,node,key,j.ratio);
            }
            auto* root=j.actor->Get3D(first);
            if(root && root->GetObjectByName(node))
                co_await j.global("NiOverride","UpdateNodeTransform",j.ref(),first,true,node);
            if(neutral){
                const auto present=co_await j.global("NiOverride","HasNodeTransformScale",j.ref(),first,true,node,key);
                if(!present.IsBool() || present.GetBool()){confirmed=false;continue;}
                std::scoped_lock lock(exit41::lock);
                exit41::scales.finish(bit,stamp);
            }else if(!first){
                const auto applied=co_await j.global("NiOverride","GetNodeTransformScale",j.ref(),false,true,node,key);
                confirmed=confirmed && applied.IsFloat() && std::abs(applied.GetFloat()-j.ratio)<0.0001f;
            }
        }
    }
    co_return confirmed?1:4;
}
