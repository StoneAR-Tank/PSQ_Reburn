// V5 first-cast bridge. Resolve current render geometry each tick, never keep
// the head mesh, never create a second one, never register a RaceMenu layer.
Geo* Aura51::surface54(Player* p,Node* root,unsigned region,float t){
    if(!p||!root||root!=p->Get3D(false)||!p->GetActorBase()||
       int(p->GetActorBase()->GetSex())!=1)return nullptr;
    Geo* candidate{};
    if(region==2){
        if(!FaceBoundary52::allowed(p))return nullptr;
        auto live=FaceBoundary52::source(p,FaceBoundary52::Part::kFace);
        if(!live.key.valid()||!live.mesh||live.mesh->GetAppCulled())return nullptr;
        candidate=live.mesh;
    }else{
        auto& b=p->GetBiped(false);
        if(!b||region>1)return nullptr;
        const unsigned slot=2+region;
        auto& entry=b->objects[slot];
        auto* armor=entry.item?entry.item->As<RE::TESObjectARMO>():nullptr;
        auto* model=entry.partClone.get();
        if(!armor||!model||model==root||model->GetAppCulled()||ownership.Contains(model))return nullptr;
        // The outgoing garment's embedded skin is used for seam fitting.
        // Wait for the actual skin, or a verified embedded incoming skin.
        if(armor!=p->GetSkin()&&(t<rc::score52::strip.end||reserved52::device(armor)))return nullptr;
        candidate=Cover52::choose(model,slot,false);
        if(!candidate||!Cover52::skinPart(candidate,slot))return nullptr;
    }
    if(ownership.Contains(candidate))return nullptr;
    auto* prop=candidate->GetGeometryRuntimeData().shaderProperty.get();
    if(!prop||!prop->material||!prop->AcceptsEffectData())return nullptr;
    // A generic clothing material must never become a projection target.
    using F=RE::BSShaderMaterial::Feature;
    auto feature=prop->material->GetFeature();
    if(region!=2&&feature!=F::kFaceGenRGBTint){
        auto* texture=prop->GetBaseTexture();
        if(!texture||!contains(texture->name.c_str(),region?"femalehands":"femalebody"))return nullptr;
    }
    return candidate;
}
