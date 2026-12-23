namespace inkPulse::flow {
using Tex=RE::NiPointer<RE::NiTexture>;
using Prop=RE::BSShaderProperty;
using Layer=RE::BSTSmartPointer<RE::BSEffectShaderData>;
constexpr int count=50;
int frameNumber(){
    auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count();
    return int(((ms%25000)*18/1000)%count);
}
int slot(std::string_view prefix){
    return prefix=="PSQ_PlayerTattoo"?0:prefix=="PSQ_BuiltinHands"?1:prefix=="PSQ_BuiltinFace"?2:-1;
}
struct Track {
    std::string node,path,stem;
    float alpha{};
    RE::NiPointer<Prop> prop;
    Layer layer;
    const void* material{};
    std::array<Tex,count> cache{};
    std::array<bool,count> tried{};
    bool logged{},warned{};
    void detach(){
        if(prop&&layer&&prop->effectData.get()==layer.get())prop->SetEffectShaderData({});
        layer.reset();prop.reset();material=nullptr;
    }
    void reset(){
        detach();node.clear();path.clear();stem.clear();alpha=0;
        for(auto& t:cache)t.reset();
        tried.fill(false);logged=warned=false;
    }
    Tex fetch(std::string_view id,int n){
        if(id.empty()||n<0||n>=count)return {};
        if(stem!=id){
            for(auto& t:cache)t.reset();
            tried.fill(false);stem=id;warned=false;
        }
        if(!tried[n]){
            tried[n]=true;
            const auto file=std::format(R"(textures\PSQ\InkV5Flow\{}\{:02}.dds)",stem,n);
            if(external33::HasResource(("Data\\"+file).c_str()))
                RE::BSShaderManager::GetTexture(file.c_str(),true,cache[n],false);
            if(!cache[n]&&!warned){
                SKSE::log::warn("[PSQ-InkFlow] missing {}",file);warned=true;
            }
        }
        return cache[n];
    }
    void step(RE::NiAVObject* root,int n){
        auto* a=root?root->GetObjectByName(RE::BSFixedString(node)):nullptr;
        auto* g=a?a->AsGeometry():nullptr;
        auto* p=g?g->GetGeometryRuntimeData().shaderProperty.get():nullptr;
        auto* m=p?p->material:nullptr;
        auto* base=m?p->GetBaseTexture():nullptr;
        if(!g||g->GetAppCulled()||ownership.Contains(g)||!base||!base->name.c_str()||
           !psq::tattoo::sameTexture(path,base->name.c_str())||!p->AcceptsEffectData()){
            detach();return;
        }
        if(prop.get()!=p || material!=m || p->effectData.get()!=layer.get())detach();
        if(!layer&&p->effectData)return;
        auto t=fetch(std::filesystem::path(path).stem().string(),n);
        if(!t){detach();return;}
        if(!layer){
            prop.reset(p);material=m;layer=RE::make_smart<RE::BSEffectShaderData>();
            layer->ignoreTextureAlpha=false;
            layer->ignoreBaseGeomTexAlpha=false;
            layer->zTestFunc=RE::BSGraphics::DepthStencilDepthMode::kTest;
            layer->textureClampMode=RE::BSGraphics::TextureAddressMode::kClampSClampT;
            layer->fillColor=RE::NiColorA(1.f,.56f,.72f,1.f);
            layer->baseFillScale=1.3f;
            layer->baseRimAlpha=0.f;
            layer->edgeExponent=2.f;
        }
        layer->baseFillAlpha=.64f*alpha;
        if(layer->baseTexture.get()!=t.get()||!p->effectData){
            layer->baseTexture=t;
            p->SetEffectShaderData(layer);
            if(!logged&&p->effectData.get()==layer.get()){
                SKSE::log::info("[PSQ-InkFlow] active {} {}",node,stem);
                logged=true;
            }
        }
    }
};
static std::array<Track,3> tracks;
void clear(){for(auto& v:tracks)v.reset();}
void drop(std::string_view key){
    int i=slot(key);if(i>=0)tracks[i].reset();
}
void bind(std::string_view key,const std::string& node,const char* texture,float opacity){
    int i=slot(key);if(i<0)return;
    auto& v=tracks[i];
    if(!tattooVisibility42::flowOn||!texture||!std::isfinite(opacity)||opacity<=0){
        v.reset();return;
    }
    if(v.node!=node||v.path!=texture){
        v.reset();
        bool valid=false;
        for(int r=1;r<=10&&!valid;++r){
            const auto file=i==0?InkFileV5("Rank",r):InkRegionV5(i==1?1:3,r);
            valid=!file.empty()&&psq::tattoo::sameTexture(file,texture);
        }
        if(!valid)return;
        v.node=node;v.path=texture;
    }
    v.alpha=std::clamp(opacity,0.f,1.f);
    wakeDaily();
}
bool tick(RE::PlayerCharacter* player){
    if(!tattooVisibility42::flowOn){clear();return false;}
    bool active=false;
    auto* root=player?player->Get3D(false):nullptr;
    int n=frameNumber();
    for(auto& v:tracks)if(!v.node.empty()){
        if(!root){v.reset();continue;}
        active=true;v.step(root,n);
    }
    return active;
}
}
