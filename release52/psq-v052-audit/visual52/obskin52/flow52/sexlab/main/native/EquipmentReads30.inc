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
    auto legacy=co_await j.method(j.q,"GetTransformProtectedArmor");
    if(!legacy.IsArray() || !legacy.GetArray() || !legacy.GetArray()->type_info().IsObject())
        throw std::runtime_error("protected equipment unavailable");
    result = legacy.Unpack<Forms>();
    // Never strip with an unreadable/partial protection list after a load.
    if(result.size()!=13)throw std::runtime_error("incomplete equipment protection");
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
    // Match CleanTransformTailForRestore candidates. A non-tail recovery
    // item or an unrelated original cannot be changed by CleanTransformTailItem.
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data || !list || !j.current() || j.flag("TransformInventoryLedgerReady") ||
        CatalogTail30(*data,j.prop<RE::TESObjectARMO>("OrgTail"))) return false;
    for(auto* form:j.field("TransformEquipmentRecoveryItems").Unpack<Forms>())
        if(form && CatalogTail30(*data,form->As<RE::TESObjectARMO>())) return false;
    auto* inv = j.actor->GetInventoryChanges(true);
    if (!inv || !inv->entryList || !j.actor->GetContainer()) return false;
    auto* configured = j.prop<RE::TESObjectARMO>("PSQSuccubusTail");
    if(configured && list->HasForm(configured))return false;
    for (auto* entry : *inv->entryList) {
        if (!entry || !entry->object || !entry->IsWorn()) continue;
        auto* armor = entry->object->As<RE::TESObjectARMO>();
        if (armor && (armor->GetSlotMask().underlying() & 1024u) && CatalogTail30(*data,armor)) return false;
        // Preserve cleanup of a configured wrapper even if a mod changed its slot mask.
        if (armor && armor == configured) return false;
    }
    return true;
}

Task CleanTail24(Job&,RE::BGSListForm*,const Forms&,RE::TESObjectARMO*,bool);

// CleanTransformTailForRestore(..., false), without running a quest stack
// for every piece of pending armor. Use the same catalog check, protected
// list and copy ledger as exit. Only a genuine FormList removal needs the VM.
Task CleanOriginalTail50(Job& j,RE::BGSListForm* list,const Forms& protection,RE::TESObjectARMO*& retired) {
    using Armor=RE::TESObjectARMO;
    if(!list || !j.current() || j.prop<RE::Actor>("PlayerRef")!=j.actor || protection.size()!=13)co_return -1;
    if(j.flag("IsHenshined"))co_return 1;
    auto* data=RE::TESDataHandler::GetSingleton();
    if(!data)co_return -1;
    Armor* worn=nullptr;
    auto* changes=j.actor->GetInventoryChanges(true);
    bool exact=!changes || !changes->entryList || !j.actor->GetContainer();
    if(!exact)for(auto* entry:*changes->entryList) {
        auto* armor=entry && entry->object?entry->object->As<Armor>():nullptr;
        if(!armor || !(armor->GetSlotMask().underlying()&1024u) || !entry->IsWorn())continue;
        if(worn && worn!=armor){exact=true;break;}
        worn=armor;
    }
    if(exact) {
        auto value=co_await j.engine(j.actor,"Actor","GetWornForm",1024);
        if(!j.current() || (!value.IsObject()&&!value.IsNoneObject()))co_return -1;
        worn=value.IsObject()?value.Unpack<Armor*>():nullptr;
    }
    Forms candidates{j.prop<Armor>("OrgTail"),worn,j.prop<Armor>("PSQSuccubusTail")};
    auto pending=j.field("TransformEquipmentRecoveryItems").Unpack<Forms>();
    candidates.insert(candidates.end(),pending.begin(),pending.end());
    IDs seen;
    for(auto* form:candidates) {
        if(!form || !seen.insert(form->GetFormID()).second)continue;
        auto* armor=form->As<Armor>();
        if(!armor || !CatalogTail30(*data,armor))continue;
        if(!j.current() || j.flag("IsHenshined"))co_return -1;
        const int removed=co_await CleanTail24(j,list,protection,armor,false);
        if(removed<0 || !j.current())co_return -1;
        if(removed && armor==worn)retired=armor;
    }
    // A successful unequip request is not a receipt. Do not overwrite the
    // existing outfit or accept a temporary tail as an original on failure.
    if(retired){
        auto state=ReadArmorState(nullptr,j.actor,retired);
        if(state.size()!=2 || state[1])co_return 0;
    }
    co_return 1;
}
}
