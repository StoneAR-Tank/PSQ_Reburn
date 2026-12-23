// Main-thread acquisition only. Live armor is a read-only input. No vertex,
// matrix, shader or partition address here outlives its owning biped branch.
namespace art52=psq::atelier;
namespace d11=REX::W32;
using Renderer52=RE::BSGraphics::Renderer;
using Store52=RE::BSGraphics::TriShape;
struct Guard52 {
    Renderer52* renderer=Renderer52::GetSingleton();
    art52::gpu::Pipe pipe{};
    Guard52(){
        if(renderer){
            d11::EnterCriticalSection(&renderer->GetLock());
            auto& r=renderer->GetRuntimeData();
            pipe={r.forwarder,r.context};
        }
    }
    Guard52(const Guard52&)=delete;
    ~Guard52(){if(renderer)d11::LeaveCriticalSection(&renderer->GetLock());}
};
// This does not turn an arbitrary address into a trusted resource. Only
// pointers acquired through the live scene graph enter this range check.
static bool readable52(const void* p,size_t bytes,bool privateWrite=false){
    if(!p||!bytes||bytes>12u*1024u*1024u)return false;
    uintptr_t first=reinterpret_cast<uintptr_t>(p),end=first+bytes;
    if(end<=first)return false;
    while(first<end){
        d11::MEMORY_BASIC_INFORMATION m{};
        if(!d11::VirtualQuery(reinterpret_cast<const void*>(first),&m,sizeof(m))||
           m.state!=0x1000u||!m.protect||(m.protect&0x101u))return false;
        // Neutral face data must live in a writable private allocation.
        if(privateWrite&&(m.type!=0x20000u||(m.protect&0xffu)!=0x04u))return false;
        auto next=reinterpret_cast<uintptr_t>(m.baseAddress)+m.regionSize;
        if(next<=first)return false;
        first=next;
    }
    return true;
}
static art52::Transform copy52(const RE::NiTransform& tr){
    auto row=[&](int r){
        auto& e=tr.rotate.entry[r];
        return art52::Vec{e[0],e[1],e[2]}*tr.scale;
    };
    return {row(0),row(1),row(2),{tr.translate.x,tr.translate.y,tr.translate.z}};
}
static art52::Raw layout52(const RE::BSGraphics::VertexDesc& vd,unsigned count,bool skin){
    const auto bits=std::bit_cast<uint64_t>(vd);
    const auto attr=bits>>44;
    if((attr&3)!=3||(skin&&!(attr&64)))return {};
    return {nullptr,count,static_cast<unsigned>(bits&15)*4,static_cast<unsigned>(bits>>8&15)*4,
        skin?static_cast<unsigned>(bits>>28&15)*4:0,
        (attr&32)?static_cast<unsigned>(bits>>24&15)*4:0};
}
struct ReadSurface52 {
    using Partition=RE::NiSkinPartition::Partition;
    struct Stage {art52::gpu::Snapshot v,i;};
    struct Link {
        const Store52* store{};
        const void* verts{};
        const void* tris{};
        const void* bones{};
        unsigned n{};
        bool visible{};
        bool operator==(const Link&)const=default;
    };
    art52::Mesh mesh;
    std::vector<art52::Transform> rig;
    std::vector<unsigned> usedBones;
    std::vector<Link> links;
    std::vector<std::unique_ptr<Stage>> gpu;
    const void* instance{};
    const void* partition{};
    const void* bind{};
    unsigned vertices{},misses{},captures{};
    bool valid{},animated{},waiting{},detachedTemplate{};
    float lastCapture=-1.f,verifiedAt=-1.f;
    // Only inspect live game-thread ownership and partition topology here.
    // Raw buffers and D3D resources are consulted under the renderer lock.
    bool retained(Geo* g,const art52::Frame& f)const{
        if(!valid||!g||!g->AsTriShape()||links.empty()||f.time<verifiedAt)return false;
        const auto change=art52::cue::change(f.direction);
        if(f.time!=verifiedAt&&((f.time>=change.start-.08f&&f.time<=change.end+.14f)||f.time-verifiedAt>.060f))
            return false;
        auto& data=g->GetGeometryRuntimeData();
        auto* skin=data.skinInstance.get();
        if(skin!=instance)return false;
        if(!skin){
            auto& shape=g->AsTriShape()->GetTrishapeRuntimeData();
            return links.size()==1&&links[0].store==data.rendererData&&
                links[0].n==shape.triangleCount&&vertices==shape.vertexCount;
        }
        auto* parts=skin->skinPartition.get();
        auto* bones=skin->skinData.get();
        if(!parts||!bones||parts!=partition||bones!=bind||rig.size()!=bones->GetBoneCount()||
           !parts->partitions.data()||links.size()!=parts->numPartitions||vertices!=parts->vertexCount)return false;
        auto* dis=detachedTemplate?nullptr:netimmerse_cast<RE::BSDismemberSkinInstance*>(skin);
        for(unsigned i=0;i<parts->numPartitions;++i){
            const auto& prev=links[i];
            const auto& next=parts->partitions.data()[i];
            if(prev.store!=next.buffData||prev.bones!=next.bones||prev.n!=next.triangles||prev.visible!=visible(dis,i))return false;
        }
        return true;
    }
    static bool visible(const RE::BSDismemberSkinInstance* dis,unsigned index){
        if(!dis)return true;
        auto& d=dis->GetRuntimeData();
        return !d.partitions||int(index)>=d.numPartitions||d.partitions[index].visible;
    }
    static Link link(const Partition& p,bool show){
        auto* b=p.buffData;
        return {b,b?b->rawVertexData:nullptr,b?b->rawIndexData:nullptr,p.bones,p.triangles,show};
    }
    bool append(const art52::gpu::Pipe& pipe,Store52* b,unsigned part,art52::Raw src,unsigned nt,
                const Partition* p){
        if(!b||!nt||nt>65535||!src.n||src.n>65536||src.stride<20||src.stride>80||
           (p&&(p->vertices>src.n||!src.skin||!p->bones||!p->numBones||p->numBones>256||
                !readable52(p->bones,2*p->numBones))))return false;
        const unsigned bytes=src.n*src.stride;
        const unsigned vSize=art52::gpu::size(b->vertexBuffer);
        const unsigned iSize=art52::gpu::size(b->indexBuffer);
        if((vSize&&vSize<bytes)||(iSize&&iSize<nt*6u))return false;
        src.data=b->rawVertexData;
        if(src.data&&!readable52(src.data,bytes))src.data=nullptr;
        const uint16_t* tri=b->rawIndexData;
        if(tri&&!readable52(tri,nt*6u))tri=nullptr;
        std::span<const uint16_t> remap{};
        // A CPU triList can already contain global indices in SSE. Prefer
        // the actual GPU triangles over guessing a palette conversion.
        if(!tri&&!b->indexBuffer&&p&&p->triList&&readable52(p->triList,nt*6u)){
            tri=p->triList;
            if(p->vertexMap&&p->vertices&&p->vertices<src.n&&
               readable52(p->vertexMap,p->vertices*2u)&&*std::max_element(tri,tri+nt*3u)<p->vertices){
                std::vector<bool> member(src.n);
                for(unsigned j=0;j<p->vertices;++j){
                    if(p->vertexMap[j]>=src.n)return false;
                    member[p->vertexMap[j]]=true;
                }
                if(!std::all_of(tri,tri+nt*3u,[&](auto j){return member[j];}))remap={p->vertexMap,p->vertices};
            }
        }
        if(!src.data||!tri){
            if(part>=gpu.size())gpu.resize(part+1);
            if(!gpu[part])gpu[part]=std::make_unique<Stage>();
            if(!src.data)src.data=gpu[part]->v.poll(pipe,b->vertexBuffer,bytes);
            if(!tri)tri=reinterpret_cast<const uint16_t*>(gpu[part]->i.poll(pipe,b->indexBuffer,nt*6u));
            if(!src.data||!tri){waiting=true;return false;}
        }
        std::span<const uint16_t> palette{};
        if(p)palette={p->bones,p->numBones};
        return mesh.append(src,{tri,3*nt},palette,unsigned(rig.size()),remap);
    }
    bool capture(Geo* g,const art52::gpu::Pipe& pipe,float now){
        if(!g||!g->AsTriShape())return false;
        auto& data=g->GetGeometryRuntimeData();
        auto* skin=data.skinInstance.get();
        auto* parts=skin?skin->skinPartition.get():nullptr;
        auto* bones=skin?skin->skinData.get():nullptr;
        auto* dis=skin&&!detachedTemplate?netimmerse_cast<RE::BSDismemberSkinInstance*>(skin):nullptr;
        auto* storage=data.rendererData;
        unsigned n=skin&&bones?bones->GetBoneCount():1;
        if(skin&&(!parts||!parts->partitions.data()||!bones||!parts->numPartitions||
           parts->numPartitions>96||!parts->vertexCount||parts->vertexCount>65536||!n||n>1024))return false;
        if(!skin&&!storage)return false;
        bool update=instance!=skin||partition!=parts||bind!=bones||rig.size()!=n;
        if(!update&&skin){
            update=links.size()!=parts->numPartitions||vertices!=parts->vertexCount;
            for(unsigned i=0;!update&&i<parts->numPartitions;++i)
                update=links[i]!=link(parts->partitions.data()[i],visible(dis,i));
        }else if(!update){
            const auto& counts=g->AsTriShape()->GetTrishapeRuntimeData();
            update=links.empty()||links[0]!=Link{storage,storage->rawVertexData,storage->rawIndexData,nullptr,counts.triangleCount,true}||
                   vertices!=counts.vertexCount;
        }
        if(!update&&valid)return true;
        if(update){gpu.clear();misses=0;}
        if(misses>=16||(misses&&!waiting&&now-lastCapture<.12f))return false;
        lastCapture=now;waiting=false;valid=animated=false;
        ++misses;rig.resize(n);
        instance=skin;partition=parts;bind=bones;
        mesh.points.clear();mesh.tri.clear();links.clear();usedBones.clear();
        if(skin){
            vertices=parts->vertexCount;
            if(!readable52(parts->partitions.data(),sizeof(Partition)*parts->numPartitions)||
               !readable52(bones->GetBoneDataAddress(0),RE::NiSkinData::GetBoneDataStride()*n))return false;
            if(skin->boneWorldTransforms&&!readable52(skin->boneWorldTransforms,n*sizeof(void*)))return false;
            if(skin->bones&&!readable52(skin->bones,n*sizeof(void*)))return false;
            for(unsigned i=0;i<parts->numPartitions;++i)
                links.push_back(link(parts->partitions.data()[i],visible(dis,i)));
            unsigned expected=0,got=0;
            for(unsigned i=0;i<parts->numPartitions;++i){
                auto& p=parts->partitions.data()[i];
                if(!links[i].visible||!p.triangles)continue;
                ++expected;
                auto raw=layout52(p.vertexDesc,vertices,true);
                if((!raw.stride||!raw.skin)&&p.buffData)raw=layout52(p.buffData->vertexDesc,vertices,true);
                if(append(pipe,p.buffData,i,raw,p.triangles,&p))++got;
            }
            if(!got||got!=expected)return false;
            std::vector<bool> used(n);
            for(const auto& v:mesh.points)for(int j=0;j<4;++j)if(v.weight[j]>0)used[v.joint[j]]=true;
            for(unsigned i=0;i<n;++i)if(used[i]){
                usedBones.push_back(i);
                if(skin->bones&&skin->bones[i]){
                    auto* name=skin->bones[i]->name.c_str();
                    if(name){
                        std::string lower(name);
                        for(char& c:lower)if(c>='A'&&c<='Z')c=char(c+32);
                        animated|=lower.find("wing")!=std::string::npos;
                    }
                }
            }
        }else{
            const auto& sizes=g->AsTriShape()->GetTrishapeRuntimeData();
            vertices=sizes.vertexCount;
            links.push_back({storage,storage->rawVertexData,storage->rawIndexData,nullptr,sizes.triangleCount,true});
            auto raw=layout52(data.vertexDesc,vertices,false);
            if(!raw.stride)raw=layout52(storage->vertexDesc,vertices,false);
            if(!append(pipe,storage,0,raw,sizes.triangleCount,nullptr))return false;
        }
        ++captures;gpu.clear();misses=0;valid=true;
        return true;
    }
    bool locate(Geo* g,const RE::NiTransform& inv){
        if(!valid||rig.empty()||!g)return false;
        auto* skin=g->GetGeometryRuntimeData().skinInstance.get();
        if(instance!=skin)return false;
        if(!skin){rig[0]=copy52(inv*g->world);return rig[0].valid();}
        auto* data=skin->skinData.get();
        if(data!=bind||!data||data->GetBoneCount()!=rig.size())return false;
        for(unsigned i:usedBones){
            auto* w=skin->boneWorldTransforms?skin->boneWorldTransforms[i]:nullptr;
            if(!w&&skin->bones&&skin->bones[i])w=&skin->bones[i]->world;
            if(!w)return false;
            rig[i]=copy52((inv*(*w))*data->GetBoneDataSkinToBone(i));
            if(!rig[i].valid())return false;
        }
        return true;
    }
};
