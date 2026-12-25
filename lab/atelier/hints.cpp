// Exercise the actual menu captions and delayed hint routing without starting the game.
#include "PanelLocale.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <iterator>
namespace scarlet {
    struct Prefs { bool tips=true; };
    Prefs& get(){static Prefs prefs;return prefs;}
}
namespace panel46 {
    struct Op { int id;std::string kind,a,role,key; };
    struct Offer { int cost;const char* name;int gain; };
    inline constexpr Offer offers[]{{123,"Energy",17}};
    bool controlKind(const std::string& k){return k!="text";}
    int choiceForButton(int id){return id==321?1:0;}
}
struct Value {
    std::string text;
    Value()=default;
    explicit Value(double){}
    explicit Value(const char* x):text(x){}
    bool IsObject(){return true;}
    bool IsDisplayObject(){return false;}
    bool GetMember(const char*,Value*){return false;}
    bool IsNumber(){return false;}
    double GetNumber(){return 0.;}
    void SetMember(const char*,Value){}
};
struct Movie {
    std::string last;
    bool Invoke(std::string_view key,void*,Value* arg,int n){
        assert(key=="_root.uxShowTip"&&arg&&n==1);last=arg->text;return true;
    }
    bool GetVariable(Value*,const char*){return false;}
};
struct Menu {
    bool transform{};
    std::vector<panel46::Op> previousRows;
    Movie mock;
    Movie* uiMovie=&mock;
    #include "atelier/PanelHelp.inc"
};
int main(int argc,char** argv){
    assert(argc==2);
    const auto index=psq::localization::LanguageIndex();
    assert(index==std::stoi(argv[1]));
    using namespace psq::paneltext;
    assert(std::is_sorted(std::begin(inkEntries),std::end(inkEntries),
        [](const auto& a,const auto& b){return a.key<b.key;}));
    for(const auto& x:inkEntries){
        assert(Resolve(x.key)==x.values[index]);
        assert(!Resolve(x.key).empty());
        if(index==1||index==4)assert(x.key!=x.values[index]);
    }
    Menu menu;
    const std::string tip="全身进化会覆盖其他所有 PSQ 纹身。仅在变身时显示，关闭后恢复各部位设置。";
    std::string raw="全身进化",actual=Resolve(raw);
    menu.previousRows={{111,"text","title","",""},{212,"option",actual,"sgChoice","Ink:design"},
        {313,"option","Item {name}","sgSwitchOn","name"},{321,"upgradeIcon","energy","",""}};
    if(index)menu.authoredCaptions={"",raw,"Item {name}","energy"};
    menu.describeButton(111);assert(menu.mock.last.empty());
    menu.describeButton(212);assert(menu.mock.last==Resolve(tip));
    menu.describeButton(313);assert(menu.mock.last.find("Item {name}")!=std::string::npos);
    menu.describeButton(321);assert(menu.mock.last.find("123")!=std::string::npos&&menu.mock.last.find("17")!=std::string::npos);
    scarlet::get().tips=false;menu.mock.last.clear();menu.describeButton(212);
    assert(menu.mock.last.empty());
    std::cout<<"Atelier hints locale "<<index<<" entries "<<std::size(inkEntries)<<" passed\n";
}
