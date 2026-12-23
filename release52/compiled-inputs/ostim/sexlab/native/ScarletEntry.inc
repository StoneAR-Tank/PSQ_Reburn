// Modal entry lives in this menu, never calls the console or changes global text input.
#include "ScarletEyes.inc"
#include "ScarletFind.inc"
    static constexpr int changeHorn=303, showEntry=304, firstScaleText=305, cancelEntry=307, acceptEntry=308, eraseEntry=309, keyEntry=310;
    enum class Entry {none,primary,secondary,number,hex,eyes};
    Entry entry=Entry::none;
    std::string typed;
    bool overtype=false;
    int entryBack=-1;
    bool typing()const{return entry!=Entry::none;}
    bool eyeList()const{return screen==Screen::choices && (selected.key=="SuccubusEyeMaterial" || selected.key.starts_with("ThrallEyes"));}
    bool wingList()const{return screen==Screen::choices && selected.key=="SwitchWings";}
    static std::string eyeId(std::string_view name){
        for(int i=0;i<int(eyeIds.size());++i)
            if(name.starts_with(eyeNames[i]) || name.starts_with(eyeIds[i]))return eyeIds[i];
        return {};
    }
    static int markId(std::string_view name){
        for(int i=1;i<int(std::size(scarlet::designs));++i)if(name==scarlet::designs[i])return i;
        return 0;
    }
    static std::string foldID(std::string_view text){
        std::string s;
        for(unsigned char c:text){
            if(c>='a'&&c<='z')s+=char(c-'a'+'A');
            else if((c>='A'&&c<='Z')||(c>='0'&&c<='9'))s+=char(c);
        }
        return s;
    }
    int findEye()const{
        std::string query=foldID(typed);
        if(query.empty())return -1;
        int candidate=-1,score=0;
        bool byNumber=std::all_of(query.begin(),query.end(),[](char c){return c>='0'&&c<='9';});
        for(int k=0;k<int(dialog.options.size());++k){
            const auto& label=dialog.options[k];
            if(wingList() && byNumber && query==std::to_string(k+1))return k;
            auto improve=[&](std::string_view token,int weight){
                if(token.empty())return;
                int result=(token==query?100:token.starts_with(query)?60:token.find(query)!=std::string_view::npos?25:0);
                if(result && result+weight>score){candidate=k;score=result+weight;}
            };
            if(eyeList())improve(foldID(eyeId(label)),5);
            improve(foldID(label),2);
            for(auto& a:aliases)if(label.find(a.name)!=std::string::npos){
                improve(a.roman,4);improve(a.initials,3);break;
            }
        }
        return candidate;
    }
    bool startEntry(int id){
        if(typing() || pending || sidebarClosed && tab==1)return false;
        if(id==firstScaleText || id==firstScaleText+1){
            int axis=id-firstScaleText;
            if(!axisEnabled(axis))return false;
            typed=std::format("{:.2f}",.01*axisValue(axis));
            entry=axis?Entry::secondary:Entry::primary;
        }else if(id==showEntry && screen==Screen::color){
            entry=Entry::hex;typed=hex(int(value)).substr(1);
        }else if(id==showEntry && screen==Screen::number){
            entry=Entry::number;typed=std::format("{:.4f}",value);
            while(typed.ends_with('0'))typed.pop_back();
            if(typed.ends_with('.'))typed.pop_back();
        }else if(id==showEntry && (eyeList()||wingList())){
            entry=Entry::eyes;typed.clear();
        }else return false;
        entryBack=focus;overtype=true;dirty=true;focus=entry==Entry::eyes?keyEntry:acceptEntry;return true;
    }
    std::optional<double> entered()const{
        if(typed.empty())return {};
        if(entry==Entry::eyes){int i=findEye();if(i<0)return {};return i;}
        if(entry==Entry::hex){
            if(typed.size()!=6)return {};
            int rgb=0;
            for(char c:typed){
                auto i=std::string_view("0123456789ABCDEF").find(c);
                if(i>=16)return {};rgb=(rgb<<4)|int(i);
            }
            return rgb;
        }
        bool dot=false,digit=false;int places=0;double n=0,unit=1;
        for(size_t i=0;i<typed.size();++i){
            if(i==0 && typed[i]=='-' && entry==Entry::number && dialog.low<0)continue;
            if(typed[i]=='.'&&!dot){dot=true;continue;}
            if(typed[i]<'0'||typed[i]>'9')return {};
            digit=true;
            int d=typed[i]-'0';
            if(dot){unit*=.1;n+=unit*d;++places;}
            else n=n*10+d;
        }
        if(!digit||places>(entry==Entry::number?4:2))return {};
        if(typed.front()=='-')n=-n;
        if(entry!=Entry::number)return n>=.25-1e-6 && n<=3+1e-6?std::optional<double>(n):std::nullopt;
        if(n<dialog.low-1e-6||n>dialog.high+1e-6 || dialog.high<dialog.low)return {};
        if(dialog.step>0)n=dialog.low+std::round((n-dialog.low)/dialog.step)*dialog.step;
        return std::clamp(n,dialog.low,dialog.high);
    }
    void entryChar(char c){
        if(!typing())return;
        if(c=='\b'){
            if(!typed.empty())typed.pop_back();
        }else if(c=='\x7f')typed.clear();
        else{
            if(entry==Entry::hex && std::string_view("0123456789ABCDEF").find(c)==std::string_view::npos)return;
            if(entry!=Entry::eyes && entry!=Entry::hex && ((c<'0'||c>'9') && c!='.' && !(c=='-' && dialog.low<0 && entry==Entry::number)))return;
            if(overtype)typed.clear();
            if(c=='.' && typed.find('.')!=std::string::npos)return;
            if(typed.size()<(entry==Entry::hex?6u:entry==Entry::eyes?36u:11u))typed.push_back(c);
        }
        overtype=false;dirty=true;
    }
    std::string_view entryKeys()const{
        if(entry==Entry::hex)return "0123456789ABCDEF";
        if(entry==Entry::number && dialog.low<0)return "1234567890.-";
        return entry==Entry::eyes?"1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ":"1234567890.";
    }
    bool inputAction(int id){
        if(!typing())return false;
        if(id==eraseEntry){entryChar('\b');return true;}
        if(id>=keyEntry && id<keyEntry+int(entryKeys().size())){entryChar(entryKeys()[id-keyEntry]);return true;}
        if(id!=cancelEntry && id!=acceptEntry)return false;
        auto mode=entry;
        auto n=entered();
        if(id==acceptEntry && !n)return false;
        entry=Entry::none;focus=entryBack;dirty=true;
        if(id==cancelEntry)return true;
        if(mode==Entry::primary||mode==Entry::secondary)setAxis(mode==Entry::secondary,int(std::lround(*n*100)));
        else if(mode==Entry::eyes)positionChoice(int(*n));
        else value=*n;
        return true;
    }
    void paintInput(Canvas c)const{
        constexpr int x=403,w=474;
        c.panel(365,550);
        bool hexMode=entry==Entry::hex,search=entry==Entry::eyes;
        auto valid=entered();
        std::string title=search?(wingList()?"查找翅膀":"查找眼睛材质"):hexMode?"十六进制颜色":entry==Entry::primary?"阳根缩放":entry==Entry::secondary?"阴囊缩放":selected.label;
        c.header(x,134,w,title);
        c.divider(x,173,w);
        c.draw("sgTitleCenter",x,215,w,44,(hexMode?"#":"")+typed+(overtype?"":"_"));
        std::string hint=search?(wingList()?"输入拼音、首字母或列表编号":"输入材质 ID、拼音或首字母"):hexMode?"输入 6 位色值，例如 E82E66":entry==Entry::number?
            psq::paneltext::Format("{} – {}    步长 {}",panel46::number(float(dialog.low)),panel46::number(float(dialog.high)),panel46::number(float(dialog.step))):"0.25 – 3.00    ·    保留两位小数";
        if(search && valid)hint=psq::paneltext::Resolve(dialog.options[int(*valid)])+"  "+(wingList()?"#"+std::to_string(int(*valid)+1):eyeId(dialog.options[int(*valid)]));
        else if(!valid && !typed.empty())hint=search?"没有匹配项":psq::paneltext::Format("输入无效   {}",psq::paneltext::Resolve(hint));
        c.draw("centerSmall",x,265,w,37,hint);
        if(hexMode && valid)c.draw("swatch",x,305,w,10,hex(int(*valid)));
        auto keys=entryKeys();
        int cols=hexMode?4:search?9:6;
        for(int i=0;i<int(keys.size());i++)c.draw("option",x+i%cols*(w/cols),334+i/cols*47,w/cols-4,38,std::string(1,keys[i]),"",keyEntry+i,"sgAction");
        c.divider(x,525,w);
        c.draw("option",x,564,141,40,"取消","",cancelEntry,"sgAction");
        c.draw("option",x+154,564,140,40,"退格","",eraseEntry,"sgAction");
        c.draw("option",x+307,564,167,40,search?"定位":"确认","",valid?acceptEntry:-1,"confirm");
        c.draw("centerSmall",x,619,w,27,search?(wingList()?"如 HEIYU 或 HYM    回车定位":"如 AIXIN 或 TG    回车定位"):"Enter 确认    Delete 清空    Esc 取消");
    }
    static char inputChar(unsigned sc){
        if(sc>=2 && sc<=11)return "1234567890"[sc-2];
        if(sc>=16&&sc<=25)return "QWERTYUIOP"[sc-16];
        if(sc>=30&&sc<=38)return "ASDFGHJKL"[sc-30];
        if(sc>=44&&sc<=50)return "ZXCVBNM"[sc-44];
        if(sc>=71&&sc<=83)return "789-456+1230."[sc-71];
        return sc==52?'.':sc==12?'-':sc==14?'\b':sc==211?'\x7f':0;
    }
