#pragma once
#include "Localization33.h"
#include <algorithm>
#include <format>
#include <iterator>
#include <string>
#include <string_view>

namespace psq::paneltext {
struct Entry {std::string_view key; const char* values[5];};
inline constexpr Entry entries[]{
#include "PanelLocaleCatalog.inc"
};
inline constexpr Entry scarletEntries[]{
#include "ScarletLocale.inc"
};

inline constexpr Entry inkEntries[]{
#include "atelier/InkLocale.inc"
};

inline std::string Resolve(std::string_view key){
    // Keep IDs, gear paths and actor names intact. Only full, authored labels match.
    if(key.empty())return {};
    const auto ink=std::lower_bound(std::begin(inkEntries),std::end(inkEntries),key,
        [](const Entry& e,std::string_view v){return e.key<v;});
    if(ink!=std::end(inkEntries) && ink->key==key)
        return ink->values[localization::LanguageIndex()];
    const auto item=std::lower_bound(std::begin(scarletEntries),std::end(scarletEntries),key,
        [](const Entry& e,std::string_view v){return e.key<v;});
    if(item!=std::end(scarletEntries) && item->key==key)
        return item->values[localization::LanguageIndex()];
    if(key=="$PSQPanel_InkRefresh"){constexpr const char* v[]{"强制刷新纹身","Refresh tattoos","タトゥーを再描画","強制重新整理紋身","문신 강제 새로고침"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkStatus"){constexpr const char* v[]{"纹身状态","Tattoo status","タトゥー状態","紋身狀態","문신 상태"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkPending"){constexpr const char* v[]{"等待读取","Awaiting paint","描画待ち","等待讀取","적용 대기"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkHidden"){constexpr const char* v[]{"仅变身显示，当前为常态","Hidden outside transformation","変身時のみ表示","僅變身顯示，目前為常態","변신 중에만 표시"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkInactive"){constexpr const char* v[]{"魅魔或纹身未启用","Succubus or tattoos inactive","サキュバスまたはタトゥーが無効","魅魔或紋身未啟用","서큐버스 또는 문신 비활성"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkMissing"){constexpr const char* v[]{"缺少 RaceMenu SKEE","RaceMenu SKEE missing","RaceMenu SKEE がありません","缺少 RaceMenu SKEE","RaceMenu SKEE 없음"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkCovered"){constexpr const char* v[]{"检查遮挡装备及 bEnableOverlays=1","Check covering gear and bEnableOverlays=1","装備と bEnableOverlays=1 を確認","檢查遮擋裝備及 bEnableOverlays=1","장비 가림 및 bEnableOverlays=1 확인"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkFull"){constexpr const char* v[]{"槽位已满，请调高 skee64.ini 的 iNumOverlays","Slots full: raise iNumOverlays in skee64.ini","空きなし：skee64.ini の iNumOverlays を増やす","槽位已滿，請調高 skee64.ini 的 iNumOverlays","슬롯 부족: skee64.ini의 iNumOverlays 늘리기"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_InkChanged"){constexpr const char* v[]{"纹身槽位已变动，请刷新","Slot ownership changed; refresh","スロット変更：再描画してください","紋身槽位已變動，請重新整理","슬롯 변경됨. 새로고침 필요"};return v[localization::LanguageIndex()];}
    if(key=="$PSQPanel_UBEUseSelectedInk"){
        constexpr const char* text[]{"UBE 请用自选纹身","UBE: use selected tattoos","UBEは選択式タトゥーを使用","UBE 請用自選紋身","UBE: 선택 문신 사용"};
        return text[localization::LanguageIndex()];
    }
    if(key=="$PSQPanel_UBEInkUnavailable"){
        constexpr const char* text[]{"无男性 UBE 贴图","No male UBE texture","男性UBE用テクスチャなし","無男性 UBE 貼圖","남성 UBE 텍스처 없음"};
        return text[localization::LanguageIndex()];
    }
    if(key=="$PSQPanel_GrowthReading"){
        constexpr const char* text[]{"正在更新成长记录…","Updating growth records…","成長記録を更新中…","正在更新成長紀錄…","성장 기록을 갱신하는 중…"};
        return text[localization::LanguageIndex()];
    }
    const auto entry=std::lower_bound(std::begin(entries),std::end(entries),key,
        [](const Entry& item,std::string_view value){return item.key<value;});
    if(entry!=std::end(entries) && entry->key==key)
        return entry->values[localization::LanguageIndex()];
    return key.starts_with("$PSQPanel_") ? "["+std::string(key)+"]" : std::string(key);
}
// Translate the complete PSQ format string before inserting the player's values.
// User-provided names are arguments and cannot become format tokens.
template<class... A>
inline std::string Format(std::string_view key,const A&... args){
    return std::vformat(Resolve(key),std::make_format_args(args...));
}
// A summary card has less room than the actual selector. Keep the full
// localized name in dialogs and never shorten arbitrary external gear names.
inline std::string CardLabel(std::string_view key){
    std::string label=Resolve(key);
    // Only the compact equipment card uses the short name. Keep the full title in the picker.
    if(label=="ヘレナ・サキュバス")return "ヘレナ";
    if(label=="헬레나 서큐버스")return "헬레나";
    const int locale=localization::LanguageIndex();
    if(locale!=1 && locale!=4)return label;
    if(label=="Helena Succubus")return "Helena";
    constexpr std::string_view brand="WeiLong · ";
    const bool branded=label.starts_with(brand);
    std::string_view name=label;
    if(branded)name.remove_prefix(brand.size());
    if(name=="Violet dragon horns")return "Violet horns";
    if(name=="White dragon horns")return "White horns";
    if(name=="Black dragon horns")return "Black horns";
    if(branded){
        for(const auto& entry:scarletEntries)if(name==entry.values[locale])return std::string(name);
    }
    return label;
}
}
