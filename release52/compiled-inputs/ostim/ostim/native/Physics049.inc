// Startup-only. Read the actual NIF extra-data links through BSResource (including BSA).
namespace physics049 {
enum Kind { absent, broken, plain, dynamicMesh };
struct Entry { Kind kind{}; bool gt{}; };
std::unordered_map<std::string,Entry> files;
std::unordered_map<std::string,bool> xml;
std::string key(std::string s) {
    for (auto& c:s) c=c=='/'?'\\':char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
bool systemFile(std::string rel) {
    rel=key(rel);
    if (rel.starts_with("data\\")) rel.erase(0,5);
    if (!rel.starts_with("meshes\\") || !rel.ends_with(".xml") || rel.find("..")!=rel.npos ||
        rel.find(':')!=rel.npos || rel.find('\0')!=rel.npos || rel.find("\\\\")!=rel.npos) return false;
    if(auto it=xml.find(rel);it!=xml.end())return it->second;
    const auto bytes=dxOutfit52::Read(rel.substr(7));
    const std::string_view text(bytes.empty()?"":reinterpret_cast<const char*>(bytes.data()),bytes.size());
    const auto start=text.find("<system");
    return xml[rel]=start!=text.npos && text.find("</system>",start)!=text.npos;
}
Entry inspect(std::string path, MeshBytes& bytes) {
    path=key(path);
    if(auto it=files.find(path);it!=files.end())return it->second;
    auto& e=files[path];
    if(bytes.empty())return e;
    std::vector<std::string_view> refs;
    if(!psq::outfit53::Remap(bytes,{},nullptr,&refs)) {e.kind=broken;return e;}
    e.kind=plain;
    for(auto ref:refs) {
        const bool ok=systemFile(std::string(ref));
        SKSE::log::info("PSQ physics049 model={} xml={} readable={}",path,ref,ok);
        if(!ok)e.kind=broken;
        else if(e.kind!=broken)e.kind=dynamicMesh;
    }
    e.gt=path.starts_with("3ba gt softbody\\") && e.kind==dynamicMesh &&
        std::all_of(refs.begin(),refs.end(),[](auto r){return key(std::string(r)).starts_with("meshes\\clothing physics\\3ba gt softbody\\");});
    return e;
}
std::map<std::string,MeshBytes> metadataCache18;
MeshBytes& metadata18(const std::string& path){
    auto [it,fresh]=metadataCache18.try_emplace(key(path));
    if(!fresh)return it->second;
    RE::BSResourceNiBinaryStream stream(dxOutfit52::ResourceName(path));
    if(stream.good()&&stream.stream){
        it->second=psq::outfit53::metadata18(stream.stream->totalSize,[&](unsigned off,unsigned char* out,unsigned n){
            if(off!=stream.tell())stream.seek(int(off)-int(stream.tell()));
            return off==stream.tell()&&stream.read(out,n)&&stream.tell()==off+n;
        });
        // Older BSA stream implementations may not support seeking.
        if(it->second.empty())it->second=dxOutfit52::Read(path);
    }
    return it->second;
}
Entry one(const std::string& path) {
    if(auto it=files.find(key(path));it!=files.end())return it->second;
    return inspect(path,metadata18(path));
}
Kind pair(std::string path,int flags) {
    auto high=one(path).kind;
    if((flags&2) && key(path).ends_with("_1.nif")) {
        path[path.size()-5]='0';
        auto low=one(path).kind;
        if(low!=high)return broken;
    }
    return high;
}
void ube(RE::TESDataHandler& data) {
    constexpr auto plugin="PSQ UBE Outfits.esp";
    if(!data.LookupModByName(plugin))return;
    struct Link {unsigned dest;const char* owned;const char* mod;unsigned src;const char* expected;};
    constexpr auto dx="DX Succubus Armor UBE patch.esp";
    constexpr Link links[]{
        {0x8c2,"PSQ\\UBE\\DX\\Armor_1.nif",dx,0x802,"dx\\succubus\\armor_1.nif"},
        {0x8c4,"PSQ\\UBE\\DX\\Skirt_1.nif",dx,0x804,"dx\\succubus\\skirt_1.nif"},
        {0x8c6,"PSQ\\UBE\\DX\\Wings_1.nif",dx,0x806,"dx\\succubus\\wings.nif"},
        {0x8c9,"PSQ\\UBE\\DX\\Tail_1.nif",dx,0x809,"dx\\succubus\\tail_1.nif"},
        {0x825,"!UBE\\PSQ\\ExternalOutfits\\Ageha\\cuirass_1.nif","C5Kev's Ageha Abyss Armor UBE patch.esp",0x801,"c5kev\\ageha\\cuirass_1.nif"},
        {0x81f,"!UBE\\PSQ\\ExternalOutfits\\TERA9DM\\cuirass_1.nif","TR9DmRxSS_HR UBE patch.esp",0x805,"terasss9dmrxz\\trs9clothes_1.nif"}
    };
    for(const auto& l:links) {
        auto* dst=data.LookupForm<Addon>(l.dest,plugin);
        if(!dst || !Equal(dst->bipedModels[female].GetModel(),l.owned) ||
           pair(l.owned,2)==dynamicMesh || !data.LookupModByName(l.mod))continue;
        auto* src=data.LookupForm<Addon>(l.src,l.mod);
        if(!src)continue;
        const auto* model=src->bipedModels[female].GetModel();
        if(!model)continue;
        auto rel=key(model);
        if(rel!=std::string("!ube\\")+l.expected && rel!=std::string("!ube\\softbody\\")+l.expected)continue;
        const bool weighted=rel.ends_with("_1.nif");
        if(pair(rel,weighted?2:0)!=dynamicMesh)continue;
        dst->bipedModels[female].SetModel(model);
        auto& flags=dst->data.modelRange[female];
        flags=static_cast<std::int8_t>((flags&~2)|(weighted?2:0));
        SKSE::log::info("PSQ physics049 UBE addon={:X} {} -> {}",l.dest,l.owned,model);
    }
}
}
