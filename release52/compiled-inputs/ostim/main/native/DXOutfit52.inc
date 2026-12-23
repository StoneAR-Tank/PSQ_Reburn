namespace dxOutfit52 {
using Armor = RE::TESObjectARMO;
using Addon = RE::TESObjectARMA;
constexpr auto female = RE::SEXES::kFemale;
constexpr auto plugin = "DX Succubus Armor.esp";
constexpr auto core = "PSQ PlayerSuccubusQuest.esm";
constexpr std::array parts{"cuirass", "boots", "gloves", "horns", "tail", "wings"};
struct Source {
    unsigned compact;
    const char* name;
};
constexpr std::array<Source, 9> sources{{
    {0x813,"Armor"}, {0x815,"Heels"}, {0x80d,"Gloves"}, {0x810,"Horns"},
    {0x80c,"Tail"}, {0x80f,"Wings"}, {0x80e,"Amulet"}, {0x811,"Skirt"}, {0x812,"Shoulder"}
}};
std::array<Armor*, 6> available{};
std::atomic_bool initialized{false};

Armor* Part(int part) {
    return initialized.load() && part >= 0 && part < 6 ? available[part] : nullptr;
}
std::string ResourceName(std::string_view model) {
    std::string path = "meshes\\";
    path += model;
    std::replace(path.begin(), path.end(), '/', '\\');
    return path;
}
bool Exists(std::string_view model) {
    if (model.empty()) return false;
    RE::BSResourceNiBinaryStream input(ResourceName(model));
    return input.good();
}
bool WeightPair(std::string_view model) {
    if (!Exists(model)) return false;
    if (model.size() < 6 || _stricmp(model.data() + model.size() - 6, "_1.nif")) return true;
    std::string low(model);
    low[low.size() - 5] = '0';
    return Exists(low);
}
bool Matches(const Addon* addon, const Source& s) {
    if (!addon) return false;
    const char* raw = addon->bipedModels[female].GetModel();
    if (!raw || !*raw) return false;
    const auto stem = std::filesystem::path(raw).stem().string();
    return !_stricmp(stem.c_str(), s.name) || !_stricmp(stem.c_str(), (std::string(s.name) + "_1").c_str());
}
bool Named(Armor* armor, const Source& s) {
    if (!armor) return false;
    const auto* id = armor->GetFormEditorID();
    if (id && *id && !_stricmp(id,(std::string("DX_Succubus_") + s.name).c_str())) return true;
    return std::any_of(armor->armorAddons.begin(),armor->armorAddons.end(),[&](auto* a){return Matches(a,s);});
}
std::array<Armor*, sources.size()> Resolve(RE::TESDataHandler& data, const RE::TESFile& file) {
    std::array<Armor*, sources.size()> records{};
    for (unsigned i=0; i<sources.size(); ++i) {
        auto* candidate = data.LookupForm<Armor>(sources[i].compact,plugin);
        if (Named(candidate,sources[i])) records[i] = candidate;
    }
    // Full ESPs, recompacted ESPFEs and translations may use different local IDs.
    // Resolve the actual owning plugin, also on setups without an editor-ID extender.
    if (std::find(records.begin(),records.end(),nullptr) != records.end())
        for (auto* candidate : data.GetFormArray<Armor>()) {
            if (!candidate || !file.IsFormInMod(candidate->GetFormID())) continue;
            for (unsigned i=0; i<sources.size(); ++i)
                if (!records[i] && Named(candidate,sources[i])) records[i] = candidate;
        }
    return records;
}
auto Addons(Armor* item) {
    std::vector<Addon*> result;
    if (item) for (auto* a : item->armorAddons) {
        const char* p = a ? a->bipedModels[female].GetModel() : nullptr;
        if (p && *p && WeightPair(p)) result.push_back(a);
    }
    return result;
}
std::vector<unsigned char> Read(std::string_view model) {
    RE::BSResourceNiBinaryStream file(ResourceName(model));
    if (!file.good() || !file.stream || file.stream->totalSize == 0 || file.stream->totalSize > 64u * 1024u * 1024u)
        return {};
    std::vector<unsigned char> bytes(file.stream->totalSize);
    if (!file.read(bytes.data(), static_cast<unsigned>(bytes.size()))) return {};
    return bytes;
}
bool Publish(const std::string& model, const std::vector<unsigned char>& bytes) {
    if (Read(model) == bytes) return true;
    auto path = std::filesystem::path("Data") / ResourceName(model);
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    if (ec) return false;
    auto temp = path;
    temp += std::format(".{}.tmp", std::chrono::steady_clock::now().time_since_epoch().count());
    {
        std::ofstream output(temp, std::ios::binary | std::ios::trunc);
        output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        output.close();
        if (!output) { std::filesystem::remove(temp, ec); return false; }
    }
    std::filesystem::rename(temp,path,ec);
    if (ec) { std::filesystem::remove(temp,ec); return false; }
    return Read(model) == bytes;
}
// The original horn/tail NIFs use 42/44. Their PSQ proxies use 44/40 so
// mixing a DX tail with another set's horns cannot evict that set's horn.
std::string Accessory(std::string model, int part) {
    const unsigned from = part == 3 ? 42 : 44, to = part == 3 ? 44 : 40;
    const bool weighted = model.size() >= 6 && !_stricmp(model.c_str() + model.size() - 6, "_1.nif");
    std::array<std::vector<unsigned char>,2> meshes;
    std::uint64_t hash = 14695981039346656037ull;
    for (int i = weighted ? 0 : 1; i <= 1; ++i) {
        if (weighted) model[model.size() - 5] = static_cast<char>('0' + i);
        meshes[i] = Read(model);
        if (meshes[i].empty() || !psq::dx52::Remap(meshes[i],from,to)) return {};
        for (auto byte : meshes[i]) { hash ^= byte; hash *= 1099511628211ull; }
    }
    // Content addressing preserves old readers and refreshes automatically
    // whenever the installed 3BA files or their overrides change.
    const auto base = std::format("PSQ\\Runtime\\DX\\{:016x}\\{}",hash,parts[part]);
    for (int i = weighted ? 0 : 1; i <= 1; ++i) {
        const auto destination = base + (weighted ? (i ? "_1.nif" : "_0.nif") : ".nif");
        if (!Publish(destination,meshes[i])) return {};
    }
    return base + (weighted ? "_1.nif" : ".nif");
}
void Configure() {
    if (initialized.load()) return;
    auto* data = RE::TESDataHandler::GetSingleton();
    auto* file = data ? data->LookupModByName(plugin) : nullptr;
    if (!file || file->compileIndex == 0xff) { initialized = true; return; }
    const auto records = Resolve(*data,*file);
    if (!records[0]) { initialized = true; SKSE::log::warn("PSQ DX: original cuirass record missing"); return; }
    for (int part=0; part<6; ++part) {
        auto* proxy = data->LookupForm<Armor>(40835+2*part,core);
        auto* addon = data->LookupForm<Addon>(40834+2*part,core);
        if (!proxy || !addon) continue;
        const auto built = std::format("PSQ\\ExternalOutfits\\DX\\{}_1.nif",parts[part]);
        if (WeightPair(built)) {
            addon->bipedModels[female].SetModel(built.c_str());
            if (part == 0 || part == 2) addon->bipedModel1stPersons[female].SetModel(built.c_str());
            available[part] = proxy;
            SKSE::log::info("PSQ DX {}: PSQ BodySlide",parts[part]);
            continue;
        }
        auto render = Addons(records[part]);
        if (render.empty()) { SKSE::log::warn("PSQ DX {}: original model missing",parts[part]); continue; }
        if (part == 3 || part == 4) {
            auto* original = render.front();
            const auto path = Accessory(original->bipedModels[female].GetModel(),part);
            if (path.empty()) { SKSE::log::warn("PSQ DX {}: could not prepare compatible partitions",parts[part]); continue; }
            addon->bipedModels[female].CopyComponent(&original->bipedModels[female]);
            addon->bipedModels[female].SetModel(path.c_str());
            addon->data.modelRange[female] = original->data.modelRange[female];
        } else {
            // Keep DX's first-person model, slider flags, alternate textures
            // and race entries by referencing the winning original armatures.
            unsigned slots = records[part]->GetSlotMask().underlying();
            if (part == 0) for (unsigned extra=6; extra<sources.size(); ++extra) {
                const auto additional = Addons(records[extra]);
                if (!additional.empty()) slots |= records[extra]->GetSlotMask().underlying();
                for (auto* a : additional)
                    if (std::find(render.begin(),render.end(),a)==render.end()) render.push_back(a);
            }
            proxy->armorAddons.reserve(static_cast<std::uint32_t>(render.size()));
            proxy->armorAddons.clear();
            for (auto* a : render) proxy->armorAddons.push_back(a);
            proxy->SetSlotMask(static_cast<RE::BGSBipedObjectForm::BipedObjectSlot>(slots));
        }
        available[part] = proxy;
        SKSE::log::info("PSQ DX {}: original {} ({:08X})",parts[part],plugin,records[part]->GetFormID());
    }
    initialized = true;
}
}
