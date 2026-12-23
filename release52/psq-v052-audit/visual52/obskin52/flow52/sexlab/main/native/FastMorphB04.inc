// Included in coronation. One Presenter belongs to one immutable Plan/owner.
// SKEE IBodyMorphInterface v4/v5 owns SHAPEDATA, skin partitions, SMP and
// renderer updates. Never mutate vertex buffers or hold a mesh across frames.
// ApplyVertexDiff(..., false) is the existing attached-part path. The other
// mode is for attachment, not for replaying an already morphed part.
namespace fastB04 {
// These two optional PSQ adapters can legitimately ship a zero-row
// BodySlide placeholder. A custom build using the same name must still draw.
inline bool inert(std::string_view file){
    if(!m50::equal(file,"Data/meshes/PSQ/ExternalOutfits/DX/tail.tri")&&
       !m50::equal(file,"Data/meshes/PSQ/ExternalOutfits/Ageha/horns.tri"))return false;
#if defined(PSQ_B04_GAME) || defined(PSQ_B04_TEST_TRI)
    std::string rel(file.substr(5));
    std::replace(rel.begin(),rel.end(),'/','\\');
    RE::BSResourceNiBinaryStream in(rel);
    constexpr std::array<unsigned char,8> zero{'P','I','R','T',0,0,0,0};
    std::array<unsigned char,8> bytes{};
    return in.good()&&in.stream&&in.stream->totalSize==bytes.size()&&
           in.read(bytes.data(),unsigned(bytes.size()))&&bytes==zero;
#else
    return false;
#endif
}
struct Stats {
    unsigned batches{},targeted{},full{},parts{},coalesced{},scanned{},reused{},skipped{};
    unsigned aliases{},detached{},rebindParts{},probes{},keys{},emptySkipped{};
};
struct Presenter {
    Stats stats;
private:
    using Id=std::uintptr_t;
    static Id stamp(const void* p){return reinterpret_cast<Id>(p);}
    // No addresses are dereferenced through these records. Every access starts
    // from this tick's biped. Include ARMA and TESModel, not just the ARMO.
    struct Ticket {
        Id root,parent,host,item,addon,model;
        bool operator==(const Ticket&)const=default;
    };
    struct Node {
        Id id,tag;
        unsigned path,depth;
        bool operator==(const Node&)const=default;
    };
    struct Entry {
        Ticket key{};
        std::vector<Node> branch;
        unsigned seen{},childCount{},extraCount{};
        Id topTag{};
        bool tagged{},valid{},flat{},inertOnly{};
    };
    struct Link {std::string raw;bool valid,empty;};
    std::vector<Entry> entries;
    std::vector<Link> links;
    unsigned cycle{};
    float phase=-1.f;
    Id actor{},host{};
    bool lastBaked{},lastReverse{};
    static constexpr unsigned limit=4*42; // two views x (worn + buffered)
    struct Batch {
        // Keep the explicitly validated clones alive for the duration of
        // the synchronous call only. Do not pin retired equipment in cache.
        std::array<Ref<AV>,limit> pending{};
        std::array<Id,limit> taggedRoots{};
        unsigned count{},tagged{};
        bool body{},ordinary{},privateTag{};
    };
    unsigned path(const char* value){
        if(!value||!*value)return 0;
        const std::string_view s(value);
        if(s.size()>4096)return 0;
        for(unsigned i=0;i<links.size();++i)
            if(s==links[i].raw)return links[i].valid?i+1:0;
        if(links.size()>=128)return 0;
        const auto normal=m50::triPath(s);
        ++stats.probes;
        bool ok=normal&&external33::HasResource(normal->c_str());
        links.push_back({std::string(s),ok,ok&&inert(*normal)});
        return ok?unsigned(links.size()):0;
    }
    // Re-read a supported branch to catch child replacement below a stable
    // partClone. Negative hits are safe only on stable leaves or a flat
    // group of untagged leaves. Never assume equal child count means that
    // the same geometry is still attached.
    bool inspect(Entry& e,AV* root,const Name& key,bool force){
        const auto tag=stamp(root->GetExtraData(key));
        const auto extras=unsigned(root->GetExtraDataSize());
        auto* node=root->AsNode();
        const unsigned children=node?unsigned(node->GetChildren().size()):0;
        if(!force&&e.valid&&e.flat&&!e.tagged&&e.topTag==tag&&
           e.extraCount==extras&&e.childCount==children){
            unsigned i=1;
            bool stable=true;
            if(node)for(const auto& child:node->GetChildren())if(child){
                auto* group=child->AsNode();
                if(i>=e.branch.size()||stamp(child.get())!=e.branch[i++].id||
                   (group&&group->GetChildren().size())||child->GetExtraData(key)){
                    stable=false;break;
                }
            }
            if(stable&&i==e.branch.size()){++stats.reused;return false;}
        }
        bool changed=!e.valid,tagged=false,valid=true,allEmpty=true;
        e.flat=true;
        unsigned n=0;
        auto visit=[&](auto&& self,AV* av,unsigned depth)->void{
            if(!valid||!av)return;
            if(n>=512||depth>16){valid=false;return;}
            if(depth>1)e.flat=false;
            auto* extra=av->GetExtraData(key);
            Node now{stamp(av),stamp(extra),0,depth};
            if(extra){
                auto* text=netimmerse_cast<RE::NiStringExtraData*>(extra);
                now.path=text?path(text->value):0;
                if(!now.path){valid=false;return;}
                tagged=true;allEmpty&=links[now.path-1].empty;
            }
            if(n==e.branch.size()){e.branch.push_back(now);changed=true;}
            else if(e.branch[n]!=now){e.branch[n]=now;changed=true;}
            ++n;
            if(auto* group=av->AsNode()){
                for(const auto& child:group->GetChildren()){
                    if(!valid)break;
                    if(child)self(self,child.get(),depth+1);
                }
            }
        };
        visit(visit,root,0);
        if(e.branch.size()!=n){e.branch.resize(n);changed=true;}
        e.valid=valid;e.tagged=tagged;e.topTag=tag;e.inertOnly=tagged&&allEmpty;
        e.childCount=children;e.extraCount=extras;
        ++stats.scanned;
        return changed;
    }
    template<class Actor>
    bool select(Actor* p,Batch& out,bool same,bool baked,bool changedBody,bool outfitChanged,bool transient){
        Name key("BODYTRI");
        ++cycle;
        for(bool first:{false,true}){
            if(first&&transient)continue;
            const auto& rig=p->GetBiped(first);
            if(!rig)continue;
            auto* graph=p->Get3D(first);
            auto* skeleton=rig->root;
            auto collect=[&](const auto& slots,bool buffered){
                for(unsigned pos=0;pos<std::size(slots);++pos){
                    const unsigned i=pos==0?2:pos==2?0:pos;
                    const auto& part=slots[i];
                    auto* av=part.partClone.get();
                    if(!av)continue;
                    // Keep the body as the reference even while it is temporarily
                    // hidden by an equip. Other culled clones rejoin at handoff.
                    if constexpr(requires{av->GetAppCulled();})
                        if(transient&&i!=2&&av->GetAppCulled())continue;
                    if(!av->parent){++stats.detached;continue;}
                    if(av==graph||av==skeleton)return false;
                    const bool primary=!first&&!buffered&&i==2;
                    Ticket ticket{stamp(av),stamp(av->parent),stamp(graph),
                                  stamp(part.item),stamp(part.addon),stamp(part.part)};
                    auto it=std::find_if(entries.begin(),entries.end(),[&](const Entry& v){
                        return v.key.root==ticket.root;
                    });
                    if(it==entries.end()){
                        if(entries.size()>=2*limit)return false;
                        entries.emplace_back();
                        it=entries.end()-1;
                    }
                    auto& e=*it;
                    if(e.seen==cycle){++stats.aliases;continue;}
                    e.seen=cycle;
                    const bool fresh=e.key!=ticket;
                    e.key=ticket;
                    const bool changed=inspect(e,av,key,fresh||outfitChanged||(primary&&changedBody));
                    if(!e.valid)return false;
                    if(!e.tagged){++stats.skipped;continue;}
                    auto* parent=av->parent;
                    unsigned depth=0;
                    while(parent&&parent!=graph&&parent!=skeleton){
                        if(++depth>128)return false;
                        parent=parent->parent;
                    }
                    if(!parent)return false;
                    if(out.tagged==limit)return false;
                    out.taggedRoots[out.tagged++]=ticket.root;
                    out.body|=primary;
                    // External providers can overwrite an existing clone without
                    // changing its identity or the interpolation phase.
                    if(same&&!fresh&&!changed&&!outfitChanged&&!(primary&&changedBody))continue;
                    // Never skip the body, the initial paint, a rebind or
                    // a branch with even one other active TRI.
                    if(!primary&&e.inertOnly&&!fresh&&!changed&&!outfitChanged){
                        ++stats.emptySkipped;continue;
                    }
                    out.pending[out.count++]=part.partClone;
                    if(primary&&baked)out.privateTag=true;
                    else out.ordinary=true;
                }
                return true;
            };
            // Favour slot 32 over lower-numbered aliases. The active body
            // and buffered copy can transiently point to the same clone.
            if(!collect(rig->objects,false)||(!transient&&!collect(rig->bufferedObjects,true)))return false;
        }
        std::erase_if(entries,[&](const Entry& e){return e.seen!=cycle;});
        if(!out.body)return false;
        // In unusual rigs a biped entry can be below another tagged part.
        // Let SKEE choose traversal order for those. Never draw it twice.
        for(unsigned i=0;i<out.count;++i){
            using Pointer=decltype(p->GetBiped(false)->objects[0].partClone.get());
            auto* a=static_cast<Pointer>(out.pending[i].get())->parent;
            unsigned depth=0;
            while(a){
                if(++depth>128)return false;
                for(unsigned j=0;j<out.tagged;++j)
                    if(stamp(a)==out.taggedRoots[j])return false;
                a=a->parent;
            }
        }
        return true;
    }
public:
    void reset(){
        entries.clear();links.clear();phase=-1.f;cycle=0;actor=host=0;
    }
    template<class API,class Actor>
    bool draw(API& api,Actor* p,const m50::Plan& plan,float t,bool baked,
              bool reverse,bool changedBody=false,bool outfitChanged=false,bool transient=false){
        ++stats.batches;
        if(!p||!(t>=0.f&&t<=1.f)||plan.channels.empty())return false;
        if constexpr(requires{
            api.ApplyVertexDiff(p,p->GetBiped(false)->objects[2].partClone.get(),false);
            p->GetBiped(false)->bufferedObjects[0].partClone->parent;
            p->GetBiped(false)->root;
        }){
            const Id world=stamp(p->Get3D(false));
            if(stamp(p)!=actor||world!=host){reset();actor=stamp(p);host=world;}
            const bool same=phase==t&&lastBaked==baked&&lastReverse==reverse;
            Batch batch{};
            if(!world)return false;
            if(select(p,batch,same,baked,changedBody,outfitChanged,transient&&t<1.f)){
                if(!batch.count){++stats.coalesced;return false;}
                // Invalidate before the first potentially throwing subscriber.
                phase=-1.f;
                m50::Scope<API,Actor> clear{api,p};
                for(const auto& row:plan.channels){
                    const float value=row.at(t);
                    if(batch.ordinary)
                        api.SetMorph(p,row.name.c_str(),m50::renderKey,value);
                    if(batch.privateTag)
                        api.SetMorph(p,row.baked.c_str(),m50::renderKey,reverse?row.delta*(t-1.f):value);
                }
                stats.keys+=unsigned(plan.channels.size())*(unsigned(batch.ordinary)+unsigned(batch.privateTag));
                for(unsigned i=0;i<batch.count;++i)
                    api.ApplyVertexDiff(p,batch.pending[i].get(),false);
                clear.clear();
                ++stats.targeted;stats.parts+=batch.count;
                if(same)stats.rebindParts+=batch.count;
                phase=t;lastBaked=baked;lastReverse=reverse;
                return true;
            }
        }
        // No unverified renderer shortcuts. Compatibility runtimes without
        // per-part dispatch and ambiguous topologies use the old B03 draw.
        ++stats.full;
        phase=-1.f;
        entries.clear();
        m50::sample(api,p,plan,t,baked,reverse);
        return true;
    }
};
}

