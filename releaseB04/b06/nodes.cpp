
#include "SmoothPose50.h"
#include <iostream>
#include <cassert>
namespace RE{struct NiUpdateData{};}
namespace m50=psq::morph50;
struct AV{
 struct L{float scale=1.03f;}local;
 int updates=0;
 void Update(RE::NiUpdateData&){++updates;}
};
struct M{
 std::array<m50::Scale,5> pose{};
 std::array<m50::ScaleSample,5> evaluated{};
 unsigned stableBones{},rootUpdates{},nodeCalls{},stackedUpdates{};
 unsigned skipped06{};bool deferredRoot06{},activeScale=true;
 struct {bool reverse=false;struct{bool enabled=false;}transit;bool failed=false;}admit;
 struct R{struct V{float load(){return 1;}}before[5];}*readings=nullptr;
 std::array<AV,5> bones{};
 AV* alt=nullptr;
 float drawn(float t){return t;}
 AV* scaleBone(AV*,unsigned i){return i==0 && alt?alt:&bones[i];}
 static auto stamp(const void* p){return reinterpret_cast<uintptr_t>(p);}
    void nodes(AV* root,float time,bool release,bool meshChanged=false){
        if(!root||!activeScale)return;
        const auto clock=m50::timing(admit.reverse);
        const float height=clock.height.at(time), body=admit.transit.enabled&&!admit.failed?drawn(time):clock.shape.at(time);
        ++nodeCalls;
        std::array<AV*,5> changed{};
        bool touched=false,smallHeight06=false;
        for(unsigned i=0;i<bones.size();++i){
            auto& s=pose[i];
            if(!s.ready)continue;
            auto* n=scaleBone(root,i);
            if(!n){evaluated[i]={};continue;}
            if(!release&&!s.read&&readings&&!s.started)s.baseline(readings->before[i].load());
            auto& last=evaluated[i];
            const float at=i?body:height;
            if(!release && last.repeat(stamp(root),stamp(n),at,n->local.scale,s.to,s.segment,s.anchor)){
                ++stableBones;continue;
            }
            // Coalesce only sub-pixel height deltas. Never mask a new graph,
            // external scale write, changed endpoint, commit or cancellation.
            if(!i && !release && !meshChanged && at>0.f && at<1.f && s.sampled &&
               !s.started && last.repeat(stamp(root),stamp(n),last.phase,n->local.scale,s.to,s.segment,s.anchor)
               && std::abs(at-last.phase)*std::abs(s.to-s.from)<.00065f && !s.segment){
                smallHeight06=!deferredRoot06;
            }
            auto next=release?s.release(stamp(root),stamp(n),n->local.scale):
                s.draw(stamp(root),stamp(n),n->local.scale,i?body:height);
            if(next){n->local.scale=*next;changed[i]=n;touched=true;}
            last={stamp(root),stamp(n),at,n->local.scale,s.to,s.segment,s.anchor};
        }
        // Never skip a local write. Let the regular animation traversal
        // propagate at most one small intermediate height-only change.
        if(smallHeight06 && changed[0] && !changed[1] && !changed[2] && !changed[3] && !changed[4]){
            ++skipped06;deferredRoot06=true;return;
        }
        if(deferredRoot06 && (release||meshChanged||height>=1.f||pose[0].started||touched)){
            changed[0]=scaleBone(root,0);
            touched=true;
        }
        if(touched){
            deferredRoot06=false;
            // Only one subtree refresh after writing all local scales.
            // Keep heel offsets, translation, rotation and the actor unchanged.
            auto* top=scaleBone(root,0);
            // Local breast/hip edits do not require updating the entire
            // character, equipment and physics tree once height has settled.
            if(!changed[0] && !release){
                for(auto* node:changed)if(node){RE::NiUpdateData data{};node->Update(data);}
                return;
            }
            if(top){++rootUpdates;stackedUpdates+=meshChanged;RE::NiUpdateData update{};top->Update(update);}
        }
    }

};
int main(){
 for(bool reverse:{false,true}){
    M m;
    m.admit.reverse=reverse;
    m.pose[0].start(1.03f,reverse?1.f:1.1f,reverse?1.1f:1.f);
    AV host;
    const int count=reverse?41:102;
    for(int i=0;i<count;++i){
        float t=3.0f*i/count;
        m.nodes(&host,t,false,i%4==0);
        auto calls=m.rootUpdates,writes=m.pose[0].samples;
        m.nodes(&host,t,false);
        assert(calls==m.rootUpdates&&writes==m.pose[0].samples);
    }
    assert(m.stableBones>=count&&m.rootUpdates+m.skipped06==m.pose[0].samples && m.rootUpdates>0);
    std::cout<<"reverse="<<reverse<<" postCalls="<<count<<" additionalRootUpdates=0 nodeWrites="<<m.pose[0].samples<<" stable="<<m.stableBones<<" forcedRefresh="<<m.rootUpdates<<" deferred="<<m.skipped06<<" withMesh="<<m.stackedUpdates<<"\n";
    M branch;branch.pose[1].start(1.03f,1.2f,1.f);
    branch.nodes(&host,4.f,false);
    assert(branch.bones[1].updates==1 && !branch.rootUpdates);
    branch.nodes(&host,4.f,false);
    assert(branch.bones[1].updates==1);
    branch.bones[1].local.scale=.9f;
    branch.nodes(&host,4.f,false);
    assert(branch.bones[1].updates==2);
    auto stable=m.stableBones;
    float t=3.f*(count-1)/count;
    m.bones[0].local.scale=.9f;
    m.nodes(&host,t,false);
    assert(m.stableBones==stable);
    AV changed;m.alt=&changed;m.nodes(&host,t,false);
    assert(m.stableBones==stable&&m.pose[0].bone==M::stamp(&changed));
 }
}
