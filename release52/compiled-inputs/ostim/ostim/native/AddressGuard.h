#pragma once
#include <array>
#include <filesystem>
#include <fstream>
#include <cstdint>
#include <string>

namespace psq::address {
// Same discriminator, version and header layouts as the linked CommonLib IDDB.
// Check file bounds before allowing native registration. This is not a proof
// that every relocation exists in a third-party database.
using Version=std::array<std::uint32_t,4>;
inline bool header(std::istream& data,std::uint64_t bytes,const Version& expected) {
    auto read=[&](std::uint32_t& v){return bool(data.read(reinterpret_cast<char*>(&v),sizeof(v)));};
    std::uint32_t fmt{},pointer{},count{},n{};
    if(bytes<32||!read(fmt)||(fmt!=1 && fmt!=2 && fmt!=5))return false;
    for(auto target:expected){
        std::uint32_t v{};
        if(!read(v)||v!=target)return false;
    }
    if(fmt==5){
        if(bytes<96)return false;
        data.ignore(64);
        return read(pointer)&&pointer==8&&read(n)&&read(count)&&count>0&&count<=(bytes-96)/4;
    }
    if(!read(n)||n>bytes-32 || n>0x7fffffffU)return false;
    data.ignore(n);
    return read(pointer)&&pointer==8&&read(count)&&count>0&&count<=bytes-32-n;
}
inline bool present(const std::filesystem::path& file,const Version& expected) noexcept {
    try{
        std::error_code ec;
        const auto n=std::filesystem::file_size(file,ec);
        if(ec)return false;
        std::ifstream data(file,std::ios::binary);
        return data && header(data,n,expected);
    }catch(...){return false;}
}
#ifdef HAS_SKYRIM_MULTI_TARGETING
inline bool ready()noexcept {
    try{
        const auto v=REL::Module::get().version();
        const auto name=std::string("Data/SKSE/Plugins/")+(REL::Module::IsAE()?"versionlib-":"version-")+v.string()+".bin";
        return present(name,Version{v[0],v[1],v[2],v[3]});
    }catch(...){return false;}
}
#endif
}
