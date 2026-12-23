RE::BGSListForm* RaceList(Tag*,bool vampire) {
    auto* data=RE::TESDataHandler::GetSingleton();
    return data?data->LookupForm<RE::BGSListForm>(vampire?3427:3426,"RaceCompatibility.esm"):nullptr;
}
// -2 requests the original indexed GetAt path for lists modified by another script.
// Do not flatten those lists: their indexed order and empty elements are significant.
int PairIndex(Tag*,RE::TESRace* race) {
    auto* a=RaceList(nullptr,false);
    auto* b=RaceList(nullptr,true);
    if (!race || !a || !b) return -1;
    if (a->scriptAddedFormCount || b->scriptAddedFormCount ||
        (a->scriptAddedTempForms && !a->scriptAddedTempForms->empty()) ||
        (b->scriptAddedTempForms && !b->scriptAddedTempForms->empty())) return -2;
    const auto& normals=a->forms;
    const auto& vampires=b->forms;
    if (normals.size()!=vampires.size()) return -1;
    int found=-1;
    for (uint32_t i=0;i<normals.size();++i) {
        if (normals[i]!=race && vampires[i]!=race) continue;
        if (found>=0 || normals[i]==vampires[i] || !normals[i] || !vampires[i] ||
            !normals[i]->As<RE::TESRace>() || !vampires[i]->As<RE::TESRace>()) return -1;
        found=static_cast<int>(i);
    }
    if (found<0) return -1;
    for (uint32_t i=0;i<normals.size();++i) {
        if (i==static_cast<uint32_t>(found)) continue;
        if (normals[i]==normals[found] || normals[i]==vampires[found] ||
            vampires[i]==normals[found] || vampires[i]==vampires[found]) return -1;
    }
    return found;
}
bool Vanilla(Tag*,RE::TESRace* race) {return race && outfitPolicy29::VanillaRace(race->GetFormID());}
bool BeastRace(Tag*,RE::TESRace* race) {return external33::Beast(race);}
bool SkinUBE(Tag*,RE::TESObjectARMO* skin) {return UsesUBEModel(skin,true);}

bool HasSLA(Tag*) {
    auto* data=RE::TESDataHandler::GetSingleton();
    return data && data->LookupLoadedModByName("SexLabAroused.esm");
}
bool NGCandidate(Tag*) {
    return HasSLA(nullptr) && REX::W32::GetModuleHandleA("SexlabArousedNG.dll") &&
        external33::PluginVersion(nullptr,"SexlabArousedNG")>=0;
}
std::vector<int> ArousalCandidates(Tag*,int mode) {
    // Probe provider-owned scripts lazily in this order. A missing explicit backend stays disabled.
    std::vector<int> candidates;
    if (mode==5) return candidates;
    for(int candidate:{2,3,1,4}) {
        if (mode>=1 && mode<=4 && mode!=candidate) continue;
        if ((candidate==1 && !HasSLA(nullptr)) || (candidate==2 && !NGCandidate(nullptr)) ||
            (candidate==3 && external33::OSLVersion(nullptr)<0)) continue;
        candidates.push_back(candidate);
    }
    return candidates;
}
// A non-negative number is the capability mask. Negative values request a provider-owned query.
int CapabilityPlan(Tag*,int backend) {
    if (backend==2) return 3;
    if (backend==4) return -4;
    if (backend==1 && NGCandidate(nullptr)) return 3;
    int osl=external33::OSLVersion(nullptr);
    if (backend==3 || (backend==1 && osl>=0)) {
        if (osl<0) return 0;
        return osl>=0x02090030 ? -3 : 11;
    }
    return backend==1?15:0;
}
float ArousalValue(Tag*,int backend,float value) {
    if (backend<1 || backend>4 || ((backend==1 || backend==4) && value<0.f)) return -1.f;
    return std::clamp(value,0.f,100.f);
}
int RateMask(Tag*,int backend,int capabilities,float time,float exposure) {
    if (backend!=1 && backend!=3 && backend!=4) return 0;
    return ((time!=0.f && (capabilities&4))?4:0) | ((exposure!=0.f && (capabilities&8))?8:0);
}
// Use the cached version only for the same save epoch. Never persist a failure.
int BodyProbe(Job& j,int load) {
    if (load!=j.integer("PSQLoadEpoch")) return 0;
    if (load>0 && j.integer("BCNGBodyAPIVerifiedLoad")==load) return -1;
    return external33::BodyCandidate(nullptr);
}
bool BodyVerified(Job& j,int load,int expected,int actual) {
    if (expected<1 || expected>4 || actual!=expected || j.integer("PSQLoadEpoch")!=load) return false;
    j.field("BCNGBodyAPIVerifiedLoad").SetSInt(load);
    return true;
}
bool AproposMarker(Tag*) {return external33::InstalledResource("Data/SKSE/Plugins/PSQ/AproposRepair.enabled");}
bool AproposReady(Tag*) {
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data || !AproposMarker(nullptr)) return false;
    const auto* file = data->LookupModByName("Apropos2.esp");
    if (!file) return false;
    auto* q = data->LookupForm<Quest>(file->IsLight() ? 0x1B : 0x2902C, "Apropos2.esp");
    return q && q->IsRunning();
}
Quest* Inflater(Tag*) {
    auto* data=RE::TESDataHandler::GetSingleton();
    return data?data->LookupForm<Quest>(3427,"sr_FillHerUp.esp"):nullptr;
}
String CapabilityName(Tag*,int caps) {
    if (caps==0) return psq::localization::Display("未接入；保留基础吸取", "No access; retain the base absorption", "入力されていない; ベースの吸収を維持する", "未接入；保留基礎吸取", "접근하지 않음; 보존 기초 흡수");
    std::string name=psq::localization::Display("读取欲望", "Reading the Desire.", "欲望を読む", "讀取慾望", "욕망 읽기");
    if (caps&2) name+=psq::localization::Display(" / 即时增减", " Immediate increase.", " ・即時増加", " / 即時增減", " 즉각적인 증가");
    if (caps&4) name+=psq::localization::Display(" / 时间率", " The time rate", " ・時間率", " / 時間率", " / 시간률");
    if (caps&8) name+=psq::localization::Display(" / 暴露率", " The exposure rate", " ・暴露率", " / 暴露率", " / 노출률");
    return String(name);
}
