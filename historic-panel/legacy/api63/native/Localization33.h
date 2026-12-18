#pragma once
#include <fstream>
#include <string>
namespace psq::localization {
inline const char* Display(const char* simplified, const char* english, const char* japanese, const char* traditional) {
    static const int language = [] {
        std::ifstream file("Data/SKSE/Plugins/PSQ/Language.txt");
        std::string value;
        file >> value;
        if (value == "en") return 1;
        if (value == "ja") return 2;
        if (value == "tw") return 3;
        return 0;
    }();
    const char* options[]{simplified, english, japanese, traditional};
    return options[language];
}
}
