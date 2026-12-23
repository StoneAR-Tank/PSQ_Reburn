#pragma once
#include <fstream>
#include <string>
namespace psq::localization {
inline int LanguageIndex() {
    static const int language = [] {
        std::ifstream file("Data/SKSE/Plugins/PSQ/Language.txt");
        std::string value;
        file >> value;
        if (value == "en") return 1;
        if (value == "ja") return 2;
        if (value == "tw") return 3;
        if (value == "ko") return 4;
        return 0;
    }();
    return language;
}
inline const char* Display(const char* simplified, const char* english, const char* japanese, const char* traditional, const char* korean = nullptr) {
    const char* options[]{simplified, english, japanese, traditional, korean ? korean : simplified};
    return options[LanguageIndex()];
}
}
