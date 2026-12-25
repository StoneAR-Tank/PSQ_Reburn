// Offline. No DLL execution, game, or process manipulation. Both supported
// call orders are represented by inert arrays with headers from the local files.
#include "guard/GraphGate.h"
#include "guard/VerifiedChain.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <barrier>
#include <algorithm>
#include <set>
#include <string>
#include <latch>
using namespace psq::graphs;
using namespace std::chrono_literals;
void checkChain() {
    std::vector<unsigned char> blob(callRva+0x1000+oar.imageSize+bdi.imageSize+128+4096,0);
    const Addr game=reinterpret_cast<Addr>(blob.data())+4096,site=game+callRva;
    const Addr r=site+0x1000,b=r+oar.imageSize,p=b+bdi.imageSize,q=p+32,orig=game+0x6000;
    auto put=[](Addr a,auto val){std::memcpy(reinterpret_cast<void*>(a),&val,sizeof val);};
    auto thunk=[&](Addr a,Addr to){put(a,std::uint32_t{0x25ff});put(a+6,to);};
    auto init=[](const char* file,Addr base,Build def){
        std::ifstream in(file,std::ios::binary);
        assert(in.read(reinterpret_cast<char*>(base),4096));
        assert(in.read(reinterpret_cast<char*>(base+def.entry),16));
    };
    init("oar.fixture",r,oar);init("bdi.fixture",b,bdi);
    auto valid=[&](Addr addr,size_t len,Addr own,bool exec){
        if(!addr||addr<game-4096||len>blob.size()||addr-(game-4096)>blob.size()-len)return false;
        const auto owner=addr<r?game:addr<b?r:addr<p?b:0;
        if(own && own!=owner)return false;
        return !exec || addr==game-4096 || addr==site || addr==orig || addr==r+oar.entry || addr==b+bdi.entry || addr==p||addr==q;
    };
    auto test=[&](){return validated(game,r,b,valid);};
    assert(!validated(game,0,b,valid).site && !validated(game,r,0,valid).site && !test().site);
    for(bool first:{true,false}){
        const Addr head=first?b+bdi.entry:r+oar.entry,other=first?r+oar.entry:b+bdi.entry;
        const Addr headLink=first?b+bdi.previous:r+oar.previous,otherLink=first?r+oar.previous:b+bdi.previous;
        put(site,std::uint8_t{0xE8});put(site+1,std::int32_t(p-site-5));
        thunk(p,head);thunk(q,other);put(headLink,q);put(otherLink,orig);
        const Chain expected{site,p,first};
        assert(test()==expected);
        put(headLink,other);assert(test()==expected);put(headLink,q);
        for(Addr address:{site,site+1,p,p+2,p+6,q,q+4,q+6,r+0x118+8,b+0x138+8,
                          r+0x118+80,b+0x138+80,r+oar.entry,b+bdi.entry,headLink,otherLink}){
            auto& byte=*reinterpret_cast<std::uint8_t*>(address);
            byte^=0x01;assert(!test().site);byte^=0x01;assert(test()==expected);
        }
        for(Addr bad:{Addr{},site,game+4,p,q,r+oar.entry,b+bdi.entry,Addr(-1)}) {
            put(otherLink,bad);assert(!test().site);put(otherLink,orig);
        }
        put(p+6,Addr(-1));assert(!test().site);thunk(p,head);
        put(headLink,Addr(-1));assert(!test().site);put(headLink,q);
        const auto low=game-4096;
        thunk(low,head);put(site+1,static_cast<std::int32_t>(low-site-5));
        assert((test()==Chain{site,low,first}));
        put(site+1,INT32_MIN);assert(!test().site);
    }
    std::cout<<"PASS matched DLL headers and code, both chain orders, missing/changed image, corrupted stub, incomplete/unknown chain and cycle rejected\n";
}
struct Var {
    std::string name;
    unsigned type,value;
    bool operator==(const Var&)const=default;
};
void concurrency() {
    std::ifstream file("live-vars.txt");
    std::vector<Var> vars; Var v;
    while(file>>v.name>>v.type>>v.value)vars.push_back(v);
    assert(vars.size()==354);
    std::vector<Var> table(vars.begin(),vars.begin()+307);
    std::set<std::string> present;
    for(auto& it:table)present.insert(it.name);
    Gate gate;
    std::atomic_int writers{},n{},seen{};
    auto add=[&](int id){
        assert(++writers==1);
        for(size_t j=307;j<vars.size();++j)
            if(present.insert(vars[j].name).second)table.push_back(vars[j]);
        ++n;assert(--writers==0);return id;
    };
    auto observe=[&](Sample sample){assert(sample.call>0&&sample.waitUs>=0&&sample.linkUs>=0);++seen;};
    std::latch entered(1);
    std::thread t1([&]{
        const int answer=gate.dispatch("Actors\\Character",[&]{
            entered.count_down();
            const auto deadline=std::chrono::steady_clock::now()+4s;
            while(!gate.waits.load()&&std::chrono::steady_clock::now()<deadline)std::this_thread::yield();
            assert(gate.waits.load()==1);
            return add(1);
        },observe);assert(answer==1);
    });
    entered.wait();
    assert(gate.dispatch("Actors\\Horse",[]{return 3;},observe)==3);
    assert(gate.dispatch("data/MESHES/ACTORS/character/",[&]{return add(2);},observe)==2);
    t1.join();
    assert(n==2 && table==vars && gate.calls==2 && gate.waits==1);
    for(auto& item:table)if(item.value==0x3f000000)assert(item.type==4);
    std::barrier sync(8);
    std::vector<std::jthread> threads;
    for(int i=0;i<8;++i)threads.emplace_back([&,i]{
        for(int k=0;k<1000;++k){
            sync.arrive_and_wait();
            assert(gate.dispatch("Actors\\Character",[&]{return add(i);},observe)==i);
        }
    });
    threads.clear();
    assert(gate.calls==8002 && n==8002 && table==vars && seen<=22);
    assert(gate.dispatch("Actors\\Character",[&]{return gate.dispatch("Actors\\Character",[]{return 42;},observe);},observe)==42);
    try{gate.dispatch("Actors\\Character",[]()->int{throw 1;},observe);assert(false);}catch(int){}
    std::jthread after([&]{assert(gate.dispatch("Actors\\Character",[]{return 17;},observe)==17);});
    after.join();
    auto empty=gate.dispatch("Actors\\Character",[]()->void*{return nullptr;},observe);
    assert(!empty);
    std::cout<<"PASS 307+47 live variable fixtures, 8002 dispatches, 1 writer maximum, stable order, no lost callbacks; re-entry, exception release, null return and unrelated project pass\n";
}
#include "guard/Identity.h"
int wmain(int argc,wchar_t** argv){
    assert(argc==1 || argc==3 || (argc==4 && std::wstring(argv[3])==L"--unsupported"));
    assert(eligible(false,1,5,97,0));
    assert(!eligible(true,1,5,97,0) && !eligible(false,1,5,97,1));
    assert(!eligible(false,1,6,1170,0) && !eligible(false,1,4,15,0) && !eligible(false,1,5,80,0));
    if(argc==4){
        auto check=[&](Addr a,Dependency dep){return matchesFile(argv[a],dep);};
        assert(!acceptedPair(1,2,check));
        std::cout<<"PASS unrecognized dependency pair rejected without loading DLLs\n";
    }
    if(argc==3){
        unsigned calls=0;
        auto check=[&](Addr a,Dependency dep){++calls;return matchesFile(argv[a],dep);};
        assert(!acceptedPair(0,2,check)&&!acceptedPair(1,0,check)&&!acceptedPair(1,1,check)&&calls==0);
        assert(acceptedPair(1,2,check)&&!acceptedPair(2,1,check));
        assert(!matchesModule(0,Dependency::OAR)&&!matchesFile(L"missing.dll",Dependency::BDI));
        for(int i=1;i<=2;++i) {
            std::ifstream in(argv[i],std::ios::binary);
            std::string bytes((std::istreambuf_iterator<char>(in)),{});
            assert(!bytes.empty());
            bytes.back()^=1;
            std::ofstream("changed.fixture",std::ios::binary).write(bytes.data(),static_cast<std::streamsize>(bytes.size()));
            assert(!matchesFile(L"changed.fixture",i==1?Dependency::OAR:Dependency::BDI));
            std::remove("changed.fixture");
        }
        std::cout<<"PASS runtime, editor, missing, swapped, authentic and modified DLLs\n";
    }
    assert(!character(nullptr));
    for(auto s:{"","Actors","Actors\\CharacterAssets","Actors/Character2/","Actors\\Character\\_1stperson","Actors\\Horse","ACTORS\\VampireLord"})assert(!character(s));
    for(auto s:{"actors\\character","Actors/Character/","meshes/Actors/Character","Data\\Meshes\\Actors\\Character\\","ACTORS\\CHARACTER"})assert(character(s));
    if(argc==3)checkChain();
    concurrency();
}
