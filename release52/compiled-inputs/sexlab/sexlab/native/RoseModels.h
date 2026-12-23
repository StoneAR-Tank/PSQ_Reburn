#pragma once
#include "RoseAdapter.h"
#include <string>
#include <vector>
#include <map>
#include <tuple>
namespace psq::coronation::model {
using ID=std::uint32_t;
inline std::string path(std::string_view input){
    if(input.size()<5||input.size()>512)return {};
    std::string q(input);
    for(char& c:q)c=adapter::fold(c);
    if(q.starts_with("data\\"))q.erase(0,5);
    if(q.starts_with("meshes\\"))q.erase(0,7);
    if(q.empty()||q.front()=='\\'||q.find(':')!=q.npos||q.find("..")!=q.npos||
       q.find("\\\\")!=q.npos||!q.ends_with(".nif"))return {};
    return "meshes\\"+q;
}
struct Asset{
    ID armor,mask,addon;
    std::string nif;
    bool operator==(const Asset&)const=default;
};
struct Recipe{
    int epoch{},family{},revision{},preset{};
    ID race{};
    bool female{},active{};
    std::string body;
    std::vector<Asset> parts;
    bool operator==(const Recipe&)const=default;
};
// Keep at most one recipe, never a game pointer, a shader lease, a fit,
// a protection verdict, a fallback inventory plan or a negative resource test.
struct Book{
    Recipe key;
    using Shape=std::tuple<ID,unsigned,std::string>;
    std::map<Shape,Group> shapes;
    std::vector<std::string> pending;
    std::size_t cursor{};
    unsigned hits{},misses{},headers{};
    bool stalled{},reused{};
    void clear(){*this=Book{};}
    void bind(Recipe next){
        if(!next.parts.empty()&&key==next){
            reused=true;hits=misses=0;return;
        }
        clear();key=std::move(next);
        for(const auto& m:key.parts){
            if(!m.nif.empty()&&pending.size()<24&&std::find(pending.begin(),pending.end(),m.nif)==pending.end())pending.push_back(m.nif);
        }
    }
    template<class Read>bool prefetch(Read&& read){
        if(stalled||cursor>=pending.size())return false;
        const auto& name=pending[cursor++];
        if(read(name))++headers;
        return true;
    }
    Group infer(ID id,std::string_view label,Group expected){
        if(label.empty()||label.size()>192)return adapter::byLeaf(label,expected);
        auto shape=Shape{id,unsigned(expected),std::string(label)};
        if(auto p=shapes.find(shape);p!=shapes.end()){++hits;return p->second;}
        ++misses;
        Group k=adapter::byLeaf(label,expected);
        if(shapes.size()<384)shapes.emplace(std::move(shape),k);
        return k;
    }
};
}
