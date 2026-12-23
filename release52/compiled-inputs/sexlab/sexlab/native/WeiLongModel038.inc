namespace weilong {
RE::TESObjectARMA* copyPrivateAddon(RE::TESObjectARMA* source,unsigned offset){
    if(!source)return nullptr;
    const auto id=source->GetLocalFormID();
    if(id>=0x1000 || form<RE::TESObjectARMA>(id,plugin)!=source)return source;
    auto* dest=form<RE::TESObjectARMA>(offset+id);
    if(!dest)return source;
    static std::unordered_set<RE::TESObjectARMA*> initialized;
    if(initialized.contains(dest))return dest;
    auto* path=dest->bipedModels[standalone53::female].GetModel();
    if(!path || !*path)return source;
    std::string model(path);
    auto* fp=source->bipedModel1stPersons[standalone53::female].GetModel();
    standalone53::AddonSpec spec{};
    spec.weight=-1;
    spec.slots=dest->GetSlotMask().underlying();
    standalone53::CopyAddon(*dest,*source,spec,model,fp?fp:"");
    initialized.insert(dest);
    return dest;
}
RE::TESObjectARMA* transformAddon(RE::TESObjectARMA* source){return copyPrivateAddon(source,0xd000);}
void prepareCrown(Armor* item){
    for(auto* dest:item->armorAddons){
        if(!dest)continue;
        auto id=dest->GetLocalFormID();
        if(id>=0xe000 && id<0xf000)copyPrivateAddon(form<RE::TESObjectARMA>(id-0xe000,plugin),0xe000);
    }
}
}