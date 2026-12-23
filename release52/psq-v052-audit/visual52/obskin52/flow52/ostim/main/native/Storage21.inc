namespace storage21 {
constexpr auto plugin = "PSQ PlayerSuccubusQuest.esm";
RE::TESGlobal* energy{};
RE::TESObjectREFR* chest{};
RE::GPtr<RE::ContainerMenu> attached;
RE::FxDelegateHandler::CallbackFn* original{};

bool Fits(double used, double unit, double count, double capacity) {
    return std::isfinite(used) && used >= 0 && std::isfinite(unit) && unit >= 0 &&
        std::isfinite(count) && count >= 1 && count == std::floor(count) && std::isfinite(capacity) &&
        used + unit * count <= (std::max)(0.0, capacity) + 0.00001;
}
double Used() {
    double used = 0;
    for (const auto& [form, entry] : chest->GetInventory()) {
        if (entry.first > 0 && entry.second)
            used += double(entry.first) * entry.second->GetWeight();
    }
    return used;
}
void ShowWeight(double used, bool rejected=false) {
    const auto msg = std::format("{} {:.1f} / {:.1f}", rejected ? psq::localization::Display("无法存入，当前储藏负重", "Storage limit reached. Current load:", "収納上限を超えています。現在の収納重量：", "無法存入，當前儲藏負重", "저장할 수 없습니다, 현재 저장 무게") : psq::localization::Display("魅魔储藏负重", "Succubus storage load:", "サキュバス収納の重量：", "魅魔儲藏負重", "서큐버스은 무게를 저장합니다."), used, (std::max)(0.f,energy->value));
    RE::SendHUDMessage::ShowHUDMessage(msg.c_str());
}
void Transfer(const RE::FxDelegateArgs& args) {
    if (!original) return;
    if (attached && chest && energy && RE::ContainerMenu::GetTargetRefHandle() == chest->GetHandle().native_handle()) {
        if (args.GetArgCount() < 2 || !args[1].IsBool()) return;
        if (!args[1].GetBool()) {
            auto* list = attached->GetRuntimeData().itemList;
            auto* selected = list ? list->GetSelectedItem() : nullptr;
            const double used = Used();
            if (!args[0].IsNumber() || !selected || !selected->data.objDesc ||
                !Fits(used,selected->data.objDesc->GetWeight(),args[0].GetNumber(),energy->value)) {
                ShowWeight(used,true);
                return;
            }
        }
    }
    original(args);
}
void Detach() {
    if (attached && attached->fxDelegate) {
        auto* def = attached->fxDelegate->callbacks.Get(RE::GString("ItemTransfer"));
        if (def && def->callback == Transfer) def->callback = original;
    }
    attached.reset();
    original = nullptr;
}
// Invalidate in-flight outfit reads on either side of MCM and panel edits.
// A missing listener leaves this at zero and disables reuse.
std::atomic<std::uint64_t> menuRevision{};
class MenuListener final : public RE::BSTEventSink<RE::MenuOpenCloseEvent> {
public:
    RE::BSEventNotifyControl ProcessEvent(const RE::MenuOpenCloseEvent* event, RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override {
        if(event)++menuRevision;
        if (event && event->menuName == RE::ContainerMenu::MENU_NAME) {
            Detach();
            if (event->opening && chest && energy && RE::ContainerMenu::GetTargetRefHandle() == chest->GetHandle().native_handle()) {
                auto* ui=RE::UI::GetSingleton();
                if(!ui)return RE::BSEventNotifyControl::kContinue;
                auto menu = ui->GetMenu<RE::ContainerMenu>();
                auto* def = menu && menu->fxDelegate ? menu->fxDelegate->callbacks.Get(RE::GString("ItemTransfer")) : nullptr;
                if (def && def->callback) {
                    original = def->callback;
                    attached = menu;
                    def->callback = Transfer;
                    ShowWeight(Used());
                } else {
                    RE::SendHUDMessage::ShowHUDMessage(psq::localization::Display("此储物菜单未提供重量检查接口。", "This storage menu does not support weight checks.", "この収納メニューは重量確認に対応していません。", "此儲物選單未提供重量檢查介面。", "이 저장소 메뉴에는 무게 검사 인터페이스가 제공되지 않습니다."));
                }
            }
        }
        return RE::BSEventNotifyControl::kContinue;
    }
};
void Register() {
    static MenuListener listener;
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* ui=RE::UI::GetSingleton();
    if(!ui||!data)return;
    chest = data->LookupForm<RE::TESObjectREFR>(0xF93,plugin);
    energy = data->LookupForm<RE::TESGlobal>(0xDAD,plugin);
    if (chest && energy){ui->AddEventSink(&listener);++menuRevision;}
}
}
