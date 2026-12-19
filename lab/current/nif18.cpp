#include "OutfitPartitions53.h"
#include <string>
#include <algorithm>
#include <cstdio>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <tuple>
using Bytes=std::vector<unsigned char>;
bool HasSoftbodyBone(std::string_view data) {
    for (auto pos=data.find("soft_");pos!=data.npos;pos=data.find("soft_",pos+5)) {
        if (pos<4 || pos+6>=data.size() || (data[pos+5]!='l' && data[pos+5]!='r')) continue;
        auto end=pos+6;
        while (end<data.size() && data[end]>='0' && data[end]<='9') ++end;
        // NIF strings carry their byte length immediately before the name.
        std::uint32_t length{};
        std::memcpy(&length,data.data()+pos-4,sizeof(length));
        if (end>pos+6 && length==end-pos) return true;
    }
    return false;
}

auto classify(Bytes& b){
    std::vector<std::string_view> links;
    bool ok=psq::outfit53::Remap(b,{},nullptr,&links);
    std::vector<std::string> refs(links.begin(),links.end());
    std::string s(b.size(),0);
    std::transform(b.begin(),b.end(),s.begin(),[](unsigned char c){return c>='A'&&c<='Z'?c+32:c;});
    return std::tuple(ok,refs,s.find("softbody")!=s.npos||HasSoftbodyBone(s),s.find("!ube\\")!=s.npos||s.find("!ube/")!=s.npos);
}
int wmain(int argc,wchar_t** argv){
    using namespace std::chrono;
    unsigned total=0,parsed=0,errors=0;long long full=0,part=0;double old=0,now=0;
    for(int i=1;i<argc;i++)for(auto& e:std::filesystem::recursive_directory_iterator(argv[i])){
        if(!e.is_regular_file()||e.path().extension()!=L".nif"||e.file_size()>64u*1024*1024)continue;
        std::ifstream file(e.path(),std::ios::binary);
        Bytes b(e.file_size());if(!file.read((char*)b.data(),b.size()))return 3;
        auto start=steady_clock::now();
        auto a=classify(b);
        auto middle=steady_clock::now();
        auto v=psq::outfit53::metadata18(unsigned(b.size()),[&](unsigned pos,unsigned char* out,unsigned n){
            if(pos+n>b.size())return false;part+=n;std::memcpy(out,b.data()+pos,n);return true;});
        parsed+=!v.empty();
        auto c=classify(v.empty()?b:v);
        now+=duration<double,std::milli>(steady_clock::now()-middle).count();
        old+=duration<double,std::milli>(middle-start).count();
        ++total;full+=b.size();
        if(a!=c){++errors;std::wcerr<<e.path()<<L"\n";}
    }
    std::printf("real NIF count=%u sparse=%u differences=%u bytes=%lld sparseRead=%lld cpuFullMs=%.2f cpuSparseMs=%.2f\n",total,parsed,errors,full,part,old,now);
    return errors||!parsed;
}
