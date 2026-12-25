#pragma once
#include <string_view>
// Keep all quest IDs intact. Menu positions are not saved IDs.
namespace psq::inkChoice {
// Restrict both effect passes to actual RaceMenu overlay node names.
constexpr bool overlay(unsigned area,std::string_view name){
    constexpr std::string_view labels[]{"Body [Ovl","Hands [Ovl","Face [Ovl"};
    if(area>=3||!name.starts_with(labels[area])||name.back()!=']')return false;
    auto digits=name.substr(labels[area].size());
    digits.remove_suffix(1);
    if(digits.empty()||digits.size()>4||digits.find_first_not_of("0123456789")!=digits.npos)return false;
    unsigned number=0;
    for(char digit:digits)number=number*10+unsigned(digit-'0');
    return number<1024 && (digits.size()==1||digits.front()!='0');
}
constexpr int full=20, last=18;
constexpr int resolve(int saved,bool supported,bool explicitBelly){
    return saved==0 && supported && !explicitBelly ? full : saved;
}
constexpr int menuIndex(int id,bool supported){
    if(id==full)return 0;
    if(id<0||id>last)return -1;
    return id+int(supported);
}
constexpr int fromMenu(int pos,bool supported){
    if(pos<0||pos>last+int(supported))return -1;
    if(supported&&pos==0)return full;
    return pos-int(supported);
}
constexpr bool eligible(int sex,int family){return sex==1&&family==0;}
constexpr bool loadLegacy(unsigned version,unsigned size,unsigned read,unsigned flag){
    return version==1 && size==1 && read==1 && flag==1;
}
}
