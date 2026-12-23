// Main-thread, third-person, render-only arm adjustment. No graph hook, actor
// data, saved handles, timers or deferred callbacks. Only rotate authored
// joints. Intervening XPMSE/CME nodes, translations and scales stay intact.
#if defined(PSQ_B04_GAME)
struct PrayerB04 {
    using V=prayer04::V;
    using R=prayer04::R;
    struct Record {
        std::uintptr_t id{};
        R prior,written;
    };
    struct Read {
        AV* node{};
        R local,parent;
    };
    struct FK {
        R rotation;
        V pos;
        float scale=1.f;
        bool advance(const RE::NiTransform& t,const R& r){
            const auto& p=t.translate;
            if(!r.valid()||!(t.scale>.01f&&t.scale<25.f))return false;
            pos=pos+rotation*(V{p.x,p.y,p.z}*scale);
            rotation=rotation*r;
            scale*=t.scale;
            return pos.valid()&&scale>.01f&&scale<25.f;
        }
    };
    using Paths=std::array<psq::bone04::Route,7>;
    Paths paths{};
    struct Rig {
        std::uintptr_t base{};
        AV* spine{};
        AV* joints[6]{};
        Rig(AV* host,Paths& routes):base(stamp(host)){
            if(!host)return;
            static const Name upper("NPC Spine2 [Spn2]");
            static const Name bones[6]{"NPC L UpperArm [LUar]","NPC L Forearm [LLar]","NPC L Hand [LHnd]",
                                       "NPC R UpperArm [RUar]","NPC R Forearm [RLar]","NPC R Hand [RHnd]"};
            spine=routes[0].find(host,upper);
            if(!spine)return;
            for(unsigned i=0;i<6;++i){
                auto* search=i%3?joints[i-1]:spine;
                if(search)joints[i]=routes[i+1].find(search,bones[i]);
            }
        }
    };
    static std::uintptr_t stamp(const AV* n){return reinterpret_cast<std::uintptr_t>(n);}
    static R read(const RE::NiMatrix3& matrix){
        const auto& e=matrix.entry;
        return {{e[0][0],e[1][0],e[2][0]},{e[0][1],e[1][1],e[2][1]},{e[0][2],e[1][2],e[2][2]}};
    }
    static void write(RE::NiMatrix3& matrix,const R& r){
        auto& e=matrix.entry;
        e[0][0]=r.a.x;e[1][0]=r.a.y;e[2][0]=r.a.z;
        e[0][1]=r.b.x;e[1][1]=r.b.y;e[2][1]=r.b.z;
        e[0][2]=r.c.x;e[1][2]=r.c.y;e[2][2]=r.c.z;
    }
    static void update(AV* root){
        RE::NiUpdateData data{};
        root->Update(data);
    }
    std::uintptr_t root{};
    Record records[6]{};
    unsigned applied{},released{},lost{},unchanged{};
    bool sampled{};
    float maximum{},delta{},bend{};
    void clear(const Rig& rig){
        if(root&&rig.base==root){
            for(unsigned k=0;k<6;k+=3){
                AV* branch=nullptr;
                for(unsigned i=k;i<k+3;++i){
                    auto* n=rig.joints[i];
                    const auto& last=records[i];
                    if(!n||stamp(n)!=last.id||read(n->local.rotate)!=last.written)continue;
                    write(n->local.rotate,last.prior);
                    if(!branch)branch=n;
                    ++released;
                }
                if(branch)update(branch);
            }
        }
        root=0;
    }
    bool collect(const Rig& rig,Read (&targets)[6],prayer04::Arm (&arms)[2]){
        if(!rig.spine)return false;
        unsigned retained=0;
        for(unsigned k=0;k<6;k+=3){
            auto* start=rig.spine;
            FK fk;
            for(unsigned i=k;i<k+3;++i){
                auto* n=rig.joints[i];
                if(!n||!n->AsNode())return false;
                AV* chain[12]{};
                unsigned count=0;
                for(AV* q=n->parent;q!=start;q=q->parent){
                    if(!q||count==12)return false;
                    chain[count++]=q;
                }
                while(count){
                    const auto& t=chain[--count]->local;
                    if(!fk.advance(t,read(t.rotate)))return false;
                }
                auto local=read(n->local.rotate);
                const auto& last=records[i];
                if(root==rig.base&&last.id==stamp(n)&&last.written==local){
                    ++retained;
                    local=last.prior;
                }
                targets[i]={n,local,fk.rotation};
                if(!fk.advance(n->local,local))return false;
                auto& arm=arms[k/3];
                if(i==k)arm.a=fk.pos;
                else if(i==k+1)arm.b=fk.pos;
                else arm.c=fk.pos;
                start=n;
            }
        }
        // A different controller changed part of our last submission. Give
        // it priority, returning only the untouched, exactly owned joints.
        if(retained&&retained!=6){++lost;return false;}
        return true;
    }
    float chest(const MorphPerformance50& morph,float local,bool reverse){
        if(!sampled){
            for(const auto& channel:morph.plan.channels){
                const float weight=prayer04::slope(channel.name);
                delta+=weight*channel.delta;
                bend+=weight*channel.bend;
            }
            sampled=true;
        }
        float u=morph.fraction(local);
        if(reverse)u=1.f-u;
        if(morph.admit.failed)u=0.f;
        if(morph.admit.accepted)u=1.f;
        return morph.prayerChest+u*(delta+bend*(1.f-u)*(1.f-u));
    }
    void frame(Player* p,AV* host,float local,bool reverse,const MorphPerformance50& morph){
        if(!p||!host||host!=p->Get3D(false))return;
        if(root&&stamp(host)!=root){root=0;++lost;}
        if(!(local>=.12f&&local<(reverse?2.46f:5.6f))){
            if(root)clear(Rig(host,paths));
            return;
        }
        const Rig rig(host,paths);
        Read targets[6];prayer04::Arm arms[2];prayer04::Fix fix[2];
        float offset{};
        if(!collect(rig,targets,arms)||
           !prayer04::solve(arms,chest(morph,local,reverse),
              (morph.pose[3].written+morph.pose[4].written)*.5f,fix,offset)){
            if(root)clear(rig);
            return;
        }
        Record next[6]{};
        bool changed=false;
        for(unsigned k=0;k<6;k+=3){
            const auto& correction=fix[k/3];
            const R rotations[3]{correction.upper,correction.upper.inv()*correction.lower,correction.lower.inv()};
            for(unsigned i=k;i<k+3;++i){
                const auto& t=targets[i];
                const R value=t.parent.inv()*rotations[i-k]*t.parent*t.local;
                if(!value.valid()){if(root)clear(rig);return;}
                next[i]={stamp(t.node),t.local,value};
                changed|=value!=read(t.node->local.rotate);
            }
        }
        if(!changed){++unchanged;return;}
        // Commit the pair only after all six rotations have passed validation.
        root=rig.base;
        for(unsigned i=0;i<6;++i){
            records[i]=next[i];
            write(targets[i].node->local.rotate,next[i].written);
        }
        update(rig.joints[0]);update(rig.joints[3]);
        ++applied;
        maximum=(std::max)(maximum,offset);
    }
    void release(bool sameWorld){
        if(root&&sameWorld){
            auto* p=Player::GetSingleton();
            if(p&&p->Is3DLoaded())clear(Rig(p->Get3D(false),paths));
        }
        root=0;
        SKSE::log::info("[PSQ-ROSE] prayerB04 writes={} held={} releasedJoints={} handedOff={} maxShift={:.3f}",
                        applied,unchanged,released,lost,maximum);
    }
};
#else
struct PrayerB04 {
    void frame(Player*,Node*,float,bool,const MorphPerformance50&){}
    void release(bool){}
};
#endif
