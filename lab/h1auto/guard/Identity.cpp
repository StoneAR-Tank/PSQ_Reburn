#include "Identity.h"
#include <windows.h>
#include <bcrypt.h>
namespace psq::graphs {
struct Handles {
    HANDLE file{INVALID_HANDLE_VALUE};
    BCRYPT_ALG_HANDLE provider{};
    BCRYPT_HASH_HANDLE hash{};
    ~Handles(){
        if(hash) BCryptDestroyHash(hash);
        if(provider) BCryptCloseAlgorithmProvider(provider,0);
        if(file!=INVALID_HANDLE_VALUE) CloseHandle(file);
    }
};
bool matchesFile(const wchar_t* path,Dependency dep) noexcept {
    const bool o=dep==Dependency::OAR;
    const char* expected=o?"6f513a77a5199f3decccf99b290fe707a339cf596322179f97d6479fdba6d71f":
                          "459f84edf5f1525654b768999fc49be9a4faf765be93b39d51c521b6b69def09";
    Handles h;
    h.file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
    LARGE_INTEGER size{};
    if(h.file==INVALID_HANDLE_VALUE || GetFileType(h.file)!=FILE_TYPE_DISK ||
       !GetFileSizeEx(h.file,&size) || size.QuadPart!=(o?3115008:845824) ||
       BCryptOpenAlgorithmProvider(&h.provider,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0 ||
       BCryptCreateHash(h.provider,&h.hash,nullptr,0,nullptr,0,0)<0)return false;
    BYTE buffer[16384],digest[32];
    DWORD n{};
    for(auto remaining=size.QuadPart;remaining>0;remaining-=n) {
        if(!ReadFile(h.file,buffer,sizeof buffer,&n,nullptr)||!n||n>remaining||
           BCryptHashData(h.hash,buffer,n,0)<0)return false;
    }
    if(BCryptFinishHash(h.hash,digest,sizeof digest,0)<0)return false;
    constexpr char hex[]="0123456789abcdef";
    for(auto byte:digest)if(hex[byte>>4]!=*expected++ || hex[byte&15]!=*expected++)return false;
    return true;
}
bool matchesModule(std::uintptr_t base,Dependency dep) noexcept {
    if(!base)return false;
    wchar_t path[4096];
    auto n=GetModuleFileNameW(reinterpret_cast<HMODULE>(base),path,4096);
    return n && n<4096 && matchesFile(path,dep);
}
}

