enum class ThrallTattooNode : int {
    defer = 0, forget = 1, restore = 2, reuse = 3, allocate = 4, cleanMetadata = 5
};

// No outfit/record name guess is used for ownership. Only the saved texture on the exact
// overlay can identify a PSQ write. The texture override is restored last by the IO bridge.
ThrallTattooNode ClassifyThrallOverlay(bool release, bool hasNode, bool runtime, bool nodeLoaded,
                                      bool sameSex, bool sameTexture) {
    if (!hasNode) return release ? ThrallTattooNode::cleanMetadata : ThrallTattooNode::allocate;
    if (!runtime || !nodeLoaded) return ThrallTattooNode::defer;
    if (!sameTexture) return ThrallTattooNode::forget;
    return release || !sameSex ? ThrallTattooNode::restore : ThrallTattooNode::reuse;
}

int ThrallOverlayPolicy(RE::StaticFunctionTag*, bool release, RE::BSFixedString node, bool runtime,
                        bool nodeLoaded, bool sameSex, RE::BSFixedString expected, RE::BSFixedString current) {
    if (release && !node.empty() && current.empty()) return static_cast<int>(ThrallTattooNode::defer);
    const bool owns = !expected.empty() && !current.empty() && _stricmp(expected.c_str(), current.c_str()) == 0;
    return static_cast<int>(ClassifyThrallOverlay(release, !node.empty(), runtime, nodeLoaded, sameSex, owns));
}

bool ThrallOverlayFree(RE::StaticFunctionTag*, RE::BSFixedString saved, RE::BSFixedString live) {
    auto empty = [](const RE::BSFixedString& path) {
        if (path.empty()) return true;
        const char* name = path.c_str();
        if (_strnicmp(name, "textures\\", 9) == 0) name += 9;
        return _stricmp(name, "Actors\\Character\\Overlays\\Default.dds") == 0 ||
               _stricmp(name, "Actors\\Character\\slavetats\\blank.dds") == 0;
    };
    return empty(saved) && empty(live);
}

// Each triple is the NiOverride property, layer index and value type (texture, int, float).
std::vector<int> ThrallOverlayFields(RE::StaticFunctionTag*) {
    return {7,-1,1, 8,-1,2, 0,-1,1, 1,-1,2, 9,0,0};
}

int ThrallPropertyAction(RE::StaticFunctionTag*, bool capture, bool restore, int presence, int kind) {
    if (kind < 0 || kind > 2) return 0;
    if (capture) return presence == 1 ? 1 + kind : 0;
    if (!restore || presence < 0) return 0;   // A missing receipt is not proof the property was absent.
    return presence == 1 ? 1 + kind : 4;
}

int ThrallBondRank(bool release, int current, int previous) {
    constexpr int keep = 5;
    if (!release) return current == 4 ? keep : 4;
    return current == 4 && previous >= -4 && previous < 4 ? previous : keep;
}

// rank 5 means retain the current relationship; the engine's SetRelationshipRank is called by
// the script on receipt of an actual -4..4. This preserves Story Manager and save notifications.
bool CheckThrallBond(RE::StaticFunctionTag*, RE::TESQuest*, int, int, bool);

int ThrallBondAction(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::TESQuest* holder, RE::Actor* target,
                     RE::TESFaction* faction, int epoch, bool release, int current, int previous, int previousFaction, int ticket) {
    if (!CheckThrallBond(nullptr, quest, epoch, ticket, false)) return -9;
    if (!target || !holder || (!release && !faction) || InspectThralls(nullptr, holder, target, 2) < 0) return -9;
    if (faction) {
        if (!release && !target->IsInFaction(faction)) target->AddToFaction(faction, 0);
        // Older saves lack the membership receipt. Their original release semantics are retained.
        if (release && previousFaction < 0 && target->IsInFaction(faction) &&
            target->GetFactionRank(faction, false) == 0) target->RemoveFromFaction(faction);
    }
    return ThrallBondRank(release, current, previous);
}

bool ThrallBondFinish(RE::StaticFunctionTag*, RE::TESQuest* quest, RE::TESQuest* holder, RE::Actor* target,
                      int epoch, bool release, int slot, int ticket) {
    if (!CheckThrallBond(nullptr, quest, epoch, ticket, false)) return false;
    if (!target || slot < 0 || slot >= 4 || ThrallAt(holder, slot) != target) return false;
    if (!release) { target->StopCombat(); target->EvaluatePackage(); }
    return true;
}
int ReserveThrallBond(RE::StaticFunctionTag* tag, RE::TESQuest* quest, RE::TESQuest* holder, RE::Actor* caster,
                      RE::Actor* target, RE::SpellItem* curse, int capacity, bool release, int slot, int epoch) {
    auto script = GameplayQuest(quest);
    if (!script) return 0;
    auto* generation = script->GetVariable("ThrallBondGeneration");
    auto* load = script->GetVariable("PSQLoadEpoch");
    if (!generation || !generation->IsInt() || !load || !load->IsInt()) return 0;
    if (load->GetSInt() != epoch) return -1;
    int status = release ? BeginThrallRelease(tag, quest, holder, slot, target)
                         : BeginThrallConversion(tag, quest, holder, caster, target, curse, capacity);
    if (status != 1) return status;
    int ticket = generation->GetSInt();
    ticket = ticket < 1 || ticket == INT_MAX ? 1 : ticket + 1;
    generation->SetSInt(ticket);
    return ticket;
}

bool CheckThrallBond(RE::StaticFunctionTag*, RE::TESQuest* quest, int epoch, int ticket, bool finish) {
    auto script = GameplayQuest(quest);
    if (!script) return false;
    auto* generation = script->GetVariable("ThrallBondGeneration");
    auto* load = script->GetVariable("PSQLoadEpoch");
    auto* busy = script->GetVariable("ThrallConversionBusy");
    if (!load || !load->IsInt() || load->GetSInt() != epoch || !busy || !busy->IsBool() || !busy->GetBool()) return false;
    if (ticket > 0 && (!generation || !generation->IsInt() || generation->GetSInt() != ticket)) return false;
    if (finish) busy->SetBool(false);
    return true;
}
