// Only a member's eye/ink settings and joined day come from the VM. Keep these
// rows in the same positions while they load. Never cache actor pointers.
namespace roster50 {
using Rows=std::vector<Row>;
using Members=std::array<std::pair<RE::FormID,std::string>,4>;
inline std::optional<Members> identity(const Rows& list){
    Members slots{};
    for(const auto& row:list){
        if(row.slot==-1 && !row.owner)continue;
        if(row.slot<0 || row.slot>=4 || !row.owner)return std::nullopt;
        auto& slot=slots[row.slot];
        if(!slot.first && std::any_of(slots.begin(),slots.end(),[&](const auto& other){return other.first==row.owner;}))
            return std::nullopt;
        if(slot.first && (slot.first!=row.owner || slot.second!=row.member))return std::nullopt;
        slot={row.owner,row.member};
    }
    return slots;
}
inline int field(const Row& row){
    if(row.slot<0 || row.slot>=4)return -1;
    if(row.key=="$PSQ_ThrallJoined")return 0;
    if(row.key.empty() || row.key.back()!='0'+row.slot)return -1;
    const auto key=std::string_view(row.key).substr(0,row.key.size()-1);
    if(key=="ThrallEyes")return 1;
    if(key=="ThrallTattoo")return 2;
    return -1;
}
// Preserve the *fresh* pools, skills, capacity, name, status, action bindings
// and list order. Refuse partial, duplicate or mismatched callbacks atomically.
inline bool merge(Rows& live,const Rows& details){
    const auto current=identity(live);
    if(!current || current!=identity(details))return false;
    std::array<const Row*,12> values{};
    for(const auto& r:details){
        const int index=field(r);
        if(index<0)continue;
        auto& cell=values[3*r.slot+index];
        if(cell || (index ? r.kind!="menu" : r.kind!="read"))return false;
        cell=&r;
    }
    for(int i=0;i<4;++i)if((*current)[i].first)
        for(int k=0;k<3;++k)if(!values[3*i+k])return false;
    for(auto& r:live){
        const int index=field(r);
        if(index<0)continue;
        const auto& value=*values[3*r.slot+index];
        r.value=value.value;
        if(index)r.flags=value.flags;
    }
    return true;
}
inline const char* changed(){
    return psq::localization::Display("眷属名单已变动，请刷新。","Roster changed. Refresh to continue.",
        "眷属が変更されました。再読み込みしてください。","眷屬名單已變動，請重新整理。","권속 목록이 변경되었습니다. 새로 고침하세요.");
}
inline const char* failed(){
    return psq::localization::Display("未能读取眷属外观，请刷新。","Could not read appearance. Refresh to try again.",
        "眷属の外見を読み込めませんでした。再読み込みしてください。","無法讀取眷屬外觀，請重新整理。","권속 외형을 불러오지 못했습니다. 새로 고침하세요.");
}
}
