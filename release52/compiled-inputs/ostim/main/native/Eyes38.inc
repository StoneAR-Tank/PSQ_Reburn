// Public callers keep their saved Papyrus frames. These ordinary (non-tasklet)
// natives publish one catalog or decide one eye write on the game thread.
namespace eyes38 {
static std::pair<std::string,int> fromDisk501(int index,int epoch,int revision) try {
    if(index<1)return {};
    const std::filesystem::path p="Data/SKSE/Plugins/StorageUtilData/PSQ/EyeMaterials.json";
    auto mt=std::filesystem::last_write_time(p);
    using Pair=std::pair<std::string,int>;
    struct Cache{decltype(mt) stamp{};int epoch{},rev{};std::vector<Pair> rows;};
    static thread_local Cache c;
    if(c.rows.empty()||mt!=c.stamp||epoch!=c.epoch||revision!=c.rev){
        if(std::filesystem::file_size(p)>4*1024*1024)return {};
        std::ifstream file(p,std::ios::binary);
        auto doc=nlohmann::json::parse(file,nullptr,false);
        auto& names=doc.at("stringList").at("names");
        auto& plugins=doc.at("stringList").at("plugins");
        auto& ids=doc.at("intList").at("ids");
        if(!plugins.is_array()||!ids.is_array()||!names.is_array()||plugins.size()!=ids.size()||names.size()!=ids.size())return {};
        Cache temp{mt,epoch,revision,{}};
        for(size_t i=0;i<ids.size();++i){
            if(!ids.at(i).is_number_integer())return {};
            temp.rows.emplace_back(plugins.at(i).get<std::string>(),ids.at(i).get<int>());
        }
        c=std::move(temp);
    }
    return size_t(index)<=c.rows.size()?c.rows[index-1]:Pair{};
}catch(...){return {};}

using Job=appearance22::Job;
using Value=appearance22::Value;
using String=RE::BSFixedString;
using Array=RE::BSTSmartPointer<RE::BSScript::Array>;
using Texture=RE::BGSTextureSet;

bool Current(Job& j,int owner,bool busy,int epoch,int revision) {
    return owner==j.integer("AppearanceOperationId") && (!busy || j.flag("AppearanceEditBusy")) &&
           epoch==j.integer("PSQLoadEpoch") && revision==j.integer("AppearanceCacheRevision");
}
Array FieldArray(Job& j,const char* name) {
    auto& v=j.field(name);
    return v.IsArray()? v.GetArray() : nullptr;
}
int Size(Job& j) {
    if (!j.flag("TransformEyeCatalogReady")) return 0;
    auto names=FieldArray(j,"TransformEyeNames");
    if (!names || names->empty() || names->size()>127) return 0;
    for (auto key:{"TransformEyePlugins","TransformEyeIds","TransformEyeTextures"}) {
        auto a=FieldArray(j,key);
        if (!a || a->size()!=names->size()) return 0;
    }
    return int(names->size());
}
int CatalogSize(Job& j,int owner,bool busy,int epoch,int revision) {
    if (!Current(j,owner,busy,epoch,revision)) return -1;
    int count=Size(j);
    if (!count) j.field("TransformEyeCatalogReady").SetBool(false);
    return count;
}
bool Publish(Job& j,int owner,bool busy,int epoch,int revision,std::vector<String> names,
             std::vector<String> plugins,std::vector<int> ids) {
    if (!Current(j,owner,busy,epoch,revision)) return false;
    if (Size(j)>0) return true; // Another caller may already have resolved some slots.
    const auto count=names.size();
    if (!count || count>127 || plugins.size()!=count || ids.size()!=count) return false;
    std::array<Value,4> buffers;
    buffers[0].Pack(names); buffers[1].Pack(plugins); buffers[2].Pack(ids);
    buffers[3].Pack(std::vector<RE::TESForm*>(count,nullptr));
    constexpr std::array keys{"TransformEyeNames","TransformEyePlugins","TransformEyeIds","TransformEyeTextures"};
    std::array<Value*,4> dest;
    for (size_t i=0;i<buffers.size();++i) {
        dest[i]=&j.field(keys[i]);
        if (!buffers[i].IsArray() || !buffers[i].GetArray() || buffers[i].GetArray()->size()!=count) return false;
        // A legacy save can hold untyped None until the first catalog build.
        if (dest[i]->GetType().GetRawType()!=RE::BSScript::TypeInfo::RawType::kNone &&
            buffers[i].GetType()!=dest[i]->GetType()) return false;
    }
    // Old or unmodified CommonLib builds may pack null handles as plain None.
    auto forms=buffers[3].GetArray();
    for (auto& slot:*forms) slot=Value(forms->type_info());
    for (size_t i=0;i<buffers.size();++i) *dest[i]=std::move(buffers[i]);
    j.field("TransformEyeCatalogReady").SetBool(true);
    return true;
}
Texture* Resolve(Job& j,int owner,bool busy,int epoch,int revision,int index,String plugin,int localID) {
    if (!Current(j,owner,busy,epoch,revision) || index<1) return nullptr;
    auto cache=FieldArray(j,"TransformEyeTextures");
    const auto slot=unsigned(index-1);
    const bool store=cache && slot<cache->size();
    if (store) {
        auto& v=(*cache)[slot];
        if (v.IsObject() && v.GetObject())
            if (auto* texture=v.Unpack<Texture*>()) return texture;
    }
    if (index<=Size(j)) {
        plugin=FieldArray(j,"TransformEyePlugins")->operator[](slot).GetString();
        localID=(*FieldArray(j,"TransformEyeIds"))[slot].GetSInt();
    }
    auto* data=RE::TESDataHandler::GetSingleton();
    if (!data || plugin.empty() || localID<=0 || localID>0xffffff || !external33::PluginLoaded(nullptr,plugin)) return nullptr;
    if (localID>0xfff) {
        const auto* source=data->LookupModByName(std::string_view(plugin));
        if (!source || source->IsLight()) return nullptr;
    }
    auto* texture=data->LookupForm<Texture>(localID,plugin.c_str());
    if (texture && store) {
        Value packed;
        packed.Pack(static_cast<RE::TESForm*>(texture));
        if (packed.IsObject() && packed.GetObject() && packed.Unpack<Texture*>()==texture)
            (*cache)[slot]=std::move(packed);
    }
    return texture;
}
bool Migrate(Job& j,int epoch,std::vector<int> previous) {
    if (epoch!=j.integer("PSQLoadEpoch")) return false;
    auto& selection=j.field("SuccubusEyeMaterialSelection");
    if (j.integer("HeartEyeCatalogVersion")<1) {
        auto it=std::find(previous.begin(),previous.end(),selection.GetSInt());
        selection.SetSInt(it==previous.end()?0:int(it-previous.begin()+1));
        j.field("HeartEyeCatalogVersion").SetSInt(1);
    }
    if (selection.GetSInt()==0) j.field("HenshinEyes").SetBool(false);
    return true;
}
enum class LabelSource { invalid, localized, cached, raw };
int LabelSourceFor(Job& j,int epoch,int revision,int index,int count,int localizedCount) {
    if (epoch!=j.integer("PSQLoadEpoch") || revision!=j.integer("AppearanceCacheRevision") ||
        index<1 || index>count) return int(LabelSource::invalid);
    if (index<=localizedCount) return int(LabelSource::localized);
    return int(index<=Size(j)?LabelSource::cached:LabelSource::raw);
}
String Label(Job& j,int epoch,int revision,int index,int source,String value) {
    if (epoch==j.integer("PSQLoadEpoch") && revision==j.integer("AppearanceCacheRevision") && index>=1) {
        if (source==int(LabelSource::localized) || source==int(LabelSource::raw)) return value;
        if (source==int(LabelSource::cached) && index<=Size(j))
            return String((*FieldArray(j,"TransformEyeNames"))[index-1].GetString());
    }
    return String("$PSQ_EyeNoChange");
}
bool ApplyStep(Job& j,int owner,bool busy,int epoch,int revision,int expected,Texture* texture,int step) {
    if (!Current(j,owner,busy,epoch,revision) || !j.flag("IsHenshined") || !j.flag("HenshinEyes") ||
        j.integer("SuccubusEyeMaterialSelection")!=expected) return false;
    auto* actor=j.prop<RE::Actor>("PlayerRef");
    if (!actor || actor!=RE::PlayerCharacter::GetSingleton() || actor->GetRace()!=j.prop<RE::TESRace>("PlayerAppearanceRace") ||
        !external33::HeadAllowed(nullptr,j.prop<RE::BGSHeadPart>("PSQSuccubusEyes"),actor->GetRace())) return false;
    if (step==0) return true;
    if (step==1 && !texture) {
        j.field("HenshinEyes").SetBool(false);
        return true;
    }
    if ((step!=2 && step!=3) || !texture || !actor->Is3DLoaded()) return false;
    if (j.flag("EnableEquipmentDiagnostics"))
        transformCaller::Report(std::format("[PSQ-EYES] texture.{} owner={}; selection={}",step==2?"begin":"return",owner,expected),0);
    if (step==3) j.field("AppliedTransformEyeTexture").Pack(texture);
    return true;
}
void Register(RE::BSScript::IVirtualMachine* vm) {
    vm->RegisterFunction("EyeCatalogSize38","PSQAppearance",runtime34::Bind<CatalogSize>::Call);
    vm->RegisterFunction("PublishEyeCatalog38","PSQAppearance",runtime34::Bind<Publish>::Call);
    vm->RegisterFunction("ResolveEyeTexture38","PSQAppearance",runtime34::Bind<Resolve>::Call);
    vm->RegisterFunction("MigrateEyeSelection38","PSQAppearance",runtime34::Bind<Migrate>::Call);
    vm->RegisterFunction("EyeLabelSource38","PSQAppearance",runtime34::Bind<LabelSourceFor>::Call);
    vm->RegisterFunction("EyeMaterialLabel38","PSQAppearance",runtime34::Bind<Label>::Call);
    vm->RegisterFunction("EyeApplyStep38","PSQAppearance",runtime34::Bind<ApplyStep>::Call);
}
}
