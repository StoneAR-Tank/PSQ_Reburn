#pragma once
#include "Localization33.h"
#include <algorithm>
#include <iterator>
#include <string>
#include <string_view>

namespace psq::paneltext {
struct Entry {std::string_view key; const char* values[5];};
inline constexpr Entry entries[]{
#include "PanelLocaleCatalog.inc"
};

inline std::string Resolve(std::string_view key){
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
}
