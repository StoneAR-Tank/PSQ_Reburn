#pragma once
#include <algorithm>
#include <filesystem>
#include <string>
#include <string_view>

namespace psq::resources {
inline bool startsWith(std::string_view text, std::string_view lower) {
    if (text.size() < lower.size()) return false;
    for (size_t i = 0; i < lower.size(); ++i) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != lower[i]) return false;
    }
    return true;
}

inline std::string archivePath(std::string path) {
    std::replace(path.begin(), path.end(), '/', '\\');
    if (path.starts_with("\\\\")) return {}; // Never reinterpret a UNC path.
    if (path.starts_with('\\')) path.erase(0, 1);
    path.erase(std::unique(path.begin(),path.end(),[](char a,char b){return a=='\\'&&b=='\\';}),path.end());
    if (startsWith(path, "data\\")) path.erase(0, 5);
    if (path.empty() || path.back() == '\\' || path.find(':') != path.npos) return {};
    // BSA paths are byte strings. Do not round-trip a mod's non-ASCII
    // file name through the Windows ANSI codepage just to detect traversal.
    std::string_view parts(path);
    for (;;) {
        const auto sep=parts.find('\\');
        auto part=parts.substr(0,sep);
        if(part==".."||part=="."||part.empty())return {};
        if(sep==parts.npos)break;
        parts.remove_prefix(sep+1);
    }
    for (auto root : {"meshes\\", "textures\\", "sound\\", "scripts\\", "interface\\", "seq\\"}) {
        if (startsWith(path, root)) return path;
    }
    return {};
}

template <class Open>
bool exists(const char* path, bool archiveReady, Open open) {
    if (!path || !*path) return false;
    std::error_code error;
    auto slash=[](char c){return c=='\\'||c=='/';};
    if(slash(path[0])&&slash(path[1]))return false;
    try {
        if (std::filesystem::is_regular_file(path, error)) return true;
    } catch (const std::filesystem::filesystem_error&) { /* try archive as bytes */ }
    if (!archiveReady) return false;
    const auto relative = archivePath(path);
    if(relative.empty())return false;
    try{return open(relative);}catch(const std::exception&){return false;}
}
}
