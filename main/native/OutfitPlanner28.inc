namespace outfitPlanner28 {
using Armor = RE::TESObjectARMO;
using Form = RE::TESForm;
using Variable = RE::BSScript::Variable;
using Forms = std::vector<Form*>;
using Clock = std::chrono::steady_clock;
namespace catalog = psq::outfit28;

constexpr std::array pieceFields{"PSQSuccubusCuirass", "PSQSuccubusBoots", "PSQSuccubusGauntlets",
                                 "PSQSuccubusHorns", "PSQSuccubusTail", "PSQSuccubusWings"};
constexpr std::array toggleFields{"HenshinCuirass", "HenshinBoots", "HenshinGloves",
                                  "HenshinHorn", "HenshinTail", "HenshinWings"};

bool Loaded(RE::TESDataHandler& data, std::string_view plugin) {
    const auto* file = data.LookupModByName(plugin);
    return file && file->compileIndex != 0xFF;
}
Armor* Lookup(RE::TESDataHandler& data, catalog::Record record) {
    const auto slot = catalog::Classify(record.id);
    if (record.plugin == catalog::core && !slot.ube && standalone53::Handles(slot.selection))
        return standalone53::Part(slot.selection,slot.part);
    if (record.plugin.empty() || (!record.requiredPlugin.empty() && !Loaded(data, record.requiredPlugin)))
        return nullptr;
    return data.LookupForm<Armor>(record.id, record.plugin);
}
Armor* AsArmor(const Variable* v) {
    return v && v->IsObject() && v->GetObject() ? v->Unpack<Armor*>() : nullptr;
}
auto ArrayField(const ScriptObject& q, const char* name) {
    const auto* v = q->GetVariable(name);
    if (!v) v = AutoField(q, name);
    return v && v->IsArray() ? v->GetArray() : RE::BSTSmartPointer<RE::BSScript::Array>{};
}
template <class Pieces>
bool CommitArmorFields(const std::array<Variable*, 6>& fields, const Pieces& pieces) {
    // PackHandle initially clears its destination and may fail to bind. Resolve
    // every changed handle into scratch space before publishing any saved field.
    std::array<std::optional<Variable>, 6> prepared;
    for (unsigned i = 0; i < fields.size(); ++i) {
        if (AsArmor(fields[i]) == pieces[i]) continue;
        auto& value = prepared[i].emplace(fields[i]->GetType());
        if (pieces[i]) {
            value.Pack(pieces[i]);
            if (AsArmor(&value) != pieces[i]) return false;
        }
    }
    for (unsigned i = 0; i < fields.size(); ++i)
        if (prepared[i]) *fields[i] = std::move(*prepared[i]);
    return true;
}
bool Diagnostics(const ScriptObject& q) {
    const auto* field = AutoField(q, "EnableEquipmentDiagnostics");
    return field && field->IsBool() && field->GetBool();
}
double Milliseconds(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

// A missing/stale catalog must go through the existing controller, which can
// migrate the old five choices or refresh a newly installed horn provider.
bool ResolveHornSource(const ScriptObject& q, int& source) {
    auto* key = q->GetVariable("OptionalHornSelectedKey");
    // The optional-horn setter saves a stable key, retaining the previous
    // base set as fallback. A WeiLong choice clears that key. An old save
    // with both 101 and a live key therefore explicitly chose the latter.
    if(source==101 && (!key || !key->IsString() || key->GetString().empty()))return true;
    if (!key || !key->IsString()) return false;
    if (key->GetString().empty()) return true;
    auto* ready = q->GetVariable("OptionalHornCatalogReady");
    auto* count = q->GetVariable("OptionalHornCount");
    auto keys = ArrayField(q, "OptionalHornKeys");
    if (!ready || !ready->IsBool() || !ready->GetBool() || !count || !count->IsInt() || !keys)
        return false;
    for (int i = 0; i < count->GetSInt() && static_cast<unsigned>(i) < keys->size(); ++i) {
        const auto& candidate = (*keys)[i];
        if (candidate.IsString() && !candidate.GetString().empty() &&
            _stricmp(candidate.GetString().data(), key->GetString().data()) == 0) {
            source = 9 + i;
            break;
        }
    }
    return true;
}
catalog::Slot Identify(RE::TESDataHandler& data, Armor* item) {
    if (!item) return {};
    for(int p=0;p<5;++p)if(data.LookupForm<Armor>(0xcc20+p,catalog::core)==item)return {101,p,false};
    auto id = item->GetFormID();
    auto slot = catalog::Classify(id & ((id >> 24) == 0xFE ? 0xFFFu : 0xFFFFFFu));
    auto form = catalog::Catalog(slot.ube, slot.selection, slot.part);
    if (form.plugin.empty() || data.LookupForm<Armor>(form.id, form.plugin) != item) return {};
    return slot;
}
constexpr bool MissingPart42(int set, int part) { return set == 2 && part == 4; }
Armor* Choice(RE::TESDataHandler& data, const ScriptObject& q, bool ube, int set, int part) {
    if (!ube && standalone53::Handles(set)) return standalone53::Part(set,part);
    if (MissingPart42(set,part)) return nullptr;
    if (!ube && part == 3 && set > 8 && set != 100) {
        const auto* ready = q->GetVariable("OptionalHornCatalogReady");
        const auto* count = q->GetVariable("OptionalHornCount");
        auto horns = ArrayField(q, "OptionalHornArmors");
        int i = set - 9;
        if (ready && ready->IsBool() && ready->GetBool() && count && count->IsInt() &&
            i < count->GetSInt() && horns && static_cast<unsigned>(i) < horns->size())
            return AsArmor(&(*horns)[i]);
        return nullptr;
    }
    if (!ube && set >= 1 && set <= 8) {
        auto cached = ArrayField(q, "TransformOutfitCache");
        unsigned index = static_cast<unsigned>((set - 1) * 6 + part);
        if (cached && index < cached->size()) {
            if (auto* item = AsArmor(&(*cached)[index])) {
                auto slot = Identify(data, item);
                if (!slot.ube && slot.selection == set && slot.part == part) return item;
                // Earlier saves may hold an external replacement in the cache.
                // A known different set or a UBE model cannot stand in for it.
                if (!slot.selection && IsUBEEquipment(nullptr, item) == 0) return item;
            }
        }
    }
    return Lookup(data, catalog::Catalog(ube, set, part));
}

// Only missing/damaged source arrays need migration. Preserve a catalog
// reference from either body family, including when its optional art provider
// is offline. Any actual use of the form still passes through Normalize.
bool EnsureEntryPartSources28(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
        RE::TESRace* race, int owner, int epoch, bool busy) {
    ScriptObject q;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !data ||
        GuardTransformWrite(actor, quest, race, owner, epoch, busy, &q) != 1) return false;
    auto* sources = AutoField(q, "TransformPartSources");
    if (!sources) return false;
    auto old = sources->IsArray() ? sources->GetArray() : nullptr;
    if (old && old->size() == 5) return true;
    int body = IsUBEActor(tag, actor);
    const auto* selected = AutoField(q, "SuccubusOutfitSelection");
    if (body < 0 || !selected || !selected->IsInt()) return false;
    int defaultSet = selected->GetSInt();
    if (defaultSet < 1 || defaultSet > 8) defaultSet = 4;
    std::vector<int> values(5, defaultSet);
    for (int part = 0; part < 5; ++part) {
        auto* field = AutoField(q, pieceFields[part]);
        if (!field) return false;
        auto* item = AsArmor(field);
        if (!item) continue;
        auto slot = Identify(*data, item);
        if (slot.part == part) {
            values[part] = slot.selection;
        } else if (!slot.selection) {
            // Non-catalog references may have survived in the ordinary
            // body's outfit cache. Reuse its first matching legacy set.
            for (int set = 1; set <= 8; ++set) {
                if (Choice(*data, q, body == 1, set, part) == item) {
                    values[part] = set;
                    break;
                }
            }
            if (Choice(*data, q, body == 1, 100, part) == item) values[part] = 100;
        }
    }
    Variable migrated;
    migrated.Pack(values);
    if (!migrated.IsArray() || !migrated.GetArray() || migrated.Unpack<std::vector<int>>() != values ||
        GuardTransformWrite(actor, quest, race, owner, epoch, busy) != 1) return false;
    *sources = std::move(migrated);
    return true;
}

std::vector<Armor*> ReadChoices(RE::TESDataHandler& data, const ScriptObject& q, int body, int selection) {
    auto sources = ArrayField(q, "TransformPartSources");
    if (body < 0 || !sources || sources->size() != 5 || selection < 0 || selection > 8) return {};
    std::vector<Armor*> choices(6);
    for (int part = 0; part < 6; ++part) {
        int set = selection;
        if (part < 5) {
            if (!(*sources)[part].IsInt()) return {};
            set = (*sources)[part].GetSInt();
            if (part == 3 && !ResolveHornSource(q, set)) return {};
        }
        if (set == 0 && MissingPart42(selection,part)) continue;
        if (set == 0) set = 4;
        if (body == 0 && part == 3 && set > 8 && set != 100 && set != 101) {
            const auto* ready = q->GetVariable("OptionalHornCatalogReady");
            if (!ready || !ready->IsBool() || !ready->GetBool()) return {};
        }
        choices[part] = Choice(data, q, body == 1, set, part);
        if (!choices[part] && part < 3 && !(body==0 && standalone53::Handles(set) && part!=0)) {
            const auto* enabled = AutoField(q, toggleFields[part]);
            if (!enabled || !enabled->IsBool() || enabled->GetBool()) return {};
        }
    }
    return choices;
}
std::vector<Armor*> ResolveOutfitChoices28(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
        RE::TESRace* race, int owner, int epoch, bool busy, int selection) {
    auto start = Clock::now();
    ScriptObject q;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !actor->GetRace() || !data ||
        GuardTransformWrite(actor, quest, race, owner, epoch, busy, &q) != 1) return {};
    const int body = IsUBEActor(tag, actor);
    auto choices = ReadChoices(*data, q, body, selection);
    if (Diagnostics(q))
        SKSE::log::info("[PSQ-PERF] outfit.choices28 owner={} epoch={} body={} resolveMs={:.3f}",
                        owner, epoch, body, Milliseconds(start));
    return choices;
}

bool CommitEntryOutfitChoices28(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest,
        RE::TESRace* race, int owner, int epoch, bool busy, int selection, std::vector<Armor*> parts, int family) {
    ScriptObject q;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !race || !data ||
        family < 0 || family > 1 || parts.size() != 6 || selection < 1 || selection > 8 ||
        GuardTransformWrite(actor, quest, race, owner, epoch, busy, &q) != 1 || IsUBEActor(tag, actor) != family)
        return false;
    const auto* changing = AutoField(q, "IsHenshinchu");
    auto* selectedSet = AutoField(q, "SuccubusOutfitSelection");
    const auto* awu = AutoField(q, "AWUWingID");
    if (!changing || !changing->IsBool() || changing->GetBool() || !selectedSet || !selectedSet->IsInt() ||
        !awu || !awu->IsInt()) return false;
    std::array<Variable*, 6> fields{};
    for (unsigned i = 0; i < fields.size(); ++i) {
        fields[i] = AutoField(q, pieceFields[i]);
        if (!fields[i]) return false;
    }
    // Cleanup between resolution and commit can yield to another frame. Recheck
    // the choices and independent/custom wing against the same operation now.
    auto current = ReadChoices(*data, q, family, selection);
    if (current.size() != parts.size()) return false;
    if (awu->GetSInt() > 0) current[5] = nullptr;
    else if (auto* selectedWing = AsArmor(fields[5])) current[5] = selectedWing;
    if (current != parts || !CommitArmorFields(fields, parts)) return false;
    selectedSet->SetSInt(selection);
    return true;
}

bool IndependentWing(const ScriptObject& q, Armor* item) {
    constexpr std::array wings{"SuccubusDragonWingsCommon", "SuccubusDragonWingsBoss", "SuccubusDragonWingsForest",
        "SuccubusDragonWingOdaviing", "SuccubusDragonWingsParthurnax", "SuccubusDragonWingsSnow",
        "SuccubusDragonWingsTundra", "SuccubusDragonWingsUnderskin", "SuccubusDragonWingsAlduin",
        "SuccubusDragonWingsBloody", "SuccubusFairyWings"};
    return std::any_of(wings.begin(), wings.end(), [&](auto name) { return AsArmor(AutoField(q, name)) == item; });
}
Armor* Normalize(RE::TESDataHandler& data, const ScriptObject& q, bool ube, Armor* item,
                 int part, bool enabled, const RE::BSTSmartPointer<RE::BSScript::Array>& sources) {
    if (part == 4 && sources && sources->size()==5 && (*sources)[4].IsInt() &&
        MissingPart42((*sources)[4].GetSInt(),part)) return nullptr;
    if (!item) {
        // An old save can retain the DX selection after its separate UBE ESP is removed.
        if (ube && enabled && part < 5 && sources && sources->size() == 5 &&
            (*sources)[part].IsInt() && (*sources)[part].GetSInt() == 1)
            return Lookup(data, catalog::Catalog(true, 1, part));
        return nullptr;
    }
    if (part == 5 && IndependentWing(q, item)) return item;
    const auto slot = Identify(data, item);
    if (!ube && standalone53::Handles(slot.selection) && slot.part==part)
        return standalone53::Part(slot.selection,part);
    if (MissingPart42(slot.selection,part)) return nullptr;
    const auto from = catalog::Catalog(slot.ube, slot.selection, slot.part);
    // Verify exact identity first; a missing source must never make an owned
    // UBE record look like an arbitrary external 3BA armor.
    if (from.plugin.empty()) return !ube && IsUBEEquipment(nullptr, item) == 0 ? item : nullptr;
    if (part != slot.part || (!from.requiredPlugin.empty() && !Loaded(data, from.requiredPlugin)) ||
        (slot.selection == 2 && !Loaded(data, catalog::helena))) return nullptr;
    return ube == slot.ube ? item : Lookup(data, catalog::Catalog(ube, slot.selection, part));
}

// The nullable separator makes a legitimate empty plan distinguishable from
// an unavailable native path. This call completes on the synchronized VM path.
Forms PrepareOutfitPlan28(RE::StaticFunctionTag* tag, RE::Actor* actor, RE::TESQuest* quest, RE::TESRace* race,
        int owner, int epoch, bool busy, Forms originals, Forms protectedItems,
        bool preserveBody, bool preserveHead, bool hide, int family) {
    const auto start = Clock::now();
    ScriptObject q;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!IsReady(tag) || !actor || actor != RE::PlayerCharacter::GetSingleton() || !actor->GetRace() || !data ||
        GuardTransformWrite(actor, quest, race, owner, epoch, busy, &q) != 1) return {};
    const int body = IsUBEActor(tag, actor);
    if (body < 0 || body != family) return {};
    const bool ube = body == 1;
    auto sources = ArrayField(q, "TransformPartSources");
    const auto* hair = AutoField(q, "HenshinHair");
    if (!hair || !hair->IsBool()) return {};
    std::array<Variable*, 6> fields{};
    std::array<Armor*, 6> normalized{};
    std::vector<Armor*> parts(6);
    std::vector<bool> enabled(6);
    for (unsigned i = 0; i < catalog::planOrder.size(); ++i) {
        int part = catalog::planOrder[i];
        fields[part] = AutoField(q, pieceFields[part]);
        const auto* toggle = AutoField(q, toggleFields[part]);
        if (!fields[part] || !toggle || !toggle->IsBool()) return {};
        auto* item = Normalize(*data, q, ube, AsArmor(fields[part]), part, toggle->GetBool(), sources);
        normalized[part] = item;
        parts[i] = item;
        // For a protected body, only normalized UBE catalog armor can reach the
        // first three slots. Independent external wings are restricted to slot 5.
        enabled[i] = item && toggle->GetBool() && (part >= 3 || !preserveBody || ube);
    }
    if(!ube || scarlet::ubeSafe())if(auto* crown=weilong::crown(weilong::crownChoice())){parts.push_back(crown);enabled.push_back(true);}
    dsr52::adapt(actor,parts,enabled,protectedItems);
    bool detailed = Diagnostics(q);
    const bool replaceHead = enabled[1] || enabled[3] || (hair->GetBool() && !preserveHead);
    auto difference = PlanOutfitDifference(tag, parts, enabled, originals, protectedItems, replaceHead, hide, detailed);
    if (difference.size() < 3) return {};
    Forms packet;
    packet.reserve(difference.size() - 2);
    for (int i = 0; i < difference[0]; ++i) packet.push_back(parts[difference[3 + i]]);
    packet.push_back(nullptr);
    for (int i = 0; i < difference[1]; ++i) packet.push_back(originals[difference[3 + difference[0] + i]]);
    if (GuardTransformWrite(actor, quest, race, owner, epoch, busy) != 1) return {};
    if (!CommitArmorFields(fields, normalized)) return {};
    if (detailed)
        SKSE::log::info("[PSQ-PERF] outfit.plan28 owner={} epoch={} body={} originals={} selected={} manualStrip={} automaticConflicts={} nativeMs={:.3f}",
                        owner, epoch, body, originals.size(), difference[0], difference[1], difference[2], Milliseconds(start));
    return packet;
}

Forms OutfitPlanSection28(RE::StaticFunctionTag*, Forms packet, bool strip) {
    auto separator = std::find(packet.begin(), packet.end(), nullptr);
    if (separator == packet.end()) return {};
    return strip ? Forms(separator + 1, packet.end()) : Forms(packet.begin(), separator);
}
}
