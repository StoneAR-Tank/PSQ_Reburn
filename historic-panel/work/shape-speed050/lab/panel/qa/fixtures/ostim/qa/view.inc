struct Settings {
    using Row=transform47::Row;
    using Task=transform47::Task;
    using Op=panel46::Op;
    static constexpr int paletteFirst=211;
    static constexpr std::array palette{0x320E21,0x8F264C,0xD85079,0xFF9CB9,0xE9B69A,0xE4CFE9};
    static const char* rowKind(const Row& row,bool disabled){
        if(disabled)return "disabled";
        if(row.kind!="toggle")return "option";
        return row.toggleState.value_or(false) ? "toggleOn":"toggleOff";
    }
    using Sound=panel46::Sound;
    static constexpr int perColumn=12, perSheet=2*perColumn, transformRowsPerSheet=9;
    // The existing ten row IDs are also used by keyboard navigation. Additional
    // rows get their own range, away from paging, the sliders and the tab IDs.
    static int rowId(int index){return index<10?10+index:100+index-10;}
    static int rowIndex(int id){
        if(id>=10 && id<20)return id-10;
        return id>=100 && id<100+perSheet-10?id-100+10:-1;
    }
    enum class Screen {rows,choices,number,color,help,confirm};
    int choicePageSize() const{return tab==1?transformRowsPerSheet:perSheet;}
    Screen screen=Screen::rows,helpReturn=Screen::rows;
    int memberSlot=-1; RE::FormID memberOwner=0; bool deferDraw=false;
    int tab=1;int category{},sheet{},choicesPage{},pending{},focus{};
    double value{};bool dirty=true;
    bool writing{},closeAfterWrite{},lastDrawFailed{};
    std::string notice;Row selected{};std::vector<Row> rows;
    transform47::Dialog dialog;
    static constexpr std::array categories{"变身服装","身形与外观","能力与加成","触发与消耗","身体形态变化"};
    static int group(const std::string& k){
        if(k.starts_with("WL")||k.starts_with("TransformPart")||k=="SwitchWings"||k=="HideOriginalAccessories")return 0;
        if(k.starts_with("Aroused")||k.starts_with("AllowHenshin")||k.ends_with("Threshold")||k=="HenshinConsumeEnergy")return 3;
        if(k.starts_with("HenshinBuff")||k=="ArmorCurrent"||k=="TransformBuffMode"||k=="SuccubusArmorMagnitude"||
           k=="EnableSuccubusSpellBooster"||k=="CanWalkOnTheWater"||k=="HenshinIsCrime"||k=="HenshinFear")return 2;
        return 1;
    }
    static constexpr std::array drainSections{"吸取与成长","目标与灵魂","进食与消化","药剂合成"};
    static constexpr std::array otherSections{"界面与能量条","视觉设置","互动与飞行"};
    int sectionCount()const{return tab==1?int(categories.size()):tab==4?6:tab==2?4:3;}
    int headerGroup(const std::string& label)const{
        if(tab==2){
            if(label==transform47::translate("$PSQ_PanelAlchemy"))return 3;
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

    bool rosterDetail() const {return std::any_of(rows.begin(),rows.end(),[](const Row& r){return r.key=="ThrallSkillsBack";});}
    bool hasMember(int slot) const {return std::any_of(rows.begin(),rows.end(),[&](const Row& r){return r.slot==slot && r.owner;});}
    std::vector<const Row*> filtered() const {std::vector<const Row*> result;int section=0;
        const bool detail=tab==3 && rosterDetail();
        for(auto& r:rows){
            if(tab==4 && r.settingsCategory!=category)continue;
            if(tab==2){
                if(r.key=="Header")section=headerGroup(r.label);
                if(section!=category || (category==3 && r.key=="Header"))continue;
            }
            if(tab==3){
                if(r.key=="SuccubusCurseSpell" || r.key=="SuccubusArousalCloakSpell")continue;
                if(!detail && (r.slot!=memberSlot || r.key=="Header"))continue;
            }
            if(tab!=1 || transformRow(r))result.push_back(&r);
        }return result;}
    static constexpr int energyStyleFirst=120;
    static constexpr std::array energyStyles{"$PSQ_EnergyBarOff","$PSQ_EnergyBarClassic","$PSQ_EnergyBarAngular"};
    static bool energyButton(int id){return id>=energyStyleFirst && id<energyStyleFirst+int(energyStyles.size());}
    const Row* energyRow() const {
        if(tab!=4 || category!=0 || screen!=Screen::rows)return nullptr;
        auto items=filtered();
        for(int i=sheet*perSheet;i<int(items.size()) && i<(sheet+1)*perSheet;++i)
            if(items[i]->key=="EnergyBarDisplay")return items[i];
        return nullptr;
    }
    std::array<std::optional<std::vector<Row>>,6> pages;
    std::optional<std::vector<Row>> otherPage;
    std::optional<std::vector<Row>> memberPage;
    bool rosterSummary=false;
    static constexpr std::array sectionKeys{"Gear","Look","Buff","Triggers","Shape","Tattoo"};
    // v0.5: slider default for the menu's marker, as "|fraction"; empty when out of range.
static std::string defaultMark(double def,double lo,double hi){
    if(!(hi>lo) || !std::isfinite(def) || def<lo || def>hi)return {};
    return "|"+std::to_string((def-lo)/(hi-lo));
}
#include "TransformLayout04.inc"
#include "ScarletControls.inc"
#include "ScarletRender.inc"
#include "ScarletEntry.inc"
#include "ScarletPages.inc"
    #include "PotionView42.inc"
    int stepOnOpen=0;
    static std::string hex(int c){char b[12];snprintf(b,sizeof(b),"#%06X",c&0xffffff);return b;}
    static std::string cut(const std::string& text,int line,int length=56){
        // Split on UTF-8 codepoint boundaries for the two-line feedback area.
        size_t i=0;int n=0;size_t begin=0;
        while(i<text.size()){
            if(n==line*length)begin=i;
            if(n==(line+1)*length)break;
            unsigned char c=text[i];i+=(c<128?1:c<224?2:c<240?3:4);++n;
        }
        if(n<=line*length)return {};return text.substr(begin,i-begin);
    }
    void paint(std::vector<Op>& out,const panel46::Report* report=nullptr) const{
        if(typing()){paintInput(Canvas{out});return;}
        if(tab==1){paintTransform(out,report);return;}
        if(tab==2 && screen==Screen::rows){paintDrain(out);return;}
        auto add=[&](std::string k,int x,int y,int w,int h,std::string a,std::string b="",int id=-1){out.push_back({k,x,y,w,h,id,a,b});};
        auto btn=[&](int id,int x,int y,int w,std::string a,std::string b=""){add("option",x,y,w,34,a,b,id);};
        const panel46::Grid footer{54,1172,14,4};
        auto foot=[&](int id,int col,std::string label,std::string tag="",const char* role=""){
            btn(id,footer.x(col),568,footer.width(col),std::move(label),std::move(tag));out.back().role=role;
        };
        if(screen==Screen::rows){
            if(tab==3){paintRoster(Canvas{out});return;}
            if(tab==4){paintOther(Canvas{out});return;}
        }else if(screen==Screen::confirm){
            add("head",55,119,1172,42,"解除眷属关系");
            add("small",60,206,1120,48,psq::paneltext::Format("确定解除与「{}」的眷属关系？",selected.member));
            foot(29,2,"取消","","cancel");foot(33,3,"确认解除","","danger");
        }else if(screen==Screen::help){
            add("head",55,119,1172,42,selected.label);
            add("helpText",60,191,1150,360,notice);
            foot(29,3,"返回","‹");
        }else{
            add("head",55,119,1172,42,selected.label);
            if(screen==Screen::choices){
                if(eyeList())btn(showEntry,966,113,250,"查找材质 ID");
                int split=(std::max)(1,((std::min)(perSheet,int(dialog.options.size())-choicesPage*perSheet)+1)/2);
                const panel46::Grid choices{54,1172,22,2};
                for(int j=0;j<perSheet&&choicesPage*perSheet+j<int(dialog.options.size());++j){
                    int i=choicesPage*perSheet+j;
                    add("option",choices.x(j/split),157+j%split*34,choices.width(j/split),30,dialog.options[i],i==int(dialog.start)?"已选":"",rowId(j));
                    out.back().key="choice:"+std::to_string(i);
                    if(selected.key.starts_with("ThrallTattoo")){
                        int mark=markId(dialog.options[i]);if(mark)out.back().role="sgMark"+std::to_string(mark);
                    }
                    if(eyeList() && i!=int(dialog.start))out.back().b=eyeId(dialog.options[i]);
                }
                const panel46::Grid pager{footer.x(0),footer.x(2)-footer.x(0)-footer.gap,14,3};
                if(choicesPage)btn(24,pager.x(0),568,pager.width(0),"上一页","‹");
                if((choicesPage+1)*perSheet<int(dialog.options.size()))btn(25,pager.x(2),568,pager.width(2),"下一页","›");
                add("centerSmall",pager.x(1),572,pager.width(1),25,std::to_string(choicesPage+1)+" / "+std::to_string((dialog.options.size()+perSheet-1)/perSheet));
            }else{
                int channels=screen==Screen::color?3:1;
                btn(showEntry,750,128,255,channels==3?"输入 HEX 色值":"输入数值");
                if(channels==3)add("swatch",1050,185,138,40,hex(int(value)));
                for(int i=0;i<channels;++i){
                    int y=217+i*84;
                    double n=channels==3?(int(value)>>(16-i*8))&255:value;
                    double lo=channels==3?0:dialog.low,hi=channels==3?255:dialog.high;
                    btn(40+i*3,55,y+4,79,"−");
                    add("range",151,y,766,42,channels==3?std::array{"红","绿","蓝"}[i]:selected.label,
                        panel46::number(float(n))+"|"+std::to_string(hi>lo?(n-lo)/(hi-lo):0)+"|"+std::to_string(lo)+"|"+std::to_string(hi)+"|"+std::to_string(channels==3?1.:dialog.step>0?dialog.step:1.)+(channels==3?std::string{}:defaultMark(dialog.def,lo,hi)),41+i*3);
                    btn(42+i*3,938,y+4,79,"＋");
                }
                if(channels==3)for(int i=0;i<int(palette.size());++i)
                    add("paletteChip",151+i*58,476,48,28,hex(palette[i]),"",paletteFirst+i);
                foot(30,0,"恢复默认值");foot(31,2,"确认","","confirm");
            }
            foot(32,screen==Screen::choices?2:1,"选项说明");foot(29,3,"返回设置","‹");
        }
        if(deferDraw || (pending&&!rows.empty()))add("small",55,603,1150,24,"正在处理…");
        else if(screen!=Screen::help&&!notice.empty())add("helpText",55,600,1164,47,notice);
    }
    void positionChoice(int index){
        if(tab==1){
            choicesPage=std::clamp(index-choicePageSize()/2,0,(std::max)(0,int(dialog.options.size())-choicePageSize()));
            focus=rowId(index-choicesPage);
        }else{
            choicesPage=index/perSheet;
            focus=rowId(index%perSheet);
        }
    }

    void request(Task t,double v=0,bool confirmed=false){pending=1;writing=t==Task::commit;}
    int originatingRow=-1;bool toggleBatch=false;std::optional<double> choiceBeforeWrite;
    static const char* writeFailed(){return "写入失败";}
    bool accepts(int id) const {
        if(typing())return id>=cancelEntry&&id<keyEntry+int(entryKeys().size());
        if(scalePage() && scaleInFlight>=0 && id>=scaleID && id<scaleMinus+4 && id!=scaleGate && id!=scaleGate+1)return true;
        if(prefPage() && id>=panelMotion && id<=resetSection)return true;
        if(!pending && !deferDraw)return true;
        if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !writing && !rosterDetail())return true;
        const bool navigation=(tab==1 && id>=sideToggle && id<subsectionFirst+5) ||
            ((tab==2 || tab==4) && id>=0 && id<sectionCount());
        if(navigation && (writing || (screen==Screen::rows && (!pending || transform47::IsDrawing(pending)))))return true;
        const int row=rowIndex(id);
        if(row<0)return false;
        if(writing && screen==Screen::choices)return choiceBeforeWrite.has_value();
        if(screen!=Screen::rows || tab==3 || !toggleBatch)return false;
        const auto items=filtered();
        const auto idx=(tab==1?sheet:sheet*perSheet)+row;
        return idx>=0 && idx<int(items.size()) && items[idx]->kind=="toggle" && !(items[idx]->flags&1);
    }

};
