// An instant magic effect can expire while its OnEffectStart stack is still
// executing. Keep the VM instance (including its per-cast fields) independent
// of the lifetime of the engine's ActiveEffect pointer.
namespace transformCaller {
using Frame = RE::BSScript::StackFrame;
thread_local const Frame* activeFrame{};
thread_local unsigned effectArgument{};

template<unsigned Index, class Signature>
struct Native final : RE::NativeFunction<Signature> {
    using Base = RE::NativeFunction<Signature>;
    using Base::Base;
    bool MarshallAndDispatch(RE::BSScript::Variable& self, RE::BSScript::Internal::VirtualMachine& vm,
        RE::VMStackID id, RE::BSScript::Variable& result, const Frame& frame) const override {
        struct Scope {
            const Frame* previous = activeFrame;
            unsigned previousIndex = effectArgument;
            ~Scope() { activeFrame = previous; effectArgument = previousIndex; }
        } scope;
        activeFrame = &frame;
        effectArgument = Index;
        return Base::MarshallAndDispatch(self, vm, id, result, frame);
    }
};

ScriptObject Resolve(RE::ActiveEffect* effect, RE::TESQuest* quest, int owner) {
    auto matches = [&](const ScriptObject& obj) {
        if (!obj || !obj->GetTypeInfo() ||
            (_stricmp(obj->GetTypeInfo()->GetName(), "succubusheshinnscript") != 0 &&
             _stricmp(obj->GetTypeInfo()->GetName(), "PSQResumeEffect046") != 0)) return false;
        auto* id = obj->GetVariable("OperationOwner");
        auto* holder = AutoField(obj,"PSQ");
        return id && id->IsInt() && id->GetSInt() == owner &&
            holder && holder->IsObject() && holder->Unpack<RE::TESQuest*>() == quest;
    };
    if (activeFrame) {
        const auto& arg = activeFrame->GetStackFrameVariable(effectArgument, activeFrame->GetPageForFrame());
        if (arg.IsObject() && matches(arg.GetObject())) return arg.GetObject();
        for (auto* f = activeFrame->previousFrame; f; f = f->previousFrame) {
            if (f->self.IsObject() && matches(f->self.GetObject())) return f->self.GetObject();
        }
    }
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    auto* handles = vm ? vm->GetObjectHandlePolicy() : nullptr;
    ScriptObject bound;
    if (effect && handles && vm->FindBoundObject(handles->GetHandleForObject(RE::ActiveEffect::VMTYPEID,effect),
        "succubusheshinnscript",bound) && matches(bound)) return bound;
    return {};
}
void Report(std::string text, int severity) {
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> unused;
    vm->DispatchStaticCall("Debug","Trace",RE::MakeFunctionArguments(RE::BSFixedString(text),std::move(severity)),unused);
}
void Report(std::string text) {
    Report(std::move(text), 1);
}
}
