std::string translate(std::string s){
    if(s.empty()||s[0]!='$')return s;
    static const std::unordered_map<std::string,std::string> strings={
#include "PanelStrings47.inc"
    };
    if(auto it=strings.find(s);it!=strings.end())return it->second;
    if(s=="$None"||s=="$OFF")return "关闭";
    if(s=="$ON")return "开启";
    return s;
}
struct Row {std::string key,kind,label,value;int flags;int slot=-1;RE::FormID owner=0;std::string member;int settingsCategory=-1;std::optional<double> sliderValue;std::optional<bool> toggleState;};
struct Dialog {std::vector<std::string> options;std::vector<int> sources; RE::FormID outfitRace{}; double start{},def{},step=1,low{},high=100;};
enum class Task {draw,open,commit,info};
struct Result {
    std::optional<bool> toggleValue;
    bool summaryOnly=false;
    std::chrono::steady_clock::time_point drawRequested=std::chrono::steady_clock::now();
    int ticket{};Task task{};std::string key,message;std::vector<Row> rows;Dialog dialog;bool done{},error{},confirmed{}; int slot=-1; RE::FormID owner=0; std::string member;
};
