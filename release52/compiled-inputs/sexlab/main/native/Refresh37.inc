namespace appearance22 {
// The caller already verified the owner, epoch and race. Validate the complete
// saved layout before writing anything; older layouts can take the VM path.
bool ClearAppliedBody37(const ScriptObject& q) {
    using Raw = RE::BSScript::TypeInfo::RawType;
    static constexpr std::array names{
        "AppliedTransformBodyValid","AppliedTransformBodyName","AppliedTransformBodyWeight",
        "AppliedTransformBodyRevision","AppliedTransformBodySliders","AppliedTransformBodyLow",
        "AppliedTransformBodyHigh","AppliedTransformBodyBaseLow","AppliedTransformBodyBaseHigh",
        "EmptyStringArray","EmptyFloatArray"};
    static constexpr std::array types{Raw::kBool,Raw::kString,Raw::kFloat,Raw::kInt,
        Raw::kStringArray,Raw::kFloatArray,Raw::kFloatArray,Raw::kFloatArray,Raw::kFloatArray,
        Raw::kStringArray,Raw::kFloatArray};
    std::array<Value*,names.size()> fields{};
    for (size_t i=0;i<names.size();++i) {
        auto* value=q->GetVariable(names[i]);
        if (!value || value->GetType().GetRawType()!=types[i]) return false;
        fields[i]=value;
    }
    fields[0]->SetBool(false);
    fields[1]->SetString("");
    fields[2]->SetFloat(-1.f);
    fields[3]->SetSInt(-1);
    *fields[4]=*fields[9];
    for (size_t i=5;i<=8;++i) *fields[i]=*fields[10];
    return true;
}

// Return false before mutations if the installation needs its original PSQ
// spell resolver. Removal, replacement and verification run on the game thread.
bool RefreshDisplay37(Job& j,float percent) {
    auto* a=j.prop<RE::SpellItem>("EnergyDisplayAbilityA");
    auto* b=j.prop<RE::SpellItem>("EnergyDisplayAbilityB");
    if (!a || !b || a==b || !std::isfinite(percent)) return false;
    const bool hasA=j.actor->HasSpell(a),hasB=j.actor->HasSpell(b);
    auto& saved=j.field("AppliedEnergyDisplayPercent");
    if (saved.GetFloat()==percent && hasA!=hasB) return true;
    auto* next=hasA ? b : a;
    auto* old=hasA ? a : b;
    if (next->effects.empty() || !next->effects[0]) return false;
    if (hasA && hasB) j.actor->RemoveSpell(next);
    next->effects[0]->effectItem.magnitude=percent;
    j.actor->RemoveSpell(old);
    j.actor->AddSpell(next);
    saved.SetFloat(j.actor->HasSpell(next) && !j.actor->HasSpell(old) ? percent : -1.f);
    return true;
}

bool RefreshMovement37(Job& j,RE::SpellItem* spell,float bonus) {
    if (!spell || !std::isfinite(bonus)) return false;
    auto& valid=j.field("AppliedMovementValid");
    auto& saved=j.field("AppliedMovementBonus");
    const bool present=j.actor->HasSpell(spell);
    if (j.flag("UninstallPrepared") || j.flag("UninstallCleanupBusy") || !runtime34::Succubus(j)) {
        if (present) j.actor->RemoveSpell(spell);
        valid.SetBool(false);
        saved.SetFloat(0.f);
        return true;
    }
    if (valid.GetBool() && saved.GetFloat()==bonus && present==(bonus!=0.f)) return true;
    if (bonus!=0.f && (spell->effects.empty() || !spell->effects[0])) return false;
    if (present) j.actor->RemoveSpell(spell);
    valid.SetBool(false);
    if (bonus!=0.f) {
        spell->effects[0]->effectItem.magnitude=bonus;
        if (!j.actor->AddSpell(spell)) return true; // Invalid receipt makes the next refresh retry.
    }
    saved.SetFloat(bonus);
    valid.SetBool(true);
    return true;
}
}
