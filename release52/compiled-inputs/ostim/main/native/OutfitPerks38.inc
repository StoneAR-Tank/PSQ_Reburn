namespace outfitPerks38 {
using Job = appearance22::Job;
using Armor = RE::TESObjectARMO;
using Tag = RE::StaticFunctionTag;
constexpr auto core = "PSQ PlayerSuccubusQuest.esm";

bool NormalizeSources(Job& job, int owner, bool requireBusy) {
    const int current = job.integer("AppearanceOperationId");
    const int epoch = job.integer("PSQLoadEpoch");
    const bool busy = job.flag("AppearanceEditBusy");
    if (owner < 0) {
        owner = current;
        requireBusy = busy;
    } else {
        requireBusy = requireBusy || busy;
    }
    if (!runtime34::ModelOwner(job, owner, requireBusy, epoch) ||
        job.flag("PSQOutfitModelsNormalized")) return true;

    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data) return false;
    // Only old saves that actually selected the retired borrowed horn/wing
    // need the inventory unequip and selection migration in the old adapter.
    auto borrowed = [&](const char* field, unsigned id) {
        auto* selected = outfitPlanner28::AsArmor(&job.field(field));
        return selected && selected == data->LookupForm<Armor>(id, core);
    };
    if (borrowed("PSQSuccubusHorns", 45059) || borrowed("PSQSuccubusWings", 45061)) return false;

    auto start = outfitPlanner28::Clock::now();
    std::vector<bool> sources(9, false);
    for (const auto& entry : runtime34::outfitSources) {
        if (!runtime34::ModelOwner(job, owner, requireBusy, epoch)) return true;
        // Slot eight is the built-in Hiroshi fallback. Harry is a separate
        // catalog id in slot nine, including when its horn and wings are empty.
        const auto index = entry.id == 100 ? 8 : entry.id - 1;
        sources.at(index) = runtime34::SourceReady(nullptr, entry.id);
    }
    const auto probeMs = outfitPlanner28::Milliseconds(start);
    const bool done = runtime34::NormalizeModels(job, owner, requireBusy, epoch, std::move(sources));
    if (outfitPlanner28::Diagnostics(job.q)) {
        SKSE::log::info("[PSQ-PERF] outfit.sources38 owner={} epoch={} probeMs={:.3f} totalMs={:.3f}",
            owner, epoch, probeMs, outfitPlanner28::Milliseconds(start));
    }
    return done;
}

RE::BSFixedString SourceStatus(Tag*, int outfit) {
    if (standalone53::Handles(outfit))
        return standalone53::AnyPart(outfit) ? psq::localization::Display("已接入服装资源：按现有部件独立替换", "Accessed clothing resources: replace independently according to existing parts", "利用可能な服装資源:既存の部品によって独立して交換", "已接入服裝資源：按現有部件獨立替換", "액세스 된 옷 자원: 기존 부품에 따라 독립적으로 교체") : psq::localization::Display("未找到可用服装模型", "No available clothing models", "利用可能な服装モデルは見つかりません", "未找到可用服裝模型", "사용 가능한 옷 모델은 찾을 수 없습니다");
    auto match = std::find_if(std::begin(runtime34::outfitSources), std::end(runtime34::outfitSources),
        [outfit](const auto& source) { return source.id == outfit; });
    if (match == std::end(runtime34::outfitSources)) return psq::localization::Display("不属于原作接入套装", "It is not the original access suit", "オリジナルのアクセスパッケージに属していません", "不屬於原作接入套裝", "원래 접근 패키지에 속하지 않습니다");
    const bool shinano = outfit == 6;
    if (!external33::PluginLoaded(nullptr, match->plugin))
        return shinano ? psq::localization::Display("原作未启用：第六套不可选", "Original Not Enabled: The Sixth Set Is Not Optional", "オリジナルが有効でない:第6セットは選択できない", "原作未啟用：第六套不可選", "원본이 활성화되지 않았습니다: 여섯 번째 세트는 선택할 수 없습니다") : psq::localization::Display("原作未启用：对应套装不可选", "Original not enabled: matching package is unoptional", "オリジナルが有効になっていない:適切なパッケージは選択できない", "原作未啟用：對應套裝不可選", "원본이 활성화되지 않았습니다: 해당 패키지는 선택할 수 없습니다");
    if (!runtime34::SourceReady(nullptr, outfit))
        return shinano ? psq::localization::Display("原作资源不完整：第六套不可选", "The original resource is incomplete: the sixth set is unoptional", "オリジナルの資源不完全:第6セットは選択できない", "原作資源不完整：第六套不可選", "원본 자원 불완전: 여섯 번째 세트는 선택할 수 없습니다") : psq::localization::Display("原作或适配资源不完整：对应套装不可选", "Original or adapted resources are incomplete: matching package is not optional", "オリジナルまたは適切な資源が不完全:適切なパッケージは選択できない", "原作或適配資源不完整：對應套裝不可選", "원본 또는 적합한 자원은 불완전합니다 : 적합한 패키지는 선택할 수 없습니다");
    return shinano ? psq::localization::Display("已接入原作：沿用PSQ搭配与槽位", "Accessed original: along with the PSQ matching with the slot", "アクセス済みオリジナル: PSQ に沿ってスイッチと組み合わせる", "已接入原作：沿用PSQ搭配與槽位", "액세스 원본: PSQ를 따라 스위치와 함께") : psq::localization::Display("已接入原作：六部件独立替换", "Accessed original: 6 parts independently replaced", "オリジナルタイトル: 6部品独立交換", "已接入原作：六部件獨立替換", "원본 의상 연동됨: 여섯 부위를 따로 변경할 수 있습니다.");
}

enum ChoiceState { Legacy, Unavailable, Available, ReadSavedPart };
int ChoiceAvailable(Job& job, int part, int choice) {
    if (choice == 0) return Available;
    if (part < 0 || part > 5 || outfitPlanner28::MissingPart42(choice,part)) return Unavailable;
    auto* actor = job.prop<RE::Actor>("PlayerRef");
    auto* data = RE::TESDataHandler::GetSingleton();
    const int family = IsUBEActor(nullptr, actor);
    if (!data || family < 0) return Legacy;
    if (family == 1) {
        auto entry = outfitPlanner28::catalog::Catalog(true, choice, part);
        auto* item = outfitPlanner28::Lookup(*data, entry);
        if (!item || item->armorAddons.empty() || !item->armorAddons[0]) return Unavailable;
        auto* path = item->armorAddons[0]->bipedModels[RE::SEXES::kFemale].GetModel();
        return path && *path && external33::HasResource(std::format("Data/meshes/{}", path).c_str()) ?
            Available : Unavailable;
    }
    if (standalone53::Handles(choice))
        return standalone53::Part(choice,part) ? Available : Unavailable;
    if ((choice >= 2 && choice <= 7) || choice == 100) {
        if (!runtime34::SourceReady(nullptr, choice)) return Unavailable;
    } else if (choice == 8) {
        if (!external33::HasResource("Data/meshes/PSQ/Outfits/Set08/cuirass_1.nif")) return Unavailable;
    } else if (part != 3) {
        return Unavailable;
    }
    // GetCachedOutfitPart populates old saves' caches and refreshes the
    // external horn catalog. Preserve these side effects on cache misses.
    if (choice >= 1 && choice <= 8) {
        auto saved = outfitPlanner28::ArrayField(job.q, "TransformOutfitCache");
        const unsigned index = static_cast<unsigned>((choice - 1) * 6 + part);
        if (saved && index < saved->size() && outfitPlanner28::AsArmor(&(*saved)[index])) return Available;
        return ReadSavedPart;
    }
    if (choice == 100)
        return outfitPlanner28::Lookup(*data, outfitPlanner28::catalog::Catalog(false, choice, part)) ?
            Available : Unavailable;
    return ReadSavedPart;
}

template <class Actor, class Perk>
void SyncPair(Actor& actor, Perk* hungry, Perk* full, int tier, bool eligible) {
    if (tier != 0 && actor.HasPerk(hungry)) actor.RemovePerk(hungry);
    if (tier != 2 && actor.HasPerk(full)) actor.RemovePerk(full);
    if (!eligible) return;
    auto* desired = tier == 0 ? hungry : tier == 2 ? full : nullptr;
    if (desired && !actor.HasPerk(desired)) actor.AddPerk(desired);
}

// A StorageUtil read can return to its stack after another stack has already
// applied a new tier. Keep at most one outstanding request per kind of edit.
struct SatietyRequest {
    std::uint64_t order{};
    int ticket{};
};
std::mutex satietyMutex;
std::array<SatietyRequest, 3> pendingSatiety{};
std::uint64_t requestOrder{};

unsigned RequestSlot(int tier) { return tier == 0 ? 0 : tier == 2 ? 2 : 1; }

int BeginSatiety(Tag*, int tier) {
    std::scoped_lock guard(satietyMutex);
    auto& slot = pendingSatiety[RequestSlot(tier)];
    ++requestOrder;
    slot = { requestOrder, static_cast<int>((requestOrder - 1) % 2147483647u + 1) };
    return slot.ticket;
}

void ResetSatietyRequests() {
    std::scoped_lock guard(satietyMutex);
    pendingSatiety = {};
}

bool AcceptSatiety(int tier, int ticket, int storedTier) {
    std::scoped_lock guard(satietyMutex);
    auto& slot = pendingSatiety[RequestSlot(tier)];
    if (!ticket || slot.ticket != ticket) return false;
    if ((tier == 0 || tier == 2) && tier != storedTier) {
        slot = {};
        return false;
    }
    // Invalid or stale requests must not cancel an older *valid* request
    // waiting for StorageUtil. Only an accepted change advances the barrier.
    const auto accepted = slot.order;
    for (auto& pending : pendingSatiety)
        if (pending.order <= accepted) pending = {};
    return true;
}

bool SyncPerks(Job& job, RE::Actor* target, int tier, int storedTier, int epoch, int ticket) {
    // StorageUtil lives outside PSQ. Check the saved context again after its
    // call returns, before altering the player who now owns the loaded quest.
    if (!target || epoch != job.integer("PSQLoadEpoch") || target != job.prop<RE::Actor>("PlayerRef"))
        return true;
    auto* data = RE::TESDataHandler::GetSingleton();
    if (!data) return false;
    auto* hungry = data->LookupForm<RE::BGSPerk>(45082, core);
    auto* full = data->LookupForm<RE::BGSPerk>(45083, core);
    if (!hungry || !full) return true;
    const bool eligible = tier == storedTier && (tier == 0 || tier == 2) &&
        runtime34::Succubus(job) && runtime34::SatietyMode(job) &&
        !job.flag("UninstallPrepared") && !job.flag("UninstallCleanupBusy");
    if (AcceptSatiety(tier, ticket, storedTier)) SyncPair(*target, hungry, full, tier, eligible);
    return true;
}

void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("NormalizeOutfitSources38", "PSQAppearance", runtime34::Bind<NormalizeSources>::Call);
    vm->RegisterFunction("OutfitSourceStatus38", "PSQAppearance", SourceStatus);
    vm->RegisterFunction("OutfitChoiceState38", "PSQAppearance", runtime34::Bind<ChoiceAvailable>::Call);
    vm->RegisterFunction("BeginSatietySync38", "PSQAppearance", BeginSatiety);
    vm->RegisterFunction("SyncSatietyPerks38", "PSQAppearance", runtime34::Bind<SyncPerks>::Call);
}
}
