namespace coronation {
// Main thread, one actor, one current outfit. All visibility/surface tests
// remain live even if the shape name classifier has a cache hit.
static rc::model::Book catalogue;
static bool hasWing(Player* p,Form handle){
    auto* wing=RE::TESForm::LookupByID<RE::SpellItem>(handle);
    return p&&wing&&p->HasSpell(wing);
}
static int cachedOwner{},cachedEpoch{};
static void forgetModels(){catalogue.clear();cachedOwner=cachedEpoch=0;}
static rc::model::Book* identifyModels(Job& j,const std::vector<RE::TESForm*>& selected) try{
    auto* base=j.actor?j.actor->GetActorBase():nullptr;
    if(!j.race||!base||!j.current())return nullptr;
    auto sex=base->GetSex();
    if(sex!=RE::SEX::kMale&&sex!=RE::SEX::kFemale)return nullptr;
    rc::model::Recipe key;
    key.epoch=j.epoch;key.family=j.roseFamily;
    key.revision=j.integer("AppearanceCacheRevision");key.race=j.race->GetFormID();
    key.female=sex==RE::SEX::kFemale;key.active=field(j.q,"HenshinBody");
    if(auto* v=j.q->GetVariable("BCNGSelectedPresetId");v&&v->IsString())key.body=v->GetString();
    if(auto* v=j.q->GetVariable("TransformCachedBodyPreset");v&&v->IsInt())key.preset=v->GetSInt();
    for(auto* item:selected){
        auto* armor=item?item->As<RE::TESObjectARMO>():nullptr;
        if(!armor)continue;
        const auto bits=unsigned(armor->GetSlotMask().underlying());
        key.parts.push_back({armor->GetFormID(),bits,0,{}});
        for(auto* a:armor->armorAddons){
            if(!a||!a->IsValidRace(j.race))continue;
            auto* model=a->bipedModels[key.female?1:0].GetModel();
            auto id=a->GetFormID();
            key.parts.push_back({armor->GetFormID(),bits,id,model?rc::model::path(model):std::string{}});
        }
    }
    if(key.parts.empty()){forgetModels();return nullptr;}
    catalogue.bind(std::move(key));
    cachedOwner=j.owner;cachedEpoch=j.epoch;
    return &catalogue;
}catch(const std::exception&){forgetModels();return nullptr;}
// No Demand() on third-party meshes and no forced skeleton load. One bounded
// BSResource header read per lead-in frame while the real ledger runs. Once
// the animation starts there is no speculative disk work and no waiting.
static void warmModel(rc::Key key) try{
    if(key.owner!=cachedOwner||key.epoch!=cachedEpoch)return;
    auto start=Clock::now();
    if(catalogue.prefetch([](const std::string& name){
        RE::BSResourceNiBinaryStream s(name.c_str());
        std::array<char,16> header{};
        if(!s.good()||!s.read(header.data(),static_cast<std::uint32_t>(header.size())))return false;
        const std::string_view text(header.data(),header.size());
        return text.starts_with("Gamebryo")||text.starts_with("NetImmerse");
    })&&ms(start)>1.25)catalogue.stalled=true;
}catch(const std::exception&){catalogue.stalled=true;}
static void planModels(Job& j,int family){
    j.roseFamily=family;
    auto* book=identifyModels(j,j.roseSelected);
    if(book)SKSE::log::info("{} models owner={} epoch={} reuse={} paths={} shapes={} revision={} family={}",
        trace,j.owner,j.epoch,book->reused,book->pending.size(),book->shapes.size(),book->key.revision,family);
}
static void reportBook(rc::model::Book* book,rc::Key key){
    if(book)SKSE::log::info("{} modelsDone owner={} epoch={} headers={} attempted={} slowCut={} hits={} misses={}",
        trace,key.owner,key.epoch,book->headers,book->cursor,book->stalled,book->hits,book->misses);
}
}
