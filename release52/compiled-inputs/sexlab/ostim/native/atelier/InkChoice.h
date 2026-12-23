#pragma once
// Keep all quest IDs intact. Menu positions are not saved IDs.
namespace psq::inkChoice {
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
