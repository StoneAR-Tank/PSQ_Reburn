struct Settings {
    using Row=transform47::Row;
    using Task=transform47::Task;
    using Op=panel46::Op;
    using Sound=panel46::Sound;
    static constexpr int perColumn=12, perSheet=2*perColumn;
    // The existing ten row IDs are also used by keyboard navigation. Additional
    // rows get their own range, away from paging, the sliders and the tab IDs.
    static int rowId(int index){return index<10?10+index:100+index-10;}
    static int rowIndex(int id){
        if(id>=10 && id<20)return id-10;
        return id>=100 && id<100+perSheet-10?id-100+10:-1;
    }
    enum class Screen {rows,choices,number,color,help,confirm};
    Screen screen=Screen::rows,helpReturn=Screen::rows;
    int memberSlot=-1;
    int tab=1;int category{},sheet{},choicesPage{},pending{},focus{};
    double value{};bool dirty=true;
    bool writing{},closeAfterWrite{},lastDrawFailed{};
    std::string notice;Row selected{};std::vector<Row> rows;
    transform47::Dialog dialog;
    static constexpr std::array categories{"变身服装","身形与外观","能力与加成","触发与消耗","身体形态变化"};
    static int group(const std::string& k){
        if(k.starts_with("TransformPart")||k=="SwitchWings"||k=="HideOriginalAccessories")return 0;
        if(k.starts_with("Aroused")||k.starts_with("AllowHenshin")||k.ends_with("Threshold")||k=="HenshinConsumeEnergy")return 3;
        if(k.starts_with("HenshinBuff")||k=="ArmorCurrent"||k=="TransformBuffMode"||k=="SuccubusArmorMagnitude"||
           k=="EnableSuccubusSpellBooster"||k=="CanWalkOnTheWater"||k=="HenshinIsCrime"||k=="HenshinFear")return 2;
        return 1;
    }
    static constexpr std::array drainSections{"吸取与成长","目标与灵魂","进食与消化"};
    static constexpr std::array otherSections{"界面与能量条","纹身与视觉","互动与飞行"};
    int sectionCount()const{return tab==1?int(categories.size()):3;}
    int headerGroup(const std::string& label)const{
        if(tab==2){
            if(label==transform47::translate("$PSQ_DrainSettings"))return 0;
            if(label==transform47::translate("$PSQ_NPCEnergySettings"))return 1;
            return 2;
        }
        for(auto k:{"$PSQ_DragonbornTattooSettings","$PSQ_PSQSuccubusEye","$PSQ_TattooSettings"})
            if(label==transform47::translate(k))return 1;
        for(auto k:{"$PSQ_PSQRape","$PSQ_PSQFlying","$PSQ_Lure","$PSQ_Familiar"})
            if(label==transform47::translate(k))return 2;
        return 0;
    }
    #include "OtherSettings62.inc"
    bool rosterDetail() const {return std::any_of(rows.begin(),rows.end(),[](const Row& r){return r.key=="ThrallSkillsBack";});}
    bool hasMember(int slot) const {return std::any_of(rows.begin(),rows.end(),[&](const Row& r){return r.slot==slot && r.owner;});}
    std::vector<const Row*> filtered() const {std::vector<const Row*> result;int section=0;for(auto& r:rows){
            if(tab==4 && r.settingsCategory!=category)continue;
            if(tab==2){
                if(r.key=="Header")section=headerGroup(r.label);
                if(section!=category)continue;
            }
            if(tab==3){
                if(r.key=="SuccubusCurseSpell" || r.key=="SuccubusArousalCloakSpell")continue;
                if(!rosterDetail() && (r.slot!=memberSlot || r.key=="Header"))continue;
            }
            if(tab!=1 || category==4 || group(r.key)==category)result.push_back(&r);
        }return result;}
    void request(Task t,double v=0,bool confirmed=false){pending=transform47::send(t,selected,v,tab==1 && category==4?5:tab,confirmed);writing=t==Task::commit;dirty=true;}
    void enter(int section=1){tab=section;memberSlot=-1;sheet=category=0;rows.clear();selected={};closeAfterWrite=false;screen=Screen::rows;notice.clear();focus=category;request(Task::draw);}
    void leave(){if(pending)transform47::Cancel(pending);pending=0;screen=Screen::rows;}
    bool poll(){
        if(!pending)return false;
        auto r=transform47::take(pending);if(!r)return false;
        pending=0;writing=false;dirty=true;
        if(r->task==Task::draw)lastDrawFailed=r->error;if(!r->message.empty())notice=r->message;
        if(r->error){if(r->task!=Task::draw){screen=Screen::rows;request(Task::draw);}return true;}
        if(r->task==Task::draw){rows=std::move(r->rows);if(tab==4)groupOther(rows);if(tab==3 && memberSlot>=0 && !hasMember(memberSlot))memberSlot=-1;sheet=std::clamp(sheet,0,(std::max)(0,(int(filtered().size())-1)/perSheet));}
        if(r->task==Task::info){helpReturn=screen;screen=Screen::help;focus=29;if(notice.empty())notice="此选项没有额外说明。";}
        if(r->task==Task::open){
            dialog=std::move(r->dialog);value=dialog.start;
            if(selected.kind=="menu"){
                if(dialog.options.empty()){if(notice.empty())notice="当前没有可选项目。";return true;}
                screen=Screen::choices;
                int i=std::clamp(int(value),0,int(dialog.options.size())-1);choicesPage=i/perSheet;focus=rowId(i%perSheet);
            }else{screen=selected.kind=="color"?Screen::color:Screen::number;focus=40;}
        }
        if(r->task==Task::commit){if(selected.key.starts_with("ThrallSkill")||selected.key.starts_with("ThrallRelease"))sheet=0;screen=Screen::rows;request(Task::draw);}
        return true;
    }
    static std::string hex(int c){char b[12];snprintf(b,sizeof(b),"#%06X",c&0xffffff);return b;}
    static std::string cut(const std::string& text,int line){
        // Split on UTF-8 codepoint boundaries for the two-line feedback area.
        size_t i=0;int n=0;size_t begin=0;
        while(i<text.size()){
            if(n==line*56)begin=i;
            if(n==(line+1)*56)break;
            unsigned char c=text[i];i+=(c<128?1:c<224?2:c<240?3:4);++n;
        }
        if(n<=line*56)return {};return text.substr(begin,i-begin);
    }
    void paint(std::vector<Op>& out) const{
        auto add=[&](std::string k,int x,int y,int w,int h,std::string a,std::string b="",int id=-1){out.push_back({k,x,y,w,h,id,a,b});};
        auto btn=[&](int id,int x,int y,int w,std::string a,std::string b=""){add("option",x,y,w,34,a,b,id);};
        if(screen==Screen::rows){
            if(tab==3){
                add("head",54,100,315,36,"眷属名册");
                if(!rosterDetail()){
                    btn(60,54,151,302,"契约总览",memberSlot<0?"◆":"");
                    for(int i=0;i<4;++i){
                        const auto it=std::find_if(rows.begin(),rows.end(),[i](const Row& r){return r.slot==i && r.owner;});
                        if(it!=rows.end())btn(61+i,54,200+48*i,302,it->member,i==memberSlot?"◆":"");
                    }
                }
                std::string title=rosterDetail()?"技能明细":"契约总览";
                if(!rosterDetail() && memberSlot>=0)for(const auto& r:rows)if(r.slot==memberSlot){title=r.member;break;}
                add("head",401,100,826,36,title);
                if(!pending && !lastDrawFailed && memberSlot<0 && !rosterDetail() && !hasMember(0) && !hasMember(1) && !hasMember(2) && !hasMember(3))
                    add("small",54,216,300,32,"尚未缔结眷属契约");
             }else{
                const int width=1195/sectionCount();
                for(int i=0;i<sectionCount();++i)
                    btn(i,52+i*width,109,width-15,tab==1?categories[i]:tab==2?drainSections[i]:otherSections[i],i==category?"◆":"");
            }
            auto items=filtered();
            int split=(std::max)(1,((std::min)(perSheet,int(items.size())-sheet*perSheet)+1)/2);
            for(int j=0;j<perSheet&&sheet*perSheet+j<int(items.size());++j){
                auto& r=*items[sheet*perSheet+j];int x=54+j/split*605,y=157+j%split*34;
                bool off=(r.flags&1)||r.kind=="read";
                if(tab==3){
                    const int width=392;
                    x=401+j/split*421;
                    add(off?(r.key=="Header"?"head":"row"):"option",x,y,width,30,r.label,r.value,off?-1:rowId(j));
                    continue;
                }
                if(r.key=="Header"){add("head",x,y,567,30,r.label);continue;}
                add(off?"disabled":"option",x,y,567,30,(r.slot>=0&&!r.member.empty()&&r.key!="Header"?r.member+" · ":"")+r.label,r.value.empty()&&!off?"›":r.value,off?-1:rowId(j));
            }
            if(rows.empty())add("small",58,205,1100,32,pending?"正在读取当前存档…":"");
            if(items.size()>perSheet){
                if(sheet)btn(24,55,568,152,"上一页","‹");
                if((sheet+1)*perSheet<int(items.size()))btn(25,226,568,152,"下一页","›");
                add("small",409,572,190,26,std::to_string(sheet+1)+" / "+std::to_string((items.size()+perSheet-1)/perSheet));
            }
        }else if(screen==Screen::confirm){
            add("head",55,119,1172,42,"解除眷属关系");
            add("small",60,206,1120,48,"确定解除与「"+selected.member+"」的眷属关系？");
            btn(29,530,460,236,"取消");btn(33,808,460,236,"确认解除");
        }else if(screen==Screen::help){
            add("head",55,119,1172,42,selected.label);
            for(int i=0;i<11;++i){
                auto line=cut(notice,i);if(line.empty())break;
                add("small",60,191+i*34,1150,32,line);
            }
            btn(29,990,589,238,"返回","‹");
        }else{
            add("head",55,119,1172,42,selected.label);
            if(screen==Screen::choices){
                int split=(std::max)(1,((std::min)(perSheet,int(dialog.options.size())-choicesPage*perSheet)+1)/2);
                for(int j=0;j<perSheet&&choicesPage*perSheet+j<int(dialog.options.size());++j){
                    int i=choicesPage*perSheet+j;
                    add("option",55+j/split*604,163+j%split*33,564,30,dialog.options[i],i==int(dialog.start)?"已选":"",rowId(j));
                }
                if(choicesPage)btn(24,55,568,152,"上一页","‹");
                if((choicesPage+1)*perSheet<int(dialog.options.size()))btn(25,225,568,152,"下一页","›");
                add("small",387,572,88,25,std::to_string(choicesPage+1)+" / "+std::to_string((dialog.options.size()+perSheet-1)/perSheet));
            }else{
                int channels=screen==Screen::color?3:1;
                if(channels==3)add("swatch",1050,185,138,40,hex(int(value)));
                for(int i=0;i<channels;++i){
                    int y=217+i*84;
                    double n=channels==3?(int(value)>>(16-i*8))&255:value;
                    double lo=channels==3?0:dialog.low,hi=channels==3?255:dialog.high;
                    btn(40+i*3,55,y,79,"−");
                    add("range",151,y,766,42,channels==3?std::array{"红","绿","蓝"}[i]:selected.label,
                        panel46::number(float(n))+"|"+std::to_string(hi>lo?(n-lo)/(hi-lo):0),41+i*3);
                    btn(42+i*3,938,y,79,"＋");
                }
                btn(30,55,542,222,"恢复默认值");btn(31,695,542,231,"确认");
            }
            btn(32,482,568,151,"选项说明");btn(29,990,568,238,"返回设置","‹");
        }
        if(pending&&!rows.empty())add("small",55,603,1150,24,"正在处理…");
        else if(screen!=Screen::help&&!notice.empty()){add("small",55,600,1164,24,cut(notice,0));add("small",55,626,1164,24,cut(notice,1));}
    }
    void adjust(int channel,int steps,double ratio=-1){
        if(screen==Screen::color){
            int shift=16-channel*8;if(shift<0||shift>16)return;
            int rgb=int(value),v=(rgb>>shift)&255;
            v=std::clamp(ratio>=0?int(std::round(ratio*255)):v+steps,0,255);value=(rgb&~(255<<shift))|(v<<shift);
        }else{double step=dialog.step>0?dialog.step:1,lo=dialog.low,hi=(std::max)(lo,dialog.high);
            value=std::clamp(ratio>=0?lo+std::round(ratio*(hi-lo)/step)*step:value+step*steps,lo,hi);}
        dirty=true;
    }
    Sound choose(int id,double ratio=-1){
        if(pending)return Sound::silent;
        focus=id;dirty=true;notice.clear();
        if(screen==Screen::confirm&&id==33){request(Task::commit,0,true);return Sound::accept;}
        if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !rosterDetail()){memberSlot=id-61;sheet=0;return Sound::accept;}
        if(tab!=3&&screen==Screen::rows&&id>=0&&id<sectionCount()){
            const bool reload=tab==1 && ((category==4)!=(id==4));
            category=id;sheet=0;
            if(reload){rows.clear();request(Task::draw);}
            return Sound::accept;
        }
        if(id==24||id==25){(screen==Screen::rows?sheet:choicesPage)+=id==24?-1:1;focus=screen==Screen::rows?category:10;return Sound::flip;}
        if(id==29){screen=screen==Screen::help?helpReturn:Screen::rows;focus=screen==Screen::rows?category:32;return Sound::back;}
        if(id==32){request(Task::info);return Sound::accept;}
        int index=rowIndex(id);
        if(screen==Screen::rows&&index>=0){
            auto items=filtered();int n=perSheet*sheet+index;if(n>=int(items.size()))return Sound::silent;
            selected=*items[n];if(selected.flags&1||selected.kind=="read")return Sound::silent;
            if(selected.key.starts_with("ThrallRelease")){screen=Screen::confirm;focus=29;}
            else if(selected.key=="HenshinCaution")request(Task::info);
            else request(selected.kind=="text"||selected.kind=="toggle"?Task::commit:Task::open);
        }else if(screen==Screen::choices&&index>=0){
            int i=choicesPage*perSheet+index;if(i>=int(dialog.options.size()))return Sound::silent;
            request(Task::commit,i);focus=category;
        }else if(id==30)value=dialog.def;
        else if(id==31){request(Task::commit,value);focus=category;}
        else if(id>=40&&id<=48){int part=(id-40)%3;adjust((id-40)/3,part==0?-1:part==2?1:0,part==1?ratio:-1);}
        return Sound::accept;
    }
    void help(int id){
        if(pending||screen==Screen::help)return;
        if(screen==Screen::rows){
            int index=rowIndex(id);auto items=filtered();int n=sheet*perSheet+index;
            if(index<0||n>=int(items.size()))return;
            selected=*items[n];
        }
        request(Task::info);
    }
};
