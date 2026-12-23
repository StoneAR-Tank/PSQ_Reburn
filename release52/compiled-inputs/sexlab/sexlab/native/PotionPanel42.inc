namespace potion42 {
using namespace psq::potions;
constexpr auto scope = 'PSQA';
constexpr auto record = 'BTTL';
std::mutex reserveLock;
Units reserve{};
bool loading{}, autoQueued{};
unsigned world{};
std::atomic_uint changes{};

void Revert(SKSE::SerializationInterface*) {
    tattooVisibility42::flowOn=true;
    tattooVisibility42::preferBelly=false;
    dsr52::reset();
    scarlet::set({});
    std::scoped_lock guard(reserveLock);
    reserve = 0;
    autoQueued = false;
    ++world;
    ++changes;
    tattooVisibility42::transformOnly = false;
    externalFormCompat::Reset();
    psq::drain::resetState();
}
void Save(SKSE::SerializationInterface* serialization) {
    if(tattooVisibility42::preferBelly && !serialization->WriteRecord(tattooVisibility42::bellyRecord,1,std::uint8_t{1}))
        SKSE::log::warn("[PSQ-InkChoice] Could not save classic selection");
    if(!tattooVisibility42::flowOn && !serialization->WriteRecord(tattooVisibility42::flowRecord,1,std::uint8_t{0}))
        SKSE::log::warn("[PSQ-InkFlow] could not save preference");
    const auto ds=dsr52::get();
    if((ds.profile||ds.grants||ds.parts!=psq::seducer::Settings{}.parts) &&
       !serialization->WriteRecord(dsr52::record,1,ds))SKSE::log::warn("[PSQ-DSR] settings not saved");
    if(auto value=scarlet::get();value!=psq::scarlet::State{} && !serialization->WriteRecord(scarlet::record,scarlet::version,value))SKSE::log::error("[PSQ-UI] Could not save panel settings");
    std::scoped_lock guard(reserveLock);
    if (reserve && !serialization->WriteRecord(record, 1, reserve))
        SKSE::log::error("[PSQ-Alchemy] Failed to save potion reserve");
    if (tattooVisibility42::transformOnly && !serialization->WriteRecord(tattooVisibility42::record, 1, std::uint8_t{1}))
        SKSE::log::error("[PSQ-Tattoo] Failed to save tattoo visibility");
    if (const auto extState = externalFormCompat::CosaveValue();
        extState && !serialization->WriteRecord(psq::externalForm::cosaveRecord, 1, extState))
        SKSE::log::error("[PSQ-ExternalForm] Failed to save external transformation resume state");
    const std::uint8_t protectLovedFlag = psq::drain::protectLoved.load(std::memory_order_relaxed) ? 1 : 0;
    if (!serialization->WriteRecord(psq::drain::cosaveRecord, 1, protectLovedFlag))
        SKSE::log::error("[PSQ-Drain] Failed to save loved-target drain protection");
}
void Load(SKSE::SerializationInterface* serialization) {
    Revert(serialization);
    std::uint32_t type, version, length;
    while (serialization->GetNextRecordInfo(type, version, length)) {
        if(type==tattooVisibility42::bellyRecord){
            std::uint8_t flag{};
            if(version==1 && length==1){
                auto n=serialization->ReadRecordData(&flag,1);
                tattooVisibility42::preferBelly=psq::inkChoice::loadLegacy(version,length,n,flag);
            }
            continue;
        }
        if(type==tattooVisibility42::flowRecord){
            std::uint8_t flag=1;
            if(version==1&&length==1&&serialization->ReadRecordData(&flag,1)==1&&flag<=1)
                tattooVisibility42::flowOn=flag!=0;
            continue;
        }
        if(type==dsr52::record){
            psq::seducer::Settings state{};
            if(version==1&&length==sizeof(state)&&serialization->ReadRecordData(&state,length)==length&&state.valid())
                dsr52::set(state);
            continue;
        }
        if(type==scarlet::record){
            psq::scarlet::State value;
            const bool known=(version==1 && length==offsetof(psq::scarlet::State,wheel)) || (version==psq::scarlet::version && length==sizeof(value));
            if(known && serialization->ReadRecordData(&value,length)==length && value.validOnLoad())scarlet::set(value);
            else SKSE::log::warn("[PSQ-UI] Invalid panel settings record ignored");
            continue;
        }
        if (type == tattooVisibility42::record) {
            std::uint8_t setting{};
            if (version == 1 && length == sizeof(setting) &&
                serialization->ReadRecordData(setting) == sizeof(setting) && setting <= 1)
                tattooVisibility42::transformOnly = setting == 1;
            continue;
        }
        if (type == psq::externalForm::cosaveRecord) {
            std::uint8_t extState{};
            if (version == 1 && length == sizeof(extState) &&
                serialization->ReadRecordData(extState) == sizeof(extState) && extState <= 2)
                externalFormCompat::RestoreCosave(extState);
            continue;
        }
        if (type == psq::drain::cosaveRecord) {
            std::uint8_t protectLovedFlag{};
            if (version == 1 && length == sizeof(protectLovedFlag) &&
                serialization->ReadRecordData(protectLovedFlag) == sizeof(protectLovedFlag) && protectLovedFlag <= 1)
                psq::drain::protectLoved.store(protectLovedFlag == 1, std::memory_order_relaxed);
            continue;
        }
        Units saved;
        if (type != record || version != 1 || length != sizeof(saved) ||
            serialization->ReadRecordData(saved) != sizeof(saved) || saved < 0 || saved > limit) continue;
        std::scoped_lock guard(reserveLock);
        reserve = saved;
        ++changes;
    }
}
void Loading(bool pending) {
    std::scoped_lock guard(reserveLock);
    if (pending) {
        reserve = 0;
        tattooVisibility42::transformOnly = false;
        externalFormCompat::Reset();
        psq::drain::resetState();
    }
    loading = pending;
    autoQueued = false;
    ++world;
    ++changes;
}

struct Context {
    RE::BSTSmartPointer<RE::BSScript::Object> script;
    RE::PlayerCharacter* player{};
    bool enabled{}, autoMode{}, manualMode{};
    float percent{}, capacity{}, energy{}, threshold{}, efficiency{};
};
Context Read(RE::TESQuest* quest = nullptr) {
    Context state;
    try {
    runtime34::Job j;
    j.quest = quest ? quest : weilong::form<RE::TESQuest>(0xD62);
    if (j.quest) state.script = j.q = GameplayQuest(j.quest);
    state.player = RE::PlayerCharacter::GetSingleton();
    if (!ready || !j.q || !state.player) return state;
    state.enabled = runtime34::Succubus(j) && !j.flag("UninstallPrepared") && !j.flag("UninstallCleanupBusy");
    state.autoMode = j.flag("AutoExtractSemenPotion");
    state.manualMode = j.flag("ExtractSemenPotion");
    state.threshold = j.field("AutoExtractSemenPotionThreshold").GetFloat();
    state.capacity = j.field("MaxEnergy").GetFloat();
    state.energy = runtime34::Global(j, "SuccubusEnergy");
    state.percent = runtime34::EnergyRatio(j) * 100.f;
    state.efficiency=psq::drain::rankBoost(float(runtime34::Rank(j)))*psq::drain::sanitizeMultiplier(j.field("DrainValueMultipliers").GetFloat());
    if(!std::isfinite(state.threshold) || !std::isfinite(state.capacity) || !std::isfinite(state.energy) ||
       !std::isfinite(state.percent) || !std::isfinite(state.efficiency))return {};
    return state;
    } catch(const std::exception& e) {
        SKSE::log::debug("[PSQ-Alchemy] Missing extraction configuration: {}",e.what());
        return {};
    }
}
int count(RE::Actor* actor, RE::TESBoundObject* item) {
    if (!actor || !item) return 0;
    const auto counts = actor->GetInventoryCounts([&](auto& object){return &object == item;});
    const auto it = counts.find(item);
    return it == counts.end() ? 0 : (std::max)(0, it->second);
}
int dispense(const Context& state, bool automaticClaim) {
    if (!state.player || !state.enabled || state.autoMode != automaticClaim ||
        (automaticClaim && !automatic(true, state.percent, state.threshold))) return 0;
    { std::scoped_lock guard(reserveLock); if (loading || !bottles(reserve)) return 0; }
    auto* bottle = weilong::form<RE::AlchemyItem>(0xE1B);
    if (!bottle) return 0;
    const int prior = count(state.player, bottle);
    int requested;
    {
        std::scoped_lock guard(reserveLock);
        if (loading) return 0;
        requested = (std::min)(bottles(reserve), INT_MAX - prior);
        if (!requested) return 0;
        reserve -= Units{requested} * perBottle;
    }
    state.player->AddObjectToContainer(bottle, nullptr, requested, nullptr);
    const int added = std::clamp(count(state.player, bottle) - prior, 0, requested);
    {
        std::scoped_lock guard(reserveLock);
        reserve += Units{requested - added} * perBottle;
        ++changes;
    }
    if (added) {
        SKSE::log::info("[PSQ-Alchemy] Extracted {} bottles, auto={}", added, automaticClaim);
        if (automaticClaim && bottle->GetName()) RE::SendHUDMessage::ShowHUDMessage(std::format("{} ×{}", bottle->GetName(), added).c_str());
    }
    return added;
}
void QueueAuto() {
    auto* tasks=SKSE::GetTaskInterface();
    if(!tasks)return;
    unsigned generation;
    {
        std::scoped_lock guard(reserveLock);
        if (loading || autoQueued || !bottles(reserve)) return;
        generation = world;
        autoQueued = true;
    }
    tasks->AddTask([generation] {
        {
            std::scoped_lock guard(reserveLock);
            if (generation != world || loading) return;
            autoQueued = false;
        }
        try { dispense(Read(), true); }
        catch (const std::exception& error) { SKSE::log::warn("[PSQ-Alchemy] Automatic extraction: {}", error.what()); }
    });
}
float Ratio(runtime34::Job& job) {
    const float ratio = runtime34::EnergyRatio(job);
    if (automatic(job.flag("AutoExtractSemenPotion"), ratio * 100.f,
                  job.field("AutoExtractSemenPotionThreshold").GetFloat())) QueueAuto();
    return ratio;
}
float Route(float amount, bool eligible) {
    if (!eligible || amount <= 0) return amount;
    try {
        const auto state = Read();
        if (!state.enabled || !(state.capacity > 0)) return amount;
        const bool autoReady = automatic(state.autoMode, state.percent, state.threshold);
        Units added;
        {
            std::scoped_lock guard(reserveLock);
            if (loading) return amount;
            added = credit(reserve, amount, (std::max)(0.f, state.capacity - state.energy),
                autoReady || (!state.autoMode && state.manualMode));
            if (added) ++changes;
        }
        if (autoReady) QueueAuto();
        return (std::max)(0.f, amount - float(double(added) / 100.0));
    } catch (const std::exception& error) {
        SKSE::log::warn("[PSQ-Alchemy] Drain settlement: {}", error.what());
        return amount;
    }
}

struct RecipeState {
    RE::AlchemyItem* input{};
    RE::AlchemyItem* output{};
    int cost{}, owned{}, max{};
};
RecipeState RecipeInfo(RE::Actor* player, int index) {
    const auto spec = recipe(index);
    if (!spec.cost) return {};
    auto* source = weilong::form<RE::AlchemyItem>(spec.input);
    auto* result = weilong::form<RE::AlchemyItem>(spec.output);
    if (!source || !result) return {};
    const int owned = count(player, source);
    return {source, result, spec.cost, owned, (std::min)(owned / spec.cost, INT_MAX - count(player, result))};
}
int Craft(const Context& state, int index, int quantity) {
    if (!state.player || !state.enabled || quantity <= 0) return 0;
    const auto entry = RecipeInfo(state.player, index);
    if (quantity > entry.max) return 0;
    const int spent = entry.cost * quantity;
    const int previous = count(state.player, entry.output);
    state.player->RemoveItem(entry.input, spent, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
    const int taken = std::clamp(entry.owned - count(state.player, entry.input), 0, spent);
    if (taken == spent) state.player->AddObjectToContainer(entry.output, nullptr, quantity, nullptr);
    const int added = std::clamp(count(state.player, entry.output) - previous, 0, quantity);
    const int refund = taken - added * entry.cost;
    if (refund > 0) state.player->AddObjectToContainer(entry.input, nullptr, refund, nullptr);
    if (added) SKSE::log::info("[PSQ-Alchemy] Recipe {} yielded {} item(s)", index, added);
    return added;
}
Units balance() {
    std::scoped_lock guard(reserveLock);
    return reserve;
}
}
