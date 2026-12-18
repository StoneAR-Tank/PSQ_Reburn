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
    int sectionCount()const{return tab==1?int(categories.size()):tab==2||tab==4?4:3;}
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
    static constexpr std::array sectionKeys{"Gear","Look","Buff","Triggers","Shape","Tattoo"};
    #include "TransformLayout04.inc"
    #include "PotionView42.inc"
    int originatingRow=-1;int wlPart=-1,wlEntry=-1;bool wlPicker=false;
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
    void request(Task t,double v=0,bool confirmed=false){stopSummary();Row target=t==Task::draw?Row{}:selected;
        if(t==Task::draw && tab==3)
            target.key=memberSlot>=0?"RosterMembers":"RosterOverview";
        if(t==Task::draw && tab==4 && otherPage){
            rows=*otherPage;lastDrawFailed=false;dirty=true;return;
        }
        if(t==Task::draw && tab==1){
            if(pages[category]){rows=*pages[category];lastDrawFailed=false;dirty=true;return;}
            target.key=sectionKeys[category];
        }
        pending=transform47::send(t,target,v,tab==1 && category>=4?(category==4?5:4):tab,confirmed);writing=t==Task::commit;dirty=true;}
    void enter(int section=1){tab=section;memberSlot=-1;memberOwner=0;deferDraw=true;sheet=category=0;transformPart=1;transformSection=advancedSection=0;transformSide=TransformSide::part;sidebarClosed=false;sidebarStarted={};rows.clear();selected={};closeAfterWrite=false;screen=Screen::rows;notice.clear();focus=category;dirty=true;deferDraw=false;if(tab==2){potionGroup=potionChoice=0;potionAmount=1;potion42::QueueAuto();}request(Task::draw);}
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
    void leave(){stopSummary();triedSummary={};editingProportion=-1;queuedNavigation=-1;deferDraw=false;if(pending)transform47::Cancel(pending);pending=0;memberPage.reset();rosterSummary=false;screen=Screen::rows;}
    std::optional<double> choiceBeforeWrite;
    int choiceWritten=-1,queuedChoice=-1,queuedNavigation=-1;

    void prepareTransformRows(int section,std::vector<Row>& items) {
        if(section==5){
            auto* player=RE::PlayerCharacter::GetSingleton();
            if(player && IsUBEActor(nullptr,player)==1){
                auto* base=player->GetActorBase();
                const bool male=base && static_cast<int>(base->GetSex())==0;
                for(auto& row:items){
                    if(row.key!="HenshinTattoo" && !(male && row.key=="DragonbornSuccubusTattoo"))continue;
                    row.flags|=1;
                    row.toggleState.reset();
                    row.value=psq::paneltext::Resolve(male?"$PSQPanel_UBEInkUnavailable":"$PSQPanel_UBEUseSelectedInk");
                }
            }
            const bool on=tattooVisibility42::transformOnly.load();
            items.insert(items.begin(),Row{"TattooTransformOnly","toggle",transform47::translate("$PSQ_TattooTransformOnly"),
                on?"$PSQPanel_On":"$PSQPanel_Off",!external33::HasNiOverride(nullptr)})->toggleState=on;
        }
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
        if(tab==2 && potionRevision!=potion42::changes.load()){
            potionRevision=potion42::changes.load();dirty=true;
        }
        if(deferDraw){deferDraw=false;request(Task::draw);return false;}
        if(!pending)return false;
        auto r=transform47::take(pending);if(!r)return false;
        pending=0;writing=false;dirty=true;
        if(r->task==Task::commit){otherPage.reset();memberPage.reset();pages={};triedSummary={};}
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
            wlPicker=false;
        }
        if(r->task==Task::commit)SKSE::log::info("[PSQ-PERF] panel.write ticket={} key={} status={} requestToReplyMs={:.1f}",r->ticket,r->key,r->error?"error":"ack",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-r->drawRequested).count());
        if(tab==2 && r->task==Task::commit && r->key=="AutoExtractSemenPotionThreshold")potion42::QueueAuto();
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
        if(r->error && r->task==Task::commit && (r->key=="WLCrown" || r->key.starts_with("WLBundle") || r->key.starts_with("OutfitSource"))){screen=Screen::rows;return true;}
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
                if(detail!=r->rows.end() && (memberSlot<0 || detail->slot!=memberSlot || !memberOwner || detail->owner!=memberOwner))return true;
                if(detail==r->rows.end() && memberSlot>=0 && std::none_of(r->rows.begin(),r->rows.end(),[&](const Row& row){return row.slot==memberSlot && row.owner==memberOwner;})){memberSlot=-1;memberOwner=0;}
                rosterSummary=r->summaryOnly;
                if(!rosterSummary && detail==r->rows.end())memberPage=r->rows;
            }
            rows=std::move(r->rows);
            if(tab==1)prepareTransformRows(category,rows);
            if(tab==1)pages[category]=rows;if(tab==4){groupOther(rows);otherPage=rows;}if(tab==3 && memberSlot>=0 && !hasMember(memberSlot))memberSlot=-1;sheet=std::clamp(sheet,0,(std::max)(0,tab==1?int(filtered().size())-transformRowsPerSheet:(int(filtered().size())-1)/perSheet));}
        if(r->task==Task::info){helpReturn=screen;screen=Screen::help;focus=29;if(notice.empty())notice="此选项没有额外说明。";}
        if(r->task==Task::open){
            dialog=std::move(r->dialog);value=dialog.start;
            if(selected.key=="BodySelection" && dialog.options.size()<=3){
                if(!dialog.options.empty() || notice.empty())notice=transform47::BodyReadMessage(3);
                helpReturn=Screen::rows;screen=Screen::help;focus=29;return true;
            }
            wlPart=wlEntry=-1;wlPicker=false;
            if(tab==1 && weilong::ready() && IsUBEActor(nullptr,RE::PlayerCharacter::GetSingleton())==0)
                for(int p=0;p<5;++p)if(selected.key=="TransformPart"+std::to_string(p)){
                    wlPart=p;wlEntry=int(dialog.options.size());dialog.options.push_back("為龍之奥秘石 · 选择搭配");break;
                }
            if(!dialog.options.empty() || selected.kind=="menu" || selected.key=="SuccubusTattooSelection"){
                if(dialog.options.empty()){if(notice.empty())notice="当前没有可选项目。";return true;}
                selected.kind="menu"; // The choice callback accepts the original integer index.
                screen=Screen::choices;
                int i=std::clamp(int(value),0,int(dialog.options.size())-1);positionChoice(i);
            }else if(selected.kind=="color" || selected.kind=="slider"){
                screen=selected.kind=="color"?Screen::color:Screen::number;focus=40;
            }else if(notice.empty())notice="当前没有可选项目。";
        }
        if(r->task==Task::commit){
            if(tab==1 && category==0 && selected.key=="SwitchWings"){
                auto wing=selected;wing.key="WingRow";pages[0].reset();screen=Screen::rows;
                pending=transform47::send(Task::draw,wing,0,1);return true;
            }
            if(tab==1 && category==0 && (selected.key=="WLCrown" || (selected.key.size()==14 && selected.key.starts_with("TransformPart") && selected.key.back()>='0' && selected.key.back()<='4'))){
                auto* d=RE::TESDataHandler::GetSingleton();
                auto* q=weilong::form<RE::TESQuest>(0xd62);
                transform47::snapshot50::Job j;j.quest=q;if(q)j.q=GameplayQuest(q);
                if(d && j.q){
                    auto sources=outfitPlanner28::ArrayField(j.q,"TransformPartSources");
                    int part=selected.key=="WLCrown"?3:selected.key.back()-'0';
                    auto name=transform47::transform51::outfit(j,*d,sources,part);
                    for(auto& row:rows){
                        if(row.key=="TransformPart"+std::to_string(part))row.value=transform47::translate(name.c_str());
                        if(row.key=="WLCrown"){int c=weilong::crownChoice();if(!c)c=menu40::SavedLegacyCrown(j);row.value=c?transform47::wlBundles[3][weilong::crownBundles[c-1]].name:transform47::translate("$PSQ_PartSwitchOff");}
                    }
                    pages[0]=rows;screen=Screen::rows;if(originatingRow>=0)focus=originatingRow;return true;
                }
            }
            pages={};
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
        if(tab==1){paintTransform(out,report);return;}
        if(tab==2 && screen==Screen::rows){paintDrain(out);return;}
        auto add=[&](std::string k,int x,int y,int w,int h,std::string a,std::string b="",int id=-1){out.push_back({k,x,y,w,h,id,a,b});};
        auto btn=[&](int id,int x,int y,int w,std::string a,std::string b=""){add("option",x,y,w,34,a,b,id);};
        const panel46::Grid footer{54,1172,14,4};
        auto foot=[&](int id,int col,std::string label,std::string tag="",const char* role=""){
            btn(id,footer.x(col),568,footer.width(col),std::move(label),std::move(tag));out.back().role=role;
        };
        if(screen==Screen::rows){
            if(tab==3){
                add("head",54,100,315,36,"眷属名册");
                if(!rosterDetail()){
                    btn(60,54,151,302,"契约总览","");if(memberSlot<0)out.back().role="selected";
                    for(int i=0;i<4;++i){
                        const auto it=std::find_if(rows.begin(),rows.end(),[i](const Row& r){return r.slot==i && r.owner;});
                        if(it!=rows.end()){
                            btn(61+i,54,200+48*i,302,it->member,"");
                            if(i==memberSlot)out.back().role="selected";
                        }
                    }
                }
                std::string title=rosterDetail()?"技能明细":"契约总览";
                if(!rosterDetail() && memberSlot>=0)for(const auto& r:rows)if(r.slot==memberSlot){title=r.member;break;}
                add("head",401,100,826,36,title);
                if(!pending && !deferDraw && !lastDrawFailed && memberSlot<0 && !rosterDetail() && !hasMember(0) && !hasMember(1) && !hasMember(2) && !hasMember(3))
                    add("small",54,216,300,32,"尚未缔结眷属契约");
             }else{
                const auto grid=panel46::Grid{54,1172,12,sectionCount()};
                for(int i=0;i<sectionCount();++i){
                    btn(i,grid.x(i),109,grid.width(i),tab==1?categories[i]:tab==2?drainSections[i]:i==3?panelKeys::title():i==1?psq::localization::Display("视觉设置","Vision","視覚設定","視覺設定"):otherSections[i],"");
                    if(i==category)out.back().role="selected";
                }
            }
            if(tab==4&&category==3){
                add("head",54,163,1150,36,panelKeys::title());
                for(int i=0;i<panelKeys::count;++i)btn(130+i,54,219+60*i,570,panelKeys::label(i),panelKeys::name(i));
                add("small",54,219+60*panelKeys::count+17,1160,38,notice.empty()?psq::localization::Display("选择一项后按下键盘按键。Delete 解除绑定，Esc 取消。","Select a power and press a key. Delete clears it. Esc cancels.","項目を選んでキーを押します。Delete で解除、Esc でキャンセル。","選擇一項後按下鍵盤按鍵。Delete 解除綁定，Esc 取消。"):notice);
                return;
            }
            auto items=filtered();
            int split=(std::max)(1,((std::min)(perSheet,int(items.size())-sheet*perSheet)+1)/2);
            int secondColumn = split;
            if(tab==2 && category==2 && sheet==0 && items.size()<=perSheet){
                for(int i=1;i<int(items.size());++i)if(items[i]->key=="Header"){secondColumn=i;break;}
            }
            const bool sharedHeader=tab==2 && sheet==0 && items.size()<=perSheet && !items.empty()
                && items.front()->key=="Header" && std::none_of(items.begin()+1,items.end(),[](auto row){return row->key=="Header";});
            if(sharedHeader)secondColumn=1+int(items.size())/2;
            const auto columns=panel46::Grid{54,1172,22,2};
            for(int j=0;j<perSheet&&sheet*perSheet+j<int(items.size());++j){
                auto& r=*items[sheet*perSheet+j];const bool right=j>=secondColumn;int x=columns.x(right?1:0),y=157+(right?j-secondColumn:j)*34;
                if(sharedHeader && right)y+=34;
                bool off=(r.flags&1)||r.kind=="read";
                if(tab==3){
                    const int width=392;
                    x=401+j/split*421;
                    add(off?(r.key=="Header"?"head":"row"):"option",x,y,width,30,r.label,r.value,off?-1:rowId(j));
                    continue;
                }
                if(tab==4 && r.key=="EnergyBarDisplay"){
                    add("small",x,y,175,30,r.label);
                    constexpr std::array widths{85,147,145};
                    int left=x+177;
                    for(int i=0;i<int(energyStyles.size());++i){
                        const auto label=transform47::translate(energyStyles[i]);
                        add(off?"disabled":"option",left,y,widths[i],30,label,"",off?-1:energyStyleFirst+i);
                        if(r.value==label)out.back().role="selected";
                        left+=widths[i]+4;
                    }
                    continue;
                }
                if(r.key=="Header"){add("head",x,y,columns.width(right?1:0),30,r.label);continue;}
                add(rowKind(r,off),x,y,columns.width(right?1:0),30,(r.slot>=0&&!r.member.empty()&&r.key!="Header"?r.member+" · ":"")+r.label,r.value.empty()&&!off?"›":r.value,off?-1:rowId(j));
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
            foot(29,2,"取消","","cancel");foot(33,3,"确认解除","","danger");
        }else if(screen==Screen::help){
            add("head",55,119,1172,42,selected.label);
            add("helpText",60,191,1150,360,notice);
            foot(29,3,"返回","‹");
        }else{
            add("head",55,119,1172,42,selected.label);
            if(screen==Screen::choices){
                int split=(std::max)(1,((std::min)(perSheet,int(dialog.options.size())-choicesPage*perSheet)+1)/2);
                const panel46::Grid choices{54,1172,22,2};
                for(int j=0;j<perSheet&&choicesPage*perSheet+j<int(dialog.options.size());++j){
                    int i=choicesPage*perSheet+j;
                    add("option",choices.x(j/split),157+j%split*34,choices.width(j/split),30,dialog.options[i],i==int(dialog.start)?"已选":"",rowId(j));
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
                    btn(40+i*3,55,y+4,79,"−");
                    add("range",151,y,766,42,channels==3?std::array{"红","绿","蓝"}[i]:selected.label,
                        panel46::number(float(n))+"|"+std::to_string(hi>lo?(n-lo)/(hi-lo):0)+"|"+std::to_string(lo)+"|"+std::to_string(hi)+"|"+std::to_string(channels==3?1.:dialog.step>0?dialog.step:1.),41+i*3);
                    btn(42+i*3,938,y+4,79,"＋");
                }
                if(channels==3)for(int i=0;i<int(palette.size());++i)
                    add("paletteChip",151+i*58,476,48,28,hex(palette[i]),"",paletteFirst+i);
                foot(30,0,"恢复默认值");foot(31,2,"确认","","confirm");
            }
            foot(32,1,"选项说明");foot(29,3,"返回设置","‹");
        }
        if(deferDraw || (pending&&!rows.empty()))add("small",55,603,1150,24,"正在处理…");
        else if(screen!=Screen::help&&!notice.empty())add("helpText",55,600,1164,47,notice);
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
        if(wlPart>=0 && !wlPicker && i==wlEntry){
            dialog.options.clear();
            for(int bundle=0;bundle<int(transform47::wlBundles[wlPart].size());++bundle)
                if(wlPart!=3 || (bundle>=6 && bundle<=8))
                    dialog.options.push_back(transform47::wlBundles[wlPart][bundle].name);
            const int first=wlPart==3?6:0;
            int chosen=std::clamp(transform47::wlSelection(wlPart)-first,0,int(dialog.options.size())-1);
            positionChoice(chosen);
            dialog.start=chosen;
            wlPicker=true;
            return;
        }

        choiceBeforeWrite=dialog.start;
        choiceWritten=i;
        dialog.start=i;
        if(wlPicker && wlPart>=0){
            auto command=selected;
            command.key="WLBundle"+std::to_string(wlPart);
            command.owner=dialog.outfitRace;
            pending=transform47::send(Task::commit,command,i+(wlPart==3?6:0),tab);
            writing=dirty=true;
        }else if(i<int(dialog.sources.size()) && selected.key.starts_with("TransformPart")){
            auto command=selected;
            command.key="OutfitSource"+selected.key.substr(13);
            command.owner=dialog.outfitRace;
            pending=transform47::send(Task::commit,command,dialog.sources[i],tab);
            writing=dirty=true;
        }else{
            if(selected.key=="WLCrown")selected.owner=dialog.outfitRace;
            request(Task::commit,i);
        }
        positionChoice(i);
    }
    bool accepts(int id) const {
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
    Sound choose(int id,double ratio=-1){
        if(!accepts(id))return Sound::silent;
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
            if(changeTransformSection(id))return Sound::accept;
        }
        if((tab==2 || tab==4) && screen==Screen::rows && id>=0 && id<sectionCount() &&
           (!pending || transform47::IsDrawing(pending))){
            category=id;sheet=0;focus=id;dirty=true;notice.clear();return Sound::accept;
        }
        if(screen==Screen::rows && rowIndex(id)>=0 && (!pending||toggleBatch)){
            auto items=filtered();int n=(tab==1?sheet:sheet*perSheet)+rowIndex(id);
            if(n<int(items.size()) && items[n]->kind=="toggle" && !(items[n]->flags&1) && tab!=3){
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
        if(pending||deferDraw)return Sound::silent;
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
        if(id==29){screen=screen==Screen::help?helpReturn:Screen::rows;focus=screen==Screen::rows?category:32;return Sound::back;}
        if(id==32){request(Task::info);return Sound::accept;}
        int index=rowIndex(id);
        if(screen==Screen::rows&&index>=0){
            auto items=filtered();int n=(tab==1?sheet:sheet*perSheet)+index;if(n>=int(items.size()))return Sound::silent;
            originatingRow=id;selected=*items[n];if(selected.flags&1||selected.kind=="read")return Sound::silent;
            if(tab==3 && selected.key.starts_with("ThrallSkillDetails")){
                pending=transform47::send(Task::draw,selected,0,tab);return Sound::accept;
            }
            if(tab==3 && selected.key=="ThrallSkillsBack"){
                if(memberPage && std::any_of(memberPage->begin(),memberPage->end(),[&](const Row& r){
                    return r.slot==memberSlot && r.owner==memberOwner;
                })){rows=*memberPage;sheet=0;focus=memberSlot+61;selected={};}
                else request(Task::draw);
                return Sound::back;
            }
            if(selected.key.starts_with("ThrallRelease")){screen=Screen::confirm;focus=29;}
            else if(selected.key=="HenshinCaution")request(Task::info);
            else request(selected.kind=="text"||selected.kind=="toggle"?Task::commit:Task::open);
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
