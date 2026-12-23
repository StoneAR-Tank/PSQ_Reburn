namespace inkPulse {
namespace nativeInk=appearance22::inkNative;
struct Daily {
    RE::NiPointer<Light> prop;
    RE::BSFixedString tex;
    float original{},last{};
    bool used{};
    void release(){
        auto* p=prop.get();
        auto* t=p&&p->material?p->GetBaseTexture():nullptr;
        if(t&&t->name.c_str()&&psq::tattoo::sameTexture(tex.c_str(),t->name.c_str())&&psq::feedback::owns(p->emissiveMult,last))
            p->emissiveMult=original;
        prop.reset();
    }
};
static std::map<std::string,Daily> breathing;
void clearDaily(){
    flow::clear();
    for(auto& [_,v]:breathing)v.release();
    breathing.clear();
}
void dailyFrame(std::uint64_t);
void wakeDaily(){
    try{static Wake<dailyFrame,50> timer;timer.schedule(1);}
    catch(...){}
}
void dailyFrame(std::uint64_t){
    if(appearance22::inkCycle.epoch.load()&1){clearDaily();return;}
    auto* player=RE::PlayerCharacter::GetSingleton();
    float t=std::chrono::duration<float>(Clock::now().time_since_epoch()%std::chrono::seconds(600)).count();
    for(auto& [_,v]:breathing)v.used=false;
    bool again=flow::tick(player);
    {
        std::scoped_lock g(nativeInk::mutex);
        for(const auto& [key,e]:nativeInk::leases){
            float strength=e.expected[4].amount;
            if(!(strength>0&&std::isfinite(strength)&&std::isfinite(e.energy)))continue;
            again=true;
            RE::BSFixedString texture(e.expected[0].path);
            auto* p=find(player,RE::BSFixedString(e.node),texture);
            if(!p||!std::isfinite(p->emissiveMult)||p->emissiveMult<=0)continue;
            auto& d=breathing[key];
            d.used=true;
            if(current&&current->property.get()==p)continue;
            if(d.prop.get()!=p||d.tex!=texture){
                d.release();d.prop.reset(p);d.tex=texture;d.original=d.last=p->emissiveMult;
            }
            if(!psq::feedback::owns(p->emissiveMult,d.last)){
                if(!psq::feedback::owns(p->emissiveMult,strength))continue;
                d.original=p->emissiveMult;
            }
            d.last=psq::aura51::daily(strength,e.energy,t);
            p->emissiveMult=d.last;
        }
    }
    for(auto i=breathing.begin();i!=breathing.end();)if(i->second.used)++i;else{i->second.release();i=breathing.erase(i);}
    if(again)wakeDaily();
}
}

