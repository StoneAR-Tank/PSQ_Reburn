// Compile the production layout against a recording canvas without loading Skyrim.
#include <cassert>
#include <string>
#include <string_view>
#include <vector>
#include <set>
#include <iostream>
using std::string;
namespace transform47::ink50 {constexpr const char* areas[]{"方案","身体","面部","双手","双脚"};}
namespace panel46{
struct Grid{
    int x0,w,g,n;
    int x(int i)const{return x0+i*(w+g)/n;}
    int width(int i)const{return x(i+1)-x(i)-g;}
};
}
struct Row{string key,value,member; int flags{};};
struct Item{int x,y,w,h,id;string k,a;};
struct Canvas{
    std::vector<Item>& items;
    void draw(string k,int x,int y,int w,int h,string a,string="",int id=-1,string="",string=""){
        items.push_back({x,y,w,h,id,k,a});
    }
    void divider(int x,int y,int w){draw("rule",x,y,w,24,"");}
    void edit(int id,int x,int y,int w,int h,const Row&,string label){draw("toggle",x,y,w,h,label,"",id);}
};
struct Test{
    int inkArea{},inkAreaFirst=240;
    bool on{};
    string notice;
    std::vector<Row> rows;
    std::vector<const Row*> filtered()const{
        std::vector<const Row*> out;
        for(auto& r:rows)out.push_back(&r);
        return out;
    }
    const Row* byKey(std::string_view k)const{for(auto& r:rows)if(r.key==k)return &r;return nullptr;}
    bool inkOn(int)const{return on;}
    int buttonFor(std::string_view k)const{
        int n=10;for(auto& r:rows){if(r.key==k)return n;++n;}return -1;
    }
    string inkFeedback()const{return "纹身已生效";}
    void inkTray(Canvas,int,int)const{}
    #include "atelier/InkPanel.inc"
};
int main(){
    int cases=0;
    for(string mode:{"full","belly","fixed"})for(bool active:{false,true})for(int region=0;region<5;++region){
        bool linked=mode=="full"&&active;
        if(linked&&region)continue;
        for(int width:{462,484}){
            Test t{region,240,active,{},{}};
            t.rows.push_back({"Ink:active","",""});
            if(region==0){
                t.rows.push_back({"Ink:design",mode,mode});
                t.rows.push_back({"Ink:evolve","",""});
            }
            for(auto k:{"TattooTransformOnly","Ink:all","InkStatus","InkRepair","InkRefresh"})t.rows.push_back({k,"",""});
            std::vector<Item> ops;
            t.paintInkPatterns({ops},744,width);
            std::set<int> ids;
            bool warning=false,flow=false,all=false;
            for(auto& a:ops){
                assert(a.x>=744 && a.x+a.w<=744+width && a.y>=210 && a.y+a.h<=603);
                if(a.id>=0)assert(ids.insert(a.id).second);
                warning|=a.a.find("覆盖其他所有 PSQ 纹身")!=string::npos;
                flow|=a.a=="逐纹流光";
                all|=a.a.starts_with("同时启用");
                for(auto& b:ops)if(&a!=&b)
                    assert(a.x+a.w<=b.x||b.x+b.w<=a.x||a.y+a.h<=b.y||b.y+b.h<=a.y);
            }
            assert(warning==(mode=="full"&&!region));
            assert(flow==linked && all==(mode!="full"||region!=0));
            assert(ids.contains(t.buttonFor("Ink:active")));
            assert(ids.contains(t.buttonFor("InkRefresh"))&&ids.contains(t.buttonFor("InkRepair")));
            ++cases;
        }
    }
    std::cout<<cases<<" tattoo layouts verified, no overlap, distinct actions, warnings and linked controls OK\n";
}
