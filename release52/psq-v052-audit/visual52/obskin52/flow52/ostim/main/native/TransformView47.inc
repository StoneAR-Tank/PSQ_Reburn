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
    #include "OtherSettings62.inc"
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
    int rosterTicket{};
    void stopRoster(){
        if(rosterTicket)transform47::Cancel(std::exchange(rosterTicket,0));
    }
    // The foreground ticket owns navigation and writes. The detachable read
    // is only allowed to fill the three VM-backed fields of the same members.
    void pollRoster(){
        if(!rosterTicket)return;
        if(tab!=3 || pending || writing || !rosterSummary || rosterDetail()){
            stopRoster();return;
        }
        auto reply=transform47::take(rosterTicket);
        if(!reply && transform47::HasTicket(rosterTicket))return;
        rosterTicket=0;
        dirty=true;
        if(!reply || reply->error || !transform47::roster50::merge(rows,reply->rows)){
            notice=reply && !reply->message.empty()?reply->message:transform47::roster50::failed();
            for(auto& row:rows)if(transform47::roster50::field(row)>=0)row.value="—";
            return;
        }
        rosterSummary=false;
        memberPage=rows;
        SKSE::log::info("[PSQ-PERF] panel.roster ticket={} detailsMs={:.1f}",reply->ticket,
            std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-reply->drawRequested).count());
    }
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
    int originatingRow=-1;
    // Rows have stable keys while slot IDs depend on scrolling and filtering.
    std::vector<std::string> queuedToggles;
    bool toggleBatch=false, needsToggleRead=false;
    void showToggle(const std::string& key){
        for(auto& row:rows)if(row.key==key){
            row.toggleState=!row.toggleState.value_or(false);
            row.value=*row.toggleState?"$PSQPanel_On":"$PSQPanel_Off";
            break;
        }
        dirty=true;
    }
    void request(Task t,double v=0,bool confirmed=false){stepOnOpen=0;stopSummary();Row target=t==Task::draw?Row{}:selected;
        if(t==Task::draw && tab==3 && memberSlot>=0 && rosterSummary && !rosterDetail()){
            if(!rosterTicket){
                target.key="RosterMembers";
                rosterTicket=transform47::send(t,target,0,tab);
            }
            return;
        }
        stopRoster();
        if(t==Task::draw && tab==3)target.key="RosterOverview";
        if(t==Task::draw && tab==4 && otherPage){
            rows=*otherPage;lastDrawFailed=false;dirty=true;return;
        }
        if(t==Task::draw && tab==1){
            if(pages[category]){rows=*pages[category];lastDrawFailed=false;dirty=true;return;}
            target.key=sectionKeys[category];
        }
        pending=transform47::send(t,target,v,tab==1 && category>=4?(category==4?5:4):tab,confirmed);writing=t==Task::commit;dirty=true;}
    void enter(int section=1){tab=section;memberSlot=-1;memberOwner=0;deferDraw=true;sheet=category=0;transformPart=1;transformSection=advancedSection=inkArea=tattooSection=0;transformSide=TransformSide::part;sidebarClosed=false;sidebarStarted={};rows.clear();selected={};closeAfterWrite=false;screen=Screen::rows;notice.clear();focus=category;dirty=true;deferDraw=false;if(tab==2){potionGroup=potionChoice=0;potionAmount=1;potion42::QueueAuto();}request(Task::draw);}
    int summaryTicket{},summarySection{};
    std::array<bool,6> triedSummary{};
    void stopSummary(){
        if(summaryTicket)transform47::Cancel(summaryTicket);
        summaryTicket=0;
    }
    void updateVisibleSummaries(){
        // These three sections supply the nine labels on the visible outfit diagram.
        if(tab!=1 || pending || writing || deferDraw)return;
        if(summaryTicket){
            if(auto result=transform47::take(summaryTicket)){
                triedSummary[summarySection]=true;
                if(!result->error && !result->rows.empty()){
                    prepareTransformRows(summarySection,result->rows);
                    pages[summarySection]=std::move(result->rows);dirty=true;
                }
            }else if(transform47::HasTicket(summaryTicket))return;
            summaryTicket=0;
        }
        for(int section:{0,1,4}){
            if(pages[section] || triedSummary[section])continue;
            Row row;row.key=sectionKeys[section];
            summarySection=section;
            summaryTicket=transform47::send(Task::draw,row,0,section==4?5:1);
            if(!summaryTicket)triedSummary[section]=true;
            return;
        }
    }
    void leave(){entry=Entry::none;scaleInFlight=-1;scaleQueue={};shapeChanges.clear();scaleCanUndo=false;stopSummary();stopRoster();triedSummary={};editingProportion=-1;queuedNavigation=-1;deferDraw=false;if(pending)transform47::Cancel(pending);pending=0;rosterSummary=false;screen=Screen::rows;}
    std::optional<double> choiceBeforeWrite;
    int choiceWritten=-1,queuedChoice=-1,queuedNavigation=-1;

    void prepareTransformRows(int section,std::vector<Row>& items) {
        if(section==0)transform47::gear50::rows(items);
        if(section==4){
            for(auto& row:items)
                if(row.key=="SuccubusHeight"||row.key=="SuccubusButt")row.flags&=~1;
            const auto hips=std::find_if(items.begin(),items.end(),[](const auto& row){return row.key=="SuccubusButt";});
            const double chest=appearance22::transformBreastScale::percent.load();
            auto row=items.insert(hips,Row{"TransformChestScale04","slider","胸部缩放",
                panel46::sliderValueText("TransformChestScale04",chest),0});
            row->sliderValue=chest;
            // The shape request does not own the separate transform-equipment enable flag.
            if(auto* quest=weilong::form<RE::TESQuest>(0xd62);quest){
                transform47::snapshot50::Job j;j.quest=quest;j.q=GameplayQuest(quest);
                if(j.q){
                    const bool on=j.flag("HenshinPenis");
                    items.push_back({"HenshinPenis","toggle","启用变身扶她装备",on?"$PSQPanel_On":"$PSQPanel_Off",0});
                    items.back().toggleState=on;
                }
            }
        }
    }

    static const char* writeFailed() {
        return psq::localization::Display("无法应用设置，已恢复原值。","Could not apply the setting. The previous value was restored.",
            "設定を適用できなかったため元の値に戻しました。","無法套用設定，已還原原值。");
    }

    bool poll(){
        pollRoster();
        if(tab==1 && screen==Screen::rows && transformSide==TransformSide::tattoo && !tattooSection){
            std::string now=inkFeedback();if(now!=observedInk){observedInk=std::move(now);dirty=true;}
        }
        if(tab==2 && potionRevision!=potion42::changes.load()){
            potionRevision=potion42::changes.load();dirty=true;
        }
        if(deferDraw){deferDraw=false;request(Task::draw);return false;}
        if(!pending)return false;
        auto r=transform47::take(pending);if(!r)return false;
        pending=0;writing=false;dirty=true;
        if(finishScale(*r)||finishBody(*r))return true;
        if(r->task==Task::commit){
            if(tab==3||r->key.starts_with("Thrall")){memberPage.reset();rosterSummary=false;}
            if(tab==4)otherPage.reset();
            const bool gear=r->key.starts_with("OutfitSource")||r->key=="WingSource18"||r->key=="SwitchWings";
            if(gear){pages[0].reset();triedSummary[0]=false;if(summaryTicket&&summarySection==0)stopSummary();}
            else if(tab==1||tab==4||tab==5){stopSummary();pages={};triedSummary={};}
        }
        if(r->task==Task::commit && choiceBeforeWrite){
            dialog.start=r->error?*choiceBeforeWrite:choiceWritten;
            choiceBeforeWrite.reset();
            if(r->error && r->message.empty())r->message=writeFailed();
            if(queuedChoice>=0){
                const int next=std::exchange(queuedChoice,-1);
                if(!r->message.empty())notice=r->message;
                if(next!=int(dialog.start)){
                    acceptChoice(next);
                    return true;
                }
            }
        }
        if(r->task==Task::commit)SKSE::log::info("[PSQ-PERF] panel.write ticket={} key={} status={} requestToReplyMs={:.1f}",r->ticket,r->key,r->error?"error":"ack",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-r->drawRequested).count());
        if(tab==2 && r->task==Task::commit && !r->error){
            if(r->key=="AutoExtractSemenPotionThreshold")potion42::QueueAuto();
            if(r->key=="AlchemyClaim" || r->key=="AlchemyCraft")++potionReceipt;
        }
        if(r->task==Task::draw)lastDrawFailed=r->error;if(!r->message.empty())notice=r->message;
        if(r->task==Task::commit && toggleBatch){
            if(r->error || !r->toggleValue.has_value()){
                needsToggleRead=true;
                if(r->error){showToggle(r->key);if(notice.empty())notice=writeFailed();}
            }
            else if(std::find(queuedToggles.begin(),queuedToggles.end(),r->key)==queuedToggles.end()){
                for(auto& row:rows)if(row.key==r->key){
                    row.toggleState=r->toggleValue;
                    row.value=*r->toggleValue?"$PSQPanel_On":"$PSQPanel_Off";break;
                }
            }
            while(!queuedToggles.empty()){
                const auto key=queuedToggles.front();queuedToggles.erase(queuedToggles.begin());
                auto next=std::find_if(rows.begin(),rows.end(),[&](const Row& row){return row.key==key && row.kind=="toggle" && !(row.flags&1);});
                if(next!=rows.end()){selected=*next;request(Task::commit);return true;}
            }
            toggleBatch=false;
            if(needsToggleRead){needsToggleRead=false;pages={};request(Task::draw);}
            else if(tab==1)pages[category]=rows;
            return true;
        }
        if(r->error && r->task==Task::commit && r->key.starts_with("OutfitSource")){screen=Screen::rows;return true;}
        if(r->error){if(r->task==Task::commit)pages={};if(r->task!=Task::draw){screen=Screen::rows;request(Task::draw);}return true;}
        if(r->task==Task::draw && r->key=="WingRow"){
            if(tab==1 && category==0 && r->rows.size()==1){
                for(auto& row:rows)if(row.key=="SwitchWings"){row.value=r->rows[0].value;break;}
                pages[0]=rows;
            }
            return true;
        }
        if(r->task==Task::draw){
            if(r->rows.empty()){
                lastDrawFailed=true;
                SKSE::log::warn("PSQ panel empty page tab={} key={}",tab,r->key);
                return true;
            }
            if(tab==3){
                auto detail=std::find_if(r->rows.begin(),r->rows.end(),[](const Row& row){return row.key=="ThrallSkillsBack";});
                if(detail!=r->rows.end() && (memberSlot<0 || detail->slot!=memberSlot || !memberOwner || detail->owner!=memberOwner)){
                    if(memberSlot>=0 && rosterSummary)request(Task::draw);
                    return true;
                }
                if(detail==r->rows.end() && memberSlot>=0 && std::none_of(r->rows.begin(),r->rows.end(),[&](const Row& row){return row.slot==memberSlot && row.owner==memberOwner;})){memberSlot=-1;memberOwner=0;}
                rosterSummary=r->summaryOnly;
                if(!rosterSummary && detail==r->rows.end())memberPage=r->rows;
            }
            rows=std::move(r->rows);
            if(tab==1)prepareTransformRows(category,rows);
            if(tab==1)pages[category]=rows;
            if(tab==4){groupOther(rows);otherPage=rows;}
            if(tab==3 && !rosterDetail()){
                if(memberSlot>=0 && !hasMember(memberSlot)){memberSlot=-1;memberOwner=0;}
                if(rosterSummary && memberPage){
                    if(transform47::roster50::merge(rows,*memberPage))rosterSummary=false;
                    else memberPage.reset();
                }
                if(memberSlot<0)for(const auto& row:rows)if(row.slot>=0 && row.slot<4 && row.owner){
                    memberSlot=row.slot;memberOwner=row.owner;focus=61+memberSlot;break;
                }
                if(rosterSummary && memberSlot>=0)request(Task::draw);
            }
            sheet=std::clamp(sheet,0,(std::max)(0,tab==1?int(filtered().size())-transformRowsPerSheet:(int(filtered().size())-1)/perSheet));}
        if(r->task==Task::info){helpReturn=screen;screen=Screen::help;focus=29;if(notice.empty())notice="此选项没有额外说明。";}
        if(r->task==Task::open){
            const int advance=std::exchange(stepOnOpen,0);
            dialog=std::move(r->dialog);value=dialog.start;
            if(!std::isfinite(value) || !std::isfinite(dialog.low) || !std::isfinite(dialog.high) ||
               !std::isfinite(dialog.step) || !std::isfinite(dialog.def) || dialog.high<dialog.low){
                notice=writeFailed();screen=Screen::rows;return true;
            }
            if(selected.kind=="color"){
                value=dialog.start=std::clamp(value,0.,16777215.);
                dialog.def=std::clamp(dialog.def,0.,16777215.);
            }else if(selected.kind=="slider"){
                value=dialog.start=std::clamp(value,dialog.low,dialog.high);
                dialog.def=std::clamp(dialog.def,dialog.low,dialog.high);
            }
            if(selected.key=="BodySelection" && dialog.options.size()<=3){
                if(!dialog.options.empty() || notice.empty())notice=transform47::BodyReadMessage(3);
                helpReturn=Screen::rows;screen=Screen::help;focus=29;return true;
            }
            if(tab==1){
                transform47::gear50::mergeMain(selected,dialog);
                value=dialog.start;
            }
            if(!dialog.options.empty() || selected.kind=="menu" || selected.key=="SuccubusTattooSelection"){
                if(dialog.options.empty()){if(notice.empty())notice="当前没有可选项目。";return true;}
                selected.kind="menu"; // The choice callback accepts the original integer index.
                screen=Screen::choices;
                int i=std::clamp(int(value),0,int(dialog.options.size())-1);
                positionChoice(i);
                if(advance && !selected.key.starts_with("SG:x") && selected.key!="BodySelection"){
                    const int count=int(dialog.options.size());
                    const int start=int(value);
                    if(count>1 || start<0)acceptChoice(start>=0 && start<count?(start+advance+count)%count:advance<0?count-1:0);
                    else{screen=Screen::rows;focus=originatingRow;}
                }
            }else if(selected.kind=="color" || selected.kind=="slider"){
                screen=selected.kind=="color"?Screen::color:Screen::number;focus=40;
            }else if(notice.empty())notice="当前没有可选项目。";
        }
        if(r->task==Task::commit){
            if(tab==1 && category==0 && selected.key=="SwitchWings"){
                auto wing=selected;wing.key="WingRow";pages[0].reset();screen=Screen::rows;
                pending=transform47::send(Task::draw,wing,0,1);return true;
            }
            if(tab==1 && category==0 && selected.key.size()==14 && selected.key.starts_with("TransformPart") && selected.key.back()>='0' && selected.key.back()<='4'){
                auto* d=RE::TESDataHandler::GetSingleton();
                auto* q=weilong::form<RE::TESQuest>(0xd62);
                transform47::snapshot50::Job j;j.quest=q;if(q)j.q=GameplayQuest(q);
                if(d && j.q){
                    auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
                    int part=selected.key.back()-'0';
                    auto name=transform47::transform51::outfit(j,*d,sources,part);
                    for(auto& row:rows){
                        if(row.key=="TransformPart"+std::to_string(part))row.value=transform47::translate(name.c_str());
                    }
                    for(auto& row:rows)if(row.key=="TransformPart3")row.member.clear();
                    transform47::gear50::rows(rows);
                    pages[0]=rows;screen=Screen::rows;if(originatingRow>=0)focus=originatingRow;return true;
                }
            }
            if(selected.key.starts_with("ThrallSkill")||selected.key.starts_with("ThrallRelease"))sheet=0;screen=Screen::rows;request(Task::draw);}
        return true;
    }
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
    // v0.5: wheel on the paged lists (tabs 2-4): one page per step, same bounds as the page buttons.
    bool flipPage(int step){
        if(tab==1 || pending || (screen!=Screen::rows && screen!=Screen::choices))return false;
        const bool choices=screen==Screen::choices;
        const int total=choices?int(dialog.options.size()):int(filtered().size());
        int& page=choices?choicesPage:sheet;
        const int next=std::clamp(page+step,0,(std::max)(0,(total-1)/perSheet));
        if(next==page)return false;
        page=next;dirty=true;
        return true;
    }
    void resetDial(int channel){
        if(!std::isfinite(dialog.def) || channel<0 || channel>2)return;
        if(screen==Screen::color){
            int rgb=int(std::clamp(dialog.def,0.,16777215.));
            adjust(channel,0,((rgb>>(16-8*channel))&255)/255.);
        }else if(screen==Screen::number && channel==0){
            value=std::clamp(dialog.def,dialog.low,(std::max)(dialog.low,dialog.high));dirty=true;
        }
    }
    void adjust(int channel,int steps,double ratio=-1){
        if(!std::isfinite(ratio) || !std::isfinite(value) || channel<0 || channel>2)return;
        ratio=(std::min)(ratio,1.);
        if(screen==Screen::color){
            int shift=16-channel*8;if(shift<0||shift>16)return;
            int rgb=int(value),v=(rgb>>shift)&255;
            v=std::clamp(ratio>=0?int(std::round(ratio*255)):v+steps,0,255);value=(rgb&~(255<<shift))|(v<<shift);
        }else if(screen==Screen::number && channel==0){double step=dialog.step>0?dialog.step:1,lo=dialog.low,hi=(std::max)(lo,dialog.high);
            value=std::clamp(ratio>=0?lo+std::round(ratio*(hi-lo)/step)*step:value+step*steps,lo,hi);}
        dirty=true;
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
    void acceptChoice(int i){
        if(i<0 || i>=int(dialog.options.size()))return;
        choiceBeforeWrite=dialog.start;
        choiceWritten=i;
        dialog.start=i;
        if(i<int(dialog.sources.size()) && selected.key=="SwitchWings"){
            auto command=selected;command.key="WingSource18";command.owner=dialog.outfitRace;
            pending=transform47::send(Task::commit,command,dialog.sources[i],tab);
            writing=dirty=true;
        }else if(i<int(dialog.sources.size()) && selected.key.starts_with("SG:")){
            auto command=selected;command.key="OutfitSource"+std::to_string(selected.slot);command.owner=dialog.outfitRace;
            pending=transform47::send(Task::commit,command,dialog.sources[i],tab);
            writing=dirty=true;
        }else if(i<int(dialog.sources.size()) && dialog.sources[i]>=0 && selected.key.starts_with("TransformPart")){
            auto command=selected;
            command.key="OutfitSource"+selected.key.substr(13);
            command.owner=dialog.outfitRace;
            pending=transform47::send(Task::commit,command,dialog.sources[i],tab);
            writing=dirty=true;
        }else{
            request(Task::commit,i);
        }
        positionChoice(i);
    }
    bool accepts(int id) const {
        if(typing())return id>=cancelEntry&&id<keyEntry+int(entryKeys().size());
        if(tab==1 && screen==Screen::rows && bodyProportionPage() && writingShape() && panel46::bodyAxis(id)>=0)return true;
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
    Sound choose(int id,double ratio=-1,int step=0){
        if(!accepts(id))return Sound::silent;
        if(typing())return inputAction(id)?Sound::accept:Sound::silent;
        if(id==changeHorn && tab==1 && !pending && screen==Screen::rows)id=subsectionFirst;
        if(id==showEntry || id==firstScaleText || id==firstScaleText+1)
            return startEntry(id)?Sound::accept:Sound::silent;
        if(tab==3 && id==rosterRefresh && !pending){
            memberSlot=-1;memberOwner=0;memberPage.reset();notice.clear();rows.clear();request(Task::draw);return Sound::accept;
        }
        if((id==toneHigh || id==toneLow) && !pending && canSaveTone()){
            selected={id==toneHigh?"Ink:captureHigh":"Ink:captureLow","text","","",0,inkArea,0,{},tattooSection};
            request(Task::commit);
            return Sound::accept;
        }
        if(!pending && id==undoID)if(auto* r=gearUndo()){
            selected=*r;selected.key="OutfitSource"+std::to_string(r->slot);
            selected.kind="menu";selected.flags=0;
            request(Task::commit,scarlet::undoBase+r->slot);return Sound::accept;
        }
        if(!pending && tab==1 && screen==Screen::rows && transformSide==TransformSide::tattoo && (id==undoID||id==resetSection)){
            if(id==undoID?!inkUndo():!inkReset())return Sound::silent;
            selected={id==undoID?"Ink:undo":"Ink:reset","text","","",0,inkArea,0,{},tattooSection};
            request(Task::commit);return Sound::accept;
        }
        if(id==helpGlobal && screen==Screen::rows && !pending){describeSheet();return Sound::accept;}
        if(scalePage() && ((id>=scaleID && id<scaleMinus+4)||id==undoID||id==resetSection))
            return scaleAction(id,ratio)?Sound::accept:Sound::silent;
        if(prefPage() && id>=panelMotion && id<=resetSection)
            return editPref(id,ratio,step)?Sound::accept:Sound::silent;
        if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !rosterDetail() && !writing){
            auto slot=id-61;auto it=std::find_if(rows.begin(),rows.end(),[&](const Row& row){return row.slot==slot&&row.owner;});
            if(slot>=0 && it==rows.end())return Sound::silent;
            if(pending && !transform47::IsDrawing(pending)){transform47::Cancel(pending);pending=0;}
            memberSlot=slot;memberOwner=slot>=0?it->owner:0;selected={};sheet=0;focus=id;notice.clear();dirty=true;
            if(slot>=0 && rosterSummary && !pending)request(Task::draw);
            return Sound::accept;
        }
        if(tab==1&&screen==Screen::rows&&(!pending||transform47::IsDrawing(pending))){
            if(transformSide==TransformSide::bonus&&id==subsectionFirst)id=sideAdvanced,advancedSection=0;
            if(changeTransformSection(id,step))return Sound::accept;
        }
        if((tab==2 || tab==4) && screen==Screen::rows && id>=0 && id<sectionCount() &&
           (!pending || transform47::IsDrawing(pending))){
            category=id;sheet=0;focus=id;dirty=true;notice.clear();return Sound::accept;
        }
        if(screen==Screen::rows && rowIndex(id)>=0 && (!pending||toggleBatch)){
            auto items=filtered();int n=(tab==1?sheet:sheet*perSheet)+rowIndex(id);
            if(n<int(items.size()) && items[n]->kind=="toggle" && !items[n]->key.starts_with("Ink:") && !(items[n]->flags&1) && tab!=3){
                auto row=*items[n];
                if(pending)queuedToggles.push_back(row.key);
                else {selected=row;toggleBatch=true;request(Task::commit);}
                showToggle(row.key);
                return Sound::accept;
            }
        }
        if(writing && screen==Screen::choices && rowIndex(id)>=0 && choiceBeforeWrite){
            const int index=(tab==1?choicesPage:choicesPage*perSheet)+rowIndex(id);
            if(index<int(dialog.options.size())){
                queuedChoice=index;
                dialog.start=index;
                dirty=true;
                return Sound::accept;
            }
        }
        if(writing && ((tab==1 && id>=sideToggle && id<subsectionFirst+5) ||
                       ((tab==2 || tab==4) && id>=0 && id<sectionCount()))){
            queuedNavigation=id;
            return Sound::focus;
        }
        if((pending && !(writingShape() && panel46::bodyAxis(id)>=0))||deferDraw)return Sound::silent;
        focus=id;dirty=true;notice.clear();
        if(auto potion=choosePotion(id))return *potion;
        if(tab==1 && screen==Screen::rows && bodyProportionPage()){
            for(const auto& slider:panel46::bodyProportionSliders){
                if(id!=slider.id)continue;
                if(ratio>=0.){
                    editingProportion=-1;
                    return commitBodyProportion(slider,ratio)?Sound::accept:Sound::silent;
                }
                const auto row=std::find_if(rows.begin(),rows.end(),[&](const Row& r){return r.key==slider.key;});
                if(row==rows.end() || (row->flags&1) || !row->sliderValue ||
                   !std::isfinite(*row->sliderValue))return Sound::silent;
                editingProportion=id;
                editedProportion=std::clamp(*row->sliderValue,slider.low,slider.high);
                return Sound::accept;
            }
        }
        if(energyButton(id)){
            const auto* row=energyRow();
            if(!row || (row->flags&1) || row->kind=="read")return Sound::silent;
            const int choice=id-energyStyleFirst;
            if(row->value==transform47::translate(energyStyles[choice]))return Sound::silent;
            selected=*row;
            selected.kind="menu";
            request(Task::commit,choice);
            return Sound::accept;
        }
        if(screen==Screen::color && id>=paletteFirst && id<paletteFirst+int(palette.size())){
            value=palette[id-paletteFirst];return Sound::accept;
        }
        if(screen==Screen::confirm&&id==33){request(Task::commit,0,true);return Sound::accept;}

        if(tab!=3&&screen==Screen::rows&&id>=0&&id<sectionCount()){
            const bool reload=tab==1 && category!=id;
            category=id;sheet=0;
            if(reload){rows.clear();request(Task::draw);}
            return Sound::accept;
        }
        if(id==24||id==25){(screen==Screen::rows?sheet:choicesPage)+=id==24?-1:1;focus=screen==Screen::rows?category:10;return Sound::flip;}
        if(id==29){notice.clear();screen=screen==Screen::help?helpReturn:Screen::rows;focus=screen==Screen::rows?category:32;return Sound::back;}
        if(id==32){request(Task::info);return Sound::accept;}
        int index=rowIndex(id);
        if(screen==Screen::rows&&index>=0){
            auto items=filtered();int n=(tab==1?sheet:sheet*perSheet)+index;if(n>=int(items.size()))return Sound::silent;
            originatingRow=id;selected=*items[n];if(selected.flags&1||selected.kind=="read")return Sound::silent;
            if(selected.key=="Ink:all")selected.slot=inkArea;
            if(tab==3 && selected.key.starts_with("ThrallSkillDetails")){
                stopRoster();
                pending=transform47::send(Task::draw,selected,0,tab);return Sound::accept;
            }
            if(tab==3 && selected.key=="ThrallSkillsBack"){
                // Revalidate the alias and fresh actor pools before making any
                // operation clickable. A cache may only supply the captions.
                sheet=0;focus=memberSlot+61;selected={};request(Task::draw);
                return Sound::back;
            }
            if(selected.key.starts_with("ThrallRelease")){screen=Screen::confirm;focus=29;}
            else if(selected.key=="HenshinCaution")request(Task::info);
            else{
                request(selected.kind=="text"||selected.kind=="toggle"?Task::commit:Task::open);
                if(selected.kind=="menu")stepOnOpen=std::clamp(step,-1,1);
            }
        }else if(screen==Screen::choices&&index>=0){
            int i=(tab==1?choicesPage:choicesPage*perSheet)+index;if(i>=int(dialog.options.size()))return Sound::silent;
            acceptChoice(i);
        }else if(id==30)value=dialog.def;
        else if(id==31){request(Task::commit,value);focus=category;}
        else if(id>=40&&id<=48){int part=(id-40)%3;adjust((id-40)/3,part==0?-1:part==2?1:0,part==1?ratio:-1);}
        return Sound::accept;
    }
    void help(int id){
        if(pending||screen==Screen::help)return;
        if(energyButton(id)){
            if(auto* r=energyRow()){selected=*r;request(Task::info);}
            return;
        }
        if(screen==Screen::rows){
            int index=rowIndex(id);auto items=filtered();int n=(tab==1?sheet:sheet*perSheet)+index;
            if(index<0||n>=int(items.size()))return;
            selected=*items[n];
        }
        request(Task::info);
    }
};
