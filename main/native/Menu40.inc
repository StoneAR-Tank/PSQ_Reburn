namespace menu40 {
using Job = appearance22::Job;
using Task = appearance22::Task;
using Armor = RE::TESObjectARMO;
using Tag = RE::StaticFunctionTag;

// Negative requests the compatibility lookup, zero rejects. Zero is a valid
// menu choice (disable); 100 is an outfit, even on the horn page.
int Admission(Job& j, int part, int choice) {
    if (part < 0 || part > 4 || choice < 0) return 0;
    if(choice>=scarlet::headBase){
        const int family=IsUBEActor(nullptr,j.actor?j.actor:j.prop<RE::Actor>("PlayerRef"));
        return family>=0 && weilong::form<RE::TESGlobal>(0xcc30) && scarlet::validPart(part,choice,family==1);
    }
    if(choice>=weilong::crownBase)return part==3 && choice-weilong::crownBase<=int(weilong::crownBundles.size()) &&
        weilong::ready() && weilong::form<RE::TESGlobal>(0xcc30) && IsUBEActor(nullptr,j.actor?j.actor:j.prop<RE::Actor>("PlayerRef"))==0;
    if(choice>=weilong::menuBase){
        std::array<int,15> ids{};
        return weilong::ready() && IsUBEActor(nullptr,j.actor?j.actor:j.prop<RE::Actor>("PlayerRef"))==0 &&
            scarlet::mainBundle(part,choice-weilong::menuBase,ids);
    }
    if (choice == 0) return 1;
    int horns = 0;
    if (part == 3 && choice > 8 && choice != 100) {
        if (!j.flag("OptionalHornCatalogReady")) return -1;
        horns = j.integer("OptionalHornCount");
    }
    if (!OutfitSelectionAllowed(nullptr, part, choice, horns, true)) return 0;
    switch (outfitPerks38::ChoiceAvailable(j, part, choice)) {
    case outfitPerks38::Unavailable: return 0;
    case outfitPerks38::Available: return 1;
    case outfitPerks38::ReadSavedPart: {
        auto* item = cache39::CachedPart(nullptr, j.quest, choice, part, -1, false);
        return item == j.quest ? -1 : item != nullptr;
    }
    default: return -1;
    }
}

int Check(Tag*, RE::TESQuest* quest, int part, int choice) {
    Job j;
    j.quest = quest;
    j.q = quest ? GameplayQuest(quest) : nullptr;
    if (!j.q) return -1;
    try { return Admission(j, part, choice); }
    catch (const std::exception&) { return -1; }
}

// An ordinary outfit choice in human form changes saved selections only.
// Keep edits that need race sync, migration or an appearance ticket on the full route.
int SavedLegacyCrown(Job& j);
scarlet::WardrobeSelection currentSet(Job& j,int part);
Armor* wing18(Job& j,RE::TESDataHandler& data,int family,int choice){
    if(choice<1||choice>19)return nullptr;
    if(choice<=8)return outfitPlanner28::Choice(data,j.q,family==1,choice,5);
    Armor* next=nullptr;
        constexpr std::array wings{"SuccubusDragonWingsCommon", "SuccubusDragonWingsBoss", "SuccubusDragonWingsForest",
            "SuccubusDragonWingOdaviing", "SuccubusDragonWingsParthurnax", "SuccubusDragonWingsSnow",
            "SuccubusDragonWingsTundra", "SuccubusDragonWingsUnderskin", "SuccubusDragonWingsAlduin",
            "SuccubusDragonWingsBloody", "SuccubusFairyWings"};
        bool available = choice == 19 ? external33::HasFairyWings(nullptr) : external33::HasDragonWings(nullptr);
        if (available) next = j.prop<Armor>(wings[choice - 9]);
    return next;
}
auto headPlan18(Job& j,int action,int legacy,int family){
    using namespace psq::scarlet;
    const int oldChoice=weilong::crownChoice();
    const auto oldHead=scarlet::current(legacy);
    auto h=oldHead;
    using Result=std::optional<decltype(h)>;
    if(action==undoBase+3){
        const auto recent=scarlet::history(3);
        if(!recent.available(currentSet(j,3)))return Result{};
        std::copy_n(recent.before.ids.begin(),4,h.piece.begin());
    }else if(action==clearBase+3)h={};
    else if(action>=headBase){
        int col=(action-headBase)/100, index=(action-headBase)%100;
        if(col<0 || col>=4)return Result{};
        auto list=scarlet::headItems(col,family==1);
        if(index>=int(list.size()))return Result{};
        h.piece[col]=list[index];
    }else{
        // An outfit preset leaves independently chosen blindfold and horns alone.
        h=scarlet::fromPreset(action-weilong::crownBase);
        h.piece[3]=oldHead.piece[3];
    }
    if(family==1)for(auto& item:h.piece)if(item<65536)item=0;
    if(!legacy && oldHead.piece==h.piece)return Result{oldHead};
    h.proxy=h.empty()?0:oldChoice==12?11:12;
    return Result{h};
}
void commitHead18(const auto& h){
    scarlet::update([&](auto& state){state.head=h;});
    scarlet::customUsed=h.proxy!=0;
    weilong::write(32,h.proxy);
}
int SaveHumanSelection(RE::Actor* actor, RE::TESQuest* quest, int part, int choice) {
    if (!quest || !actor || !actor->Is3DLoaded() || actor->IsDead() || !IsReady(nullptr) ||
        part < 0 || part > 5 || (part!=5 && (choice<0 || outfitPlanner28::MissingPart42(choice,part))))
        return -1;
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* race = actor->GetRace();
    const int family = IsUBEActor(nullptr,actor);
    if (!data || !race || family < 0 ||
        race == data->LookupForm<RE::TESRace>(843140,"Skyrim.esm") ||
        race == data->LookupForm<RE::TESRace>(10298,"Dawnguard.esm")) return -1;
    Job j;
    j.quest=quest;
    j.actor=actor;
    j.q=GameplayQuest(quest);
    if (!j.q) return -1;
    try {
        for (const char* field : {"IsHenshined","IsHenshinchu","AppearanceEditBusy","AppearanceRecoveryPending",
            "AppearanceRecoveryInProgress","BodySelectionRefreshBusy","StatPoolEditBusy","UninstallPrepared","UninstallCleanupBusy"}) {
            auto& state=j.field(field);
            if (!state.IsBool() || state.GetBool()) return -1;
        }
        if (j.prop<RE::Actor>("PlayerRef") != actor || j.prop<RE::TESRace>("PlayerAppearanceRace") != race ||
            external33::Airborne(nullptr,quest) != 0 ||
            (!j.flag("AlternateStartReleased") && data->LookupForm<RE::TESQuest>(3503,"Alternate Start - Live Another Life.esp")))
            return -1;
        if(part==5){
            if(choice==INT_MIN||choice>19||j.integer("AWUWingID")>0)return -1;
            if(choice>0&&choice<=8&&outfitPerks38::ChoiceAvailable(j,5,choice)!=outfitPerks38::Available)return -1;
            auto* item=wing18(j,*data,family,choice);
            if((choice>0&&!item)||(choice<0&&!runtime34::AnimatedWing(nullptr,-choice)))return 0;
            auto& slot=j.field("PSQSuccubusWings");auto& on=j.field("HenshinWings");auto& id=j.field("AWUWingID");
            if(!on.IsBool()||!id.IsInt()||(!slot.IsObject()&&!slot.IsNoneObject()))return -1;
            if(choice)slot.Pack(item);
            on.SetBool(choice!=0);id.SetSInt(choice<0?-choice:0);
            return 1;
        }
        auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
        if (!sources || sources->size()!=5 || !(*sources)[part].IsInt()) return -1;
        if (part==3 && SavedLegacyCrown(j)) return -1;
        const int admission=Admission(j,part,choice);
        if (admission != 1) return admission;
        if(choice>=weilong::menuBase){
            const auto old=currentSet(j,part);
            if(part==3){
                if(choice<weilong::crownBase)return -1;
                auto h=headPlan18(j,choice,0,family);
                if(!h)return 0;
                if(h->piece==scarlet::current(0).piece)return 1;
                if(h->proxy&&!scarlet::compose(*h))return 0;
                commitHead18(*h);
            }else{
                if(choice>=weilong::crownBase)return -1;
                std::array<int,15> after{},before{};
                if(!scarlet::mainBundle(part,choice-weilong::menuBase,after))return -1;
                auto& item=j.field(outfitPlanner28::pieceFields[part]);
                auto& flag=j.field(outfitPlanner28::toggleFields[part]);
                if(!flag.IsBool()||(!item.IsObject()&&!item.IsNoneObject()))return -1;
                for(int i=0;i<15;++i)if(weilong::groups[i]==part)before[i]=weilong::read(i);
                auto apply=[&](auto& ids){
                    for(int i=0;i<15;++i)if(weilong::groups[i]==part)weilong::write(i,ids[i]);
                    return weilong::rebuild(part);
                };
                auto* next=apply(after);if(!next){apply(before);return 0;}
                (*sources)[part].SetSInt(101);item.Pack(next);flag.SetBool(true);weilong::write(15,0);
            }
            scarlet::remember(part,old,currentSet(j,part),choice==scarlet::undoBase+part);
            return 1;
        }
        auto* previous=cache39::ResolvePart(nullptr,quest,nullptr,part,true);
        if (previous==quest) return -1;
        auto* next=choice && choice<=8 ? outfitPlanner28::Choice(*data,j.q,family==1,choice,part) : nullptr;
        if(choice>8){
            auto* resolved=cache39::CachedPart(nullptr,quest,choice,part,-1,false);
            if(resolved==quest)return -1;
            next=resolved?resolved->As<Armor>():nullptr;
        }
        if (choice && !next) return 0;
        const bool selected=runtime34::PartSelected(j,part);
        if (selected==(choice>0) && (!choice || (previous==next && (*sources)[part].GetSInt()==choice))) return 1;
        const bool leavingBundle=part!=3 && selected && (*sources)[part].GetSInt()==101;
        scarlet::WardrobeSelection old;
        if(leavingBundle)old=currentSet(j,part);
        int result=WriteOutfitChoice(j.q,part,choice,choice ? next : (previous ? previous->As<Armor>() : nullptr));
        if(leavingBundle && result>0)scarlet::remember(part,old,currentSet(j,part),false);
        return result;
    } catch (const std::exception&) { return -1; }
}

// Mirror CanUseResolvedTransformPart, including the user's forced protection
// for non-UBE races. Unknown/compacted records use the installed provider.
Task Supported(Job& j, RE::TESDataHandler* data, int family, int policy, int part, Armor* item) {
    if (!item) co_return 0;
    if (part >= 3 || policy == 0) co_return 1;
    if (policy == 1 && family == 0) co_return 0;
    if (policy == 1 && family == 1 && data) {
        const auto entry = outfitPlanner28::Identify(*data, item);
        if (entry.selection) co_return entry.ube;
    }
    const auto result = co_await j.method(j.q, "CanUseResolvedTransformPart", part, item);
    co_return result.IsBool() && result.GetBool();
}

Task Release(Job& j, Armor* previous) {
    if (!previous) co_return 1;
    auto* originals = j.prop<RE::BGSListForm>("OrgArmorList");
    if (!originals) co_return -1; // Never claim an unverified original.
    if (originals->HasForm(previous)) co_return 1;
    int index = -1;
    if (j.flag("TransformInventoryLedgerReady")) {
        const auto items = outfitPlanner28::ArrayField(j.q, "TransformInventoryItems");
        if (!items) co_return -1;
        for (unsigned i = 0; i < items->size(); ++i) {
            if (outfitPlanner28::AsArmor(&(*items)[i]) == previous) { index = int(i); break; }
        }
    }
    co_return co_await appearance22::ReleaseClaim24(j, previous, index);
}

Task Equip(Job& j, int family, int part, Armor* item, int policy = -1) {
    if (!item) co_return 1;
    auto* data = RE::TESDataHandler::GetSingleton();
    const auto slot = data ? outfitPlanner28::Identify(*data, item) : outfitPlanner28::catalog::Slot{};
    const bool independent = part == 5 && outfitPlanner28::IndependentWing(j.q, item);
    const bool samePart = family >= 0 && slot.selection && slot.part == part && slot.ube == (family == 1);
    if ((samePart || independent) && (co_await Supported(j, data, family, policy, part, item)) == 1) {
        if (family != IsUBEActor(nullptr, j.actor)) co_return -1;
        const int equipped = EquipLedgerPart(nullptr, j.actor, item, j.race, j.quest, j.owner, j.epoch, j.busy);
        if (equipped != 0) co_return equipped;
    }
    // Older equipment ledgers and foreign replacements may need the provider
    // to initialize its cache or resolve an item specific to the active body.
    if (family != IsUBEActor(nullptr, j.actor)) co_return -1;
    co_await j.method(j.q, "EnsurePlayerTransformEquipment", item, j.owner, j.busy);
    co_return 1;
}

constexpr bool IsolatedSlots(int part, unsigned mask) {
    constexpr std::array masks{0u, (1u << 7 | 1u << 8), (1u << 3 | 1u << 4), 1u << 14, 1u << 10};
    const unsigned allowed = part >= 0 && part < int(masks.size()) ? masks[part] : 0u;
    return mask && (mask & ~allowed) == 0;
}
static_assert(IsolatedSlots(1, 0x180) && IsolatedSlots(2, 0x18));
static_assert(IsolatedSlots(3, 1u << 14) && IsolatedSlots(4, 1u << 10));
static_assert(!IsolatedSlots(1, 0x184) && !IsolatedSlots(2, 0x19)); // torso/head overlap
static_assert(!IsolatedSlots(0, 0x18) && !IsolatedSlots(1, 0) && !IsolatedSlots(2, 0x180));
static_assert(!IsolatedSlots(3, (1u << 14) | 1u) && !IsolatedSlots(4, 1u << 14));

bool IsolatedArmor(int part, Armor* armor) {
    if (!armor || !IsolatedSlots(part, armor->GetSlotMask().underlying()) || armor->armorAddons.empty()) return false;
    for (auto* addon : armor->armorAddons)
        if (!addon || !IsolatedSlots(part, addon->GetSlotMask().underlying())) return false;
    return true;
}

// Skip a full actor rebuild only when the replacement is already
// attached in 3D. EquipObject may queue the render update; an unconfirmed
// result, old mesh, mixed slot, empty slot or missing view keeps the full refresh.
bool IsolatedReplacementAttached(Job& j, int part, Armor* previous, Armor* next) {
    if ((previous != next && !IsolatedArmor(part, previous)) || !IsolatedArmor(part, next) ||
        !j.actor->Is3DLoaded() || !j.actor->Get3D(false)) return false;
    for (bool first : {false,true}) {
        if (first && !j.actor->Get3D(true)) continue;
        const auto& biped = j.actor->GetBiped(first);
        if (!biped) return false;
        bool attached = false;
        for (unsigned i = 0; i < 32; ++i) {
            const auto& slot = biped->objects[i];
            if (!slot.partClone) continue;
            if (previous != next && slot.item == previous) return false;
            if (slot.item == next) attached = true;
        }
        if (!attached) return false;
    }
    return true;
}

Task Edit(Job& j);
int SavedLegacyCrown(Job& j);
scarlet::WardrobeSelection currentSet(Job& j,int part){
    scarlet::WardrobeSelection s;
    if(part<0 || part>4 || !j.actor || !j.actor->GetRace())return s;
    s.family=IsUBEActor(nullptr,j.actor);
    s.race=j.actor->GetRace()->GetFormID();
    if(part==3){
        auto head=scarlet::current(SavedLegacyCrown(j));
        s.source=head.empty()?0:101;
        std::copy(head.piece.begin(),head.piece.end(),s.ids.begin());
    }else{
        s.source=runtime34::PartSelected(j,part)?runtime34::PartSource(j,part):0;
        if(s.source==101)for(int k=0;k<15;++k)if(weilong::groups[k]==part)s.ids[k]=weilong::read(k);
    }
    return s;
}
Task Bundle(Job& j){
    int part=j.menuPart,choice=j.menuChoice;
    if(Admission(j,part,choice)!=1 || j.flag("IsHenshinchu") || !runtime34::EnsureSources(j))co_return 0;
    auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
    if(!sources || sources->size()!=5)co_return 0;
    auto* previous=j.prop<Armor>(outfitPlanner28::pieceFields[part]);
    const bool live=j.flag("IsHenshined");
    const auto state=live && previous?ReadArmorState(nullptr,j.actor,previous):std::vector<int>{0,0};
    if(state.size()!=2 || state[0]<0)co_return 0;
    const bool worn=state[1]!=0;
    auto* originals=j.prop<RE::BGSListForm>("OrgArmorList");
    if(worn && (!originals || originals->HasForm(previous)))co_return 0;
    std::array<int,15> before{},after{};
    for(int i=0;i<15;++i)if(weilong::groups[i]==part)before[i]=weilong::read(i);
    if(choice==scarlet::undoBase+part){
        if(part==3)co_return 0;
        const auto recent=scarlet::history(part);
        if(!recent.available(currentSet(j,part)))co_return 0;
        if(recent.before.source!=101){
            j.menuChoice=recent.before.source;
            co_return co_await Edit(j);
        }
        // Old saves may contain a custom set. Keep its IDs, but never apply a
        // foreign, missing or conflicting component to the shared armor.
        after=recent.before.ids;
        for(int k=0;k<15;++k)if(after[k]){
            if(weilong::groups[k]!=part || !scarlet::indexInSlot(k,after[k]) || !scarlet::source(after[k]))co_return 0;
            for(int c=0;c<k;++c)if(scarlet::conflicts(k,c,after[k],after[c]))co_return 0;
        }
    }else if(!scarlet::mainBundle(part,choice-weilong::menuBase,after))co_return 0;
    if(before==after && (*sources)[part].GetSInt()==101 && runtime34::PartSelected(j,part) &&
        (part!=3 || j.field("OptionalHornSelectedKey").GetString().empty()) &&
        previous && previous==weilong::part(part) && (!live || worn))co_return 1;
    // The bundled item keeps the same FormID. Detach the OLD addon list first.
    if(worn && (co_await Release(j,previous))<=0)co_return 0;
    if(!j.current())co_return -1;
    auto apply=[&](auto& values){
        for(int i=0;i<15;++i)if(weilong::groups[i]==part)weilong::write(i,values[i]);
        return weilong::rebuild(part);
    };
    auto* next=apply(after);
    int equipped=next?1:0;
    if(next && live){
        equipped=EquipLedgerPart(nullptr,j.actor,next,j.race,j.quest,j.owner,j.epoch,j.busy);
        if(!equipped){
            co_await Equip(j,0,part,next);
            const auto observed=ReadArmorState(nullptr,j.actor,next);
            equipped=observed.size()==2 && observed[1]>0;
        }
    }
    if(!j.current())co_return -1;
    if(equipped<=0){
        apply(before);
        if(worn)co_await Equip(j,0,part,previous);
        co_return 0;
    }
    (*sources)[part].SetSInt(101);
    j.field(outfitPlanner28::pieceFields[part]).Pack(next);
    j.field(outfitPlanner28::toggleFields[part]).SetBool(true);
    if(part==3)j.field("OptionalHornSelectedKey").SetString("");
    weilong::write(15,0);
    if(live)co_await j.engine(j.actor,"Actor","QueueNiNodeUpdate");
    SKSE::log::info("PSQ panel outfit bundle part={} bundle={} transformed={} previousWorn={}",part,choice-weilong::menuBase,live,worn);
    co_return 1;
}
Task Edit(Job& j) {
    const int part = j.menuPart;
    const int choice = outfitPlanner28::MissingPart42(j.menuChoice,part) ? 0 : j.menuChoice;
    if (part < 0 || part > 4 || choice < 0) co_return -1;
    const int family = IsUBEActor(nullptr, j.actor);
    const auto sameFamily = [&] { return family == IsUBEActor(nullptr,j.actor); };
    // Ticket acquisition can yield while race, catalog or body ownership changes.
    const int admission = Admission(j, part, choice);
    if (!admission) co_return 0;
    if (admission < 0) {
        int horns = 0;
        if (part == 3 && choice > 8 && choice != 100)
            horns = (co_await j.method(j.q, "GetOptionalHornCount")).GetSInt();
        if (!OutfitSelectionAllowed(nullptr, part, choice, horns, true)) co_return 0;
        if (!(co_await j.method(j.q, "CanUseTransformOutfitChoice", part, choice)).GetBool()) co_return 0;
    }
    if (!runtime34::EnsureSources(j)) co_await j.method(j.q, "EnsureTransformPartSources");
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* found = cache39::ResolvePart(nullptr, j.quest, nullptr, part, true);
    Armor* previous = nullptr;
    if (found == j.quest)
        previous = (co_await j.method(j.q, "GetTransformPartArmorCompat38", part)).Unpack<Armor*>();
    else if (found) previous = found->As<Armor>();
    if (!previous && part==4 && data) {
        auto* raw=j.prop<Armor>(outfitPlanner28::pieceFields[part]);
        if(raw && outfitPlanner28::MissingPart42(outfitPlanner28::Identify(*data,raw).selection,part)) previous=raw;
    }
    const bool emptyHelena = outfitPlanner28::MissingPart42(j.menuChoice,part);
    Armor* next = emptyHelena ? nullptr : previous;
    if (choice) {
        found = cache39::CachedPart(nullptr, j.quest, choice, part, j.owner, true);
        if (found == j.quest)
            next = (co_await j.method(j.q, "GetCachedOutfitPartCompat38", choice, part, j.owner, true)).Unpack<Armor*>();
        else next = found ? found->As<Armor>() : nullptr;
        if (data && family >= 0 && choice >= 1 && choice <= 8)
            next = outfitPlanner28::Choice(*data, j.q, family == 1, choice, part);
        if (!next) co_return 0;
    }
    int policy = -1;
    if (part < 3 && (previous || next)) {
        if (family == 1) policy = 1; // UBE preserves the body for every policy mode.
        else {
            auto mode = co_await j.global("StorageUtil", "GetIntValue", j.form(), appearance22::String("PSQ_RaceAppearanceMode"), 0);
            if (mode.IsInt()) policy = external33::RacePolicy(nullptr, j.actor, mode.GetSInt(), 0);
        }
    }
    bool wasEnabled = runtime34::PartSelected(j, part);
    if (wasEnabled) wasEnabled = (co_await Supported(j, data, family, policy, part, previous)) == 1;
    int source = runtime34::PartSource(j, part);
    if (source == INT_MIN) source = (co_await j.method(j.q, "GetTransformPartSource", part)).GetSInt();
    bool softBody = false;
    if (j.flag("IsHenshined") && (!j.flag("GTSoftbodyCacheReady") || j.flag("GTSoftbodyCacheAvailable")))
        softBody = (co_await j.method(j.q, "GTSoftbodyOwnsAppearance")).GetBool();
    if (!sameFamily()) co_return -1;
    const int actions = SetOutfitSelection(nullptr, j.actor, j.quest, j.race, j.owner, j.epoch,
        part, choice, previous, next, wasEnabled, source, softBody);
    if (actions <= 0) co_return 0;
    if (emptyHelena) {
        auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
        if (!sources || sources->size()!=5 || !(*sources)[4].IsInt()) co_return -1;
        (*sources)[4].SetSInt(j.menuChoice);
        j.field("HenshinTail").SetBool(false);
    }
    if (!(actions & 2)) co_return 1;

    const bool normalized = j.flag("PSQOutfitModelsNormalized");
    if (!normalized && !outfitPerks38::NormalizeSources(j, j.owner, true))
        co_await j.method(j.q, "ApplyPSQOutfitBodyModels", j.flag("HenshinBody"), j.owner, true);
    if (!sameFamily()) co_return -1;
    if ((actions & 4) && (co_await Release(j, previous)) < 0) co_return -1;
    if ((actions & 8) && (co_await Equip(j, family, part, next, policy)) < 0) co_return -1;
    if (!sameFamily()) co_return -1;
    const bool replacing = (actions & 12) == 12;
    const bool sameMesh = wasEnabled && previous == next && (actions & 12) == 8;
    const bool attached = normalized && (replacing || sameMesh) && IsolatedReplacementAttached(j, part, previous, next);
    const auto refreshStart = appearance22::Clock24::now();
    double eyeMs = 0;
    if (!attached) {
        co_await j.engine(j.actor, "Actor", "QueueNiNodeUpdate");
        if (j.flag("HenshinEyes") || j.integer("HeartEyeCatalogVersion") < 1) {
            const auto eyeStart = appearance22::Clock24::now();
            // We already hold the same quest, race and operation ticket as the
            // eye job. Do not re-enter Papyrus to start and wait on a second job.
            co_await recovery40::Eyes(j,false);
            eyeMs = appearance22::Millis24(eyeStart);
        }
    }
    if (j.diagnostics) SKSE::log::info("[PSQ-PERF] menu.outfit40 owner={} epoch={} part={} choice={} family={} refresh={} refreshMs={:.1f} eyesMs={:.1f}",
        j.owner, j.epoch, part, choice, family, attached ? "part-attached" : "actor", appearance22::Millis24(refreshStart), eyeMs);
    co_return 1;
}

// ApplyPlayerWingChoice is a separate MCM action, including external wing
// spells whose (negative) menu IDs are independent of body and outfit.
Task Wing(Job& j) {
    const int choice = j.menuChoice;
    if (choice == INT_MIN || choice > 19 || j.flag("IsHenshinchu")) co_return -1;
    const int family = IsUBEActor(nullptr, j.actor);
    Armor* next = nullptr;
    RE::SpellItem* awu = nullptr;
    if (choice < 0) awu = runtime34::AnimatedWing(nullptr, -choice);
    else if (choice >= 1 && choice <= 8) {
        int status = outfitPerks38::ChoiceAvailable(j, 5, choice);
        if (status == outfitPerks38::Unavailable) co_return -3;
        if (status == outfitPerks38::Legacy || status == outfitPerks38::ReadSavedPart)
            if (!(co_await j.method(j.q, "CanUseTransformOutfitChoice", 5, choice)).GetBool()) co_return -3;
        auto* data = RE::TESDataHandler::GetSingleton();
        if (family >= 0 && data)
            next = outfitPlanner28::Choice(*data, j.q, family == 1, choice, 5);
        else next = (co_await j.method(j.q, "GetOutfitWings", choice)).Unpack<Armor*>();
    } else if (choice > 0) {
        if(auto* d=RE::TESDataHandler::GetSingleton())next=wing18(j,*d,family,choice);
    }
    if (IsUBEActor(nullptr, j.actor) != family) co_return -1;
    auto* previous = j.prop<Armor>("PSQSuccubusWings");
    auto* original = j.prop<Armor>("OrgWings");
    int actions = MenuWingCommit(nullptr, j.quest, j.owner, j.epoch, j.busy, choice, next, awu, previous, original);
    if (actions <= 0) co_return actions;
    if ((actions & 2) && (co_await Release(j, previous)) < 0) co_return -1;
    // The AWU script owns its effects and controls. Preserve its mutation
    // order between taking off the old wing and restoring/equipping armor.
    if (actions & 4) co_await j.method(j.q, "SyncAWUWing");
    if (IsUBEActor(nullptr, j.actor) != family) co_return -1;
    if ((actions & 16) && original) {
        auto live = ReadArmorState(nullptr, j.actor, original);
        int count = live.size() == 2 ? live[0] :
            (co_await j.engine(j.actor, "ObjectReference", "GetItemCount", static_cast<RE::TESForm*>(original))).GetSInt();
        if (IsUBEActor(nullptr, j.actor) != family) co_return -1;
        if (count > 0)
            co_await j.engine(j.actor, "Actor", "EquipItem", static_cast<RE::TESForm*>(original), false, true);
    }
    if ((actions & 8) && (co_await Equip(j, family, 5, next)) < 0) co_return -1;
    co_return 1;
}

Task Set(Job& j) {
    const int selection = j.menuChoice == 0 ? 4 : j.menuChoice;
    if (selection < 1 || selection > 8 || j.flag("IsHenshinchu")) co_return 0;
    if (j.flag("IsHenshined") && (!j.flag("GTSoftbodyCacheReady") || j.flag("GTSoftbodyCacheAvailable")) &&
        (co_await j.method(j.q, "GTSoftbodyOwnsAppearance")).GetBool()) {
        co_await j.global("Debug", "Notification", appearance22::String("$PSQ_GTAppearanceBusy"));
        co_return 0;
    }
    const int family = IsUBEActor(nullptr, j.actor);
    auto legacy = [&] { return j.method(j.q, "ApplySuccubusOutfitSelectionCoreCompat39", selection, j.owner, j.busy); };
    if (family < 0) co_return (co_await legacy()).GetBool();
    if (!runtime34::EnsureSources(j)) co_await j.method(j.q, "EnsureTransformPartSources");
    if (!j.flag("OptionalHornCatalogReady")) {
        auto sources = outfitPlanner28::ArrayField(j.q, "TransformPartSources");
        if (!j.field("OptionalHornSelectedKey").GetString().empty() ||
            (sources && sources->size() == 5 && (*sources)[3].IsInt() && (*sources)[3].GetSInt() > 8 && (*sources)[3].GetSInt() != 100))
            co_await j.method(j.q, "EnsureOptionalHornCatalog");
    }
    if (IsUBEActor(nullptr, j.actor) != family) co_return -1;
    auto parts = outfitPlanner28::ResolveOutfitChoices28(nullptr, j.actor, j.quest, j.race, j.owner, j.epoch, j.busy, selection);
    if (parts.size() != 6) co_return (co_await legacy()).GetBool();
    std::array<Armor*, 6> old{};
    for (size_t i = 0; i < old.size(); ++i) old[i] = j.prop<Armor>(outfitPlanner28::pieceFields[i]);
    if (j.integer("AWUWingID") > 0) parts[5] = nullptr;
    else if (old[5]) parts[5] = old[5];
    bool changed = selection != j.integer("SuccubusOutfitSelection") || !std::equal(old.begin(), old.end(), parts.begin());
    if (changed) {
        if (!appearance22::ClearAppliedBody37(j.q)) co_await j.method(j.q, "ClearAppliedTransformBody", j.owner, j.busy);
        if (!outfitPlanner28::CommitEntryOutfitChoices28(nullptr, j.actor, j.quest, j.race, j.owner, j.epoch,
                j.busy, selection, parts, family)) co_return 0;
        if (j.flag("IsHenshined")) {
            // The catalog orders chest, boots, gloves, horn, tail, wings.
            for (size_t i = 0; i < parts.size(); ++i) {
                if (!j.flag(outfitPlanner28::toggleFields[i]) || parts[i] == old[i]) continue;
                if (IsUBEActor(nullptr, j.actor) != family) co_return -1;
                if ((co_await Release(j, old[i])) < 0) co_return -1;
                if ((co_await Equip(j, family, int(i), parts[i])) < 0) co_return -1;
            }
        }
    }
    if (!j.flag("PSQOutfitModelsNormalized") && !outfitPerks38::NormalizeSources(j, j.owner, j.busy))
        co_await j.method(j.q, "ApplyPSQOutfitBodyModels", changed && j.flag("IsHenshined") && j.flag("HenshinBody"), j.owner, j.busy);
    if (changed) {
        if (j.flag("IsHenshined")) {
            co_await j.engine(j.actor, "Actor", "QueueNiNodeUpdate");
            if (j.flag("HenshinEyes") || j.integer("HeartEyeCatalogVersion") < 1)
                co_await j.method(j.q, "ApplySelectedSuccubusEyes", j.owner, j.busy);
        }
        j.field("OutfitSwitchBusy").SetBool(false);
    }
    co_return 1;
}

// Move an old save's headpiece on its first head edit. The original item
// stays available for removal until its replacement has been equipped.
int SavedLegacyCrown(Job& j){
    return runtime34::PartSelected(j,3) && runtime34::PartSource(j,3)==101 ? weilong::legacyCrown() : 0;
}
#include "ScarletEquip.inc"
Task HeadEdit(Job& j){
    const int choice=j.menuChoice;
    bool editingCrown=choice>=weilong::crownBase;
    if(j.flag("IsHenshinchu") || (editingCrown && Admission(j,3,choice)!=1))co_return 0;
    int legacy=SavedLegacyCrown(j);
    if(legacy || editingCrown){
        int result=co_await SetAdornments(j,editingCrown?choice:weilong::crownBase+legacy,legacy);
        if(result<=0)co_return result;
        if(editingCrown && !legacy)co_return 1;
        if(editingCrown)j.menuChoice=0;
    }
    if(j.menuChoice>=weilong::menuBase)co_return co_await Bundle(j);
    co_return co_await Edit(j);
}
Task WardrobeEdit(Job& j){
    const int part=j.menuPart;
    if(part<0 || part>4 || !j.current() || !j.actor)co_return 0;
    const bool undo=j.menuChoice==scarlet::undoBase+part;
    const auto old=currentSet(j,part);
    int result=0;
    if(part==3)result=co_await HeadEdit(j);
    else if(j.menuChoice>=weilong::menuBase)result=co_await Bundle(j);
    else result=co_await Edit(j);
    if(result>0 && j.current())scarlet::remember(part,old,currentSet(j,part),undo);
    co_return result;
}
int Start(Tag* tag, RE::Actor* actor, RE::TESQuest* quest, int owner, int epoch, int part, int choice) {
    if (part < 0 || part > 4 || choice < 0) return -1;
    return appearance22::StartJob(tag, actor, quest, nullptr, owner, epoch, true, appearance22::menuOutfit40,
        false, 0.f, {}, false, 0, {}, {}, 0, false, part, choice);
}
int StartWardrobe(Tag* tag, RE::Actor* actor, RE::TESQuest* quest, int owner, int epoch, bool busy, int part, int choice) {
    if (part != 5 && part != 6) return -1;
    return appearance22::StartJob(tag, actor, quest, nullptr, owner, epoch, busy, appearance22::menuOutfit40,
        false, 0.f, {}, false, 0, {}, {}, 0, false, part, choice);
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("OutfitAdmission40", "PSQAppearance", Check);
    vm->RegisterFunction("StartOutfitEdit40", "PSQAppearance", Start);
    vm->RegisterFunction("StartWardrobe40", "PSQAppearance", StartWardrobe);
}
}

namespace appearance22 {
Task MenuOutfit40(Job& j) {
    if (j.menuPart == 5) return menu40::Wing(j);
    if (j.menuPart == 6) return menu40::Set(j);
    if(j.menuChoice>=weilong::menuBase && (j.menuPart!=3 || j.menuChoice>=weilong::crownBase))return menu40::WardrobeEdit(j);
    if(j.menuPart==3)return menu40::HeadEdit(j);
    if(j.menuPart>=0 && j.menuPart<5 && runtime34::PartSelected(j,j.menuPart) &&
        runtime34::PartSource(j,j.menuPart)==101)return menu40::WardrobeEdit(j);
    return menu40::Edit(j);
}
}
