#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
namespace psq {
inline int disposition(int current,float amount,float rank,float roll){
    if(current < -4 || current >= 4 || !std::isfinite(amount) || !std::isfinite(rank) || !std::isfinite(roll))return current;
    // Preserve the original float threshold and tie at each hundred points.
    float threshold=amount/5.f+rank*20.f;
    while(current<4 && threshold>=roll){++current;threshold-=100.f;}
    return current;
}
template<class T> std::vector<T> uniqueMembers(const std::vector<T>& raw){
    std::vector<T> result;result.reserve(raw.size());
    for(auto member:raw)
        if(member&&std::find(result.begin(),result.end(),member)==result.end())result.push_back(member);
    return result;
}
template<class T> bool sameMembers(const std::vector<T>& raw,const std::vector<T>& saved){
    if(raw!=saved)return false;
    for(auto it=raw.begin();it!=raw.end();++it)
        if(!*it||std::find(raw.begin(),it,*it)!=it)return false;
    return true;
}
// First occurrence indexes preserve the ordering of the saved counter arrays.
template<class T> std::vector<int> previousSlots(const std::vector<T>& people,const std::vector<T>& previous){
    std::vector<int> slots;
    slots.reserve(people.size());
    for(auto actor:people){
        auto it=std::find(previous.begin(),previous.end(),actor);
        slots.push_back(actor&&it!=previous.end()?static_cast<int>(it-previous.begin()):-1);
    }
    return slots;
}
template<class T> std::vector<int> departedSlots(const std::vector<T>& previous,const std::vector<T>& people,T player){
    std::vector<int> slots;
    for(auto it=previous.begin();it!=previous.end();++it){
        if(*it&&*it!=player&&std::find(people.begin(),people.end(),*it)==people.end()
            &&std::find(previous.begin(),it,*it)==it)slots.push_back(static_cast<int>(it-previous.begin()));
    }
    return slots;
}
inline float affordable(float requested,float available){
    if(!std::isfinite(requested)||!std::isfinite(available)||requested<=0.f||available<=0.f)return 0.f;
    return (std::min)(requested,available);
}
}

