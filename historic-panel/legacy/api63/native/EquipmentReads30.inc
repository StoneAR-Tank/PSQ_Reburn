namespace appearance22 {
// Papyrus owns first initialization and expansion of old caches. Only the
// first ten entries are persistent. The final three depend on current gear.
bool RefreshProtectedSlots36(Value& field, RE::Actor* actor) {
    auto cache = field.IsArray() ? field.GetArray() : nullptr;
    if (!cache || cache->size() < 13 || !cache->type_info().IsObject()) return false;
    const auto type = cache->type_info();
    // API 30 could write an untyped None. Repair the three volatile cells
    // before delegating an ambiguous equipment lookup back to the VM.
    for (unsigned i = 10; i < 13; ++i)
        if ((*cache)[i].GetType().GetRawType() == RE::BSScript::TypeInfo::RawType::kNone)
            (*cache)[i] = Value(type);
    auto slots = ReadProtectedBodySlots(nullptr, actor);
    if (slots.size() != 3) return false;
    std::array<Value, 3> values;
    for (unsigned i = 0; i < values.size(); ++i) {
        if (!slots[i]) {
            values[i] = Value(type);
            continue;
        }
        values[i].Pack(slots[i]);
        if (!values[i].IsObject() || values[i].GetType() != type ||
            values[i].Unpack<RE::TESForm*>() != slots[i]) return false;
    }
    for (unsigned i = 0; i < values.size(); ++i) (*cache)[10 + i] = std::move(values[i]);
    return true;
}
bool RefreshProtectedBodyCache36(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::Actor* actor) {
    auto q = quest ? GameplayQuest(quest) : nullptr;
    if (!q || !actor || actor != RE::PlayerCharacter::GetSingleton()) return false;
    auto* field = q->GetVariable("TransformProtectedArmorCache");
    return field && RefreshProtectedSlots36(*field, actor);
}
// Build a fresh Form[] so a saved VM array with a stale element type cannot
// affect either equipment protection or the next operation.
Forms ReadProtectedArmor42(RE::StaticFunctionTag*, RE::Actor* actor) {
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!actor || actor != RE::PlayerCharacter::GetSingleton() || !data) return {};
    auto dynamic = ReadProtectedBodySlots(nullptr,actor);
    if (dynamic.size()!=3) return {};
    Forms result(13,nullptr);
    constexpr auto provider="HDT SMP Object - Simple.esp";
    constexpr std::array<unsigned,10> ids{2053,2080,2058,2059,2060,2061,2062,2063,2074,2103};
    if (data->LookupForm<RE::TESObjectARMO>(ids[0],provider) &&
        data->LookupForm<RE::TESObjectARMO>(ids[1],provider))
        for (unsigned i=0;i<ids.size();++i) result[i]=data->LookupForm<RE::TESForm>(ids[i],provider);
    std::copy(dynamic.begin(),dynamic.end(),result.begin()+10);
    return result;
}
Task Protection30(Job& j, Forms& result) {
    result=ReadProtectedArmor42(nullptr,j.actor);
    if(result.size()==13) co_return 1;
    result = (co_await j.method(j.q, "GetTransformProtectedArmor")).Unpack<Forms>();
    co_return 0;
}

bool CatalogTail30(RE::TESDataHandler& data, RE::TESObjectARMO* armor) {
    if (!armor) return false;
    const auto id = armor->GetFormID();
    const auto local = id & ((id >> 24) == 0xfe ? 0xfffu : 0xffffffu);
    namespace catalog = psq::outfit28;
    if (local == 3460) return armor == data.LookupForm<RE::TESObjectARMO>(local, catalog::core);
    const auto slot = catalog::Classify(local);
    return slot.part == 4 &&
        armor == outfitPlanner28::Lookup(data, catalog::Catalog(slot.ube, slot.selection, slot.part));
}

// With no saved originals or claims, only a currently worn tail can need
// cleanup. Defer ambiguous or incomplete inventory state to the original path.
bool EmptyTailWork30(Job& j, RE::BGSListForm* list) {
    if (j.flag("IsHenshined")) return true;
    if (j.flag("TransformInventoryLedgerReady") || j.prop<RE::TESObjectARMO>("OrgTail") ||
        !list->forms.empty() || list->scriptAddedFormCount ||
        (list->scriptAddedTempForms && !list->scriptAddedTempForms->empty()) ||
        !j.field("TransformEquipmentRecoveryItems").Unpack<Forms>().empty()) return false;
    auto* inv = j.actor->GetInventoryChanges(true);
    if (!inv || !inv->entryList || !j.actor->GetContainer()) return false;
    auto* configured = j.prop<RE::TESObjectARMO>("PSQSuccubusTail");
    for (auto* entry : *inv->entryList) {
        if (!entry || !entry->object || !entry->IsWorn()) continue;
        auto* armor = entry->object->As<RE::TESObjectARMO>();
        if (armor && (armor->GetSlotMask().underlying() & 1024u)) return false;
        // Preserve cleanup of a configured wrapper even if a mod changed its slot mask.
        if (armor && armor == configured) return false;
    }
    return true;
}
}
