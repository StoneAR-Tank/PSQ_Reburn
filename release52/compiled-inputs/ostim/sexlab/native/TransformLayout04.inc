    // Tab 1 reuses the original dialogs and transaction paths. These IDs only select the visual layout.
    enum class TransformSide {part,advanced,bonus,tattoo};
    TransformSide transformSide=TransformSide::part;
    int transformPart=1, transformSection=0, advancedSection=0, tattooSection=0;
    int inkArea=0;
    static constexpr int inkAreaFirst=240;
    bool sidebarClosed=false;
    int editingProportion=-1;
    double editedProportion=0.;
    using SidebarClock=std::chrono::steady_clock;
    SidebarClock::time_point sidebarStarted{};
    static constexpr int sideToggle=160, sidePart=161, sideAdvanced=162, sideBonus=163, sideTattoo=164;
    static constexpr int partFirst=170, subsectionFirst=182;
    static constexpr std::array transformNames{"变身身形","胸甲","手套","扶她装备","鞋靴","头部","翅膀","尾巴","身体形态"};
    static constexpr std::array transformArt{"body","chest","hands","accessory","feet","horn","wings","tail","shape"};
    static constexpr std::array advancedNames{"加成与能力","触发与消耗","原有配件"};
    static constexpr int dsrFirst=245;
    static constexpr std::array advancedCategories{2,3,0};
    static_assert(advancedCategories.size()==advancedNames.size());
    int sourcePart() const {
        if(tab!=1 || screen!=Screen::rows || sidebarClosed || transformSide!=TransformSide::part)return -1;
        return psq::seducer::sourceSlot(transformPart,transformSection);
    }
    bool sourceControl(int id) const {
        return id>=dsrFirst && id<dsrFirst+psq::seducer::count && id-dsrFirst==sourcePart();
    }
    static constexpr std::array outfitKey{"","TransformPart0","TransformPart2","","TransformPart1","","SwitchWings","TransformPart4",""};
    static constexpr std::array sourceCategory{1,0,0,4,0,0,0,0,4};

    bool bodyProportionPage() const {
        return transformSide==TransformSide::part && transformPart==8 && transformSection==0;
    }

    panel46::ProportionChanges shapeChanges;
    bool writingShape() const{return shapeChanges.writing>=0;}
    // Only the active proportions page owns the editable height. Other pages
    // continue to show their last snapshot, even if they use the same slider IDs.
    std::string heightCard(std::string cached) const {
        if(tab!=1 || category!=4 || screen!=Screen::rows || !bodyProportionPage())return cached;
        const auto& height=panel46::bodyProportionSliders[0];
        for(const auto& r:rows)if(r.key==height.key && r.sliderValue && std::isfinite(*r.sliderValue)){
            const double n=editingProportion==height.id ? editedProportion : *r.sliderValue;
            if(std::isfinite(n))return panel46::sliderValueText(height.key,n);
        }
        return cached;
    }
    void rejectBody(std::string message){
        for(auto& r:rows){
            const auto* spec=panel46::bodyProportionSlider(r.key);
            if(!spec)continue;
            if(auto prior=shapeChanges.confirmed[panel46::bodyAxis(spec->id)]){
                r.sliderValue=*prior;r.value=panel46::sliderValueText(spec->key,*prior);
            }
        }
        editingProportion=-1;
        shapeChanges.clear();pages[4].reset();notice=std::move(message);dirty=true;
        request(Task::draw);
    }
    void pumpBody(){
        if(pending)return;
        const int i=shapeChanges.pop();
        if(i<0)return;
        auto* row=byKey(panel46::bodyProportionSliders[i].key);
        if(!row || (row->flags&1)){
            rejectBody(writeFailed());return;
        }
        selected=*row;
        value=shapeChanges.sent=*shapeChanges.latest[i];
        shapeChanges.latest[i].reset();
        request(Task::commit,value);
    }
    bool finishBody(const transform47::Result& r){
        if(r.task!=Task::commit || !writingShape())return false;
        const int axis=std::exchange(shapeChanges.writing,-1);
        if(r.error || r.key!=panel46::bodyProportionSliders[axis].key){
            rejectBody(r.message.empty()?writeFailed():r.message);return true;
        }
        shapeChanges.confirmed[axis]=shapeChanges.sent;
        if(shapeChanges.queued()){pumpBody();return true;}
        // One authoritative read after a burst, never between queued writes.
        shapeChanges.clear();pages[4].reset();
        if(!r.message.empty())notice=r.message;
        request(Task::draw);return true;
    }
    bool commitBodyProportion(const panel46::BodyProportionSlider& slider,double ratio) {
        if(sidebarClosed || sidebarProgress()>.05f || !std::isfinite(ratio) || ratio<0. || (pending&&!writingShape()))return false;
        auto row=std::find_if(rows.begin(),rows.end(),[&](const Row& r){return r.key==slider.key;});
        if(row==rows.end() || !row->sliderValue || !std::isfinite(*row->sliderValue) || (row->flags&1))return false;
        const double next=slider.at(ratio);
        if(std::abs(*row->sliderValue-next)<.000001)return false;
        const int axis=panel46::bodyAxis(slider.id);
        if(axis<0)return false;
        if(!shapeChanges.confirmed[axis])shapeChanges.confirmed[axis]=*row->sliderValue;
        row->sliderValue=next;row->value=panel46::sliderValueText(slider.key,next);
        shapeChanges.set(axis,next);
        dirty=true;focus=slider.id;notice.clear();
        pumpBody();return true;
    }
    bool nudgeBody(int id,int ticks,bool reset){
        if(tab!=1 || screen!=Screen::rows || !bodyProportionPage())return false;
        const int i=panel46::bodyAxis(id);
        if(i<0)return false;
        const auto& slider=panel46::bodyProportionSliders[i];
        auto* row=byKey(slider.key);
        if(!row || (row->flags&1) || !row->sliderValue || !std::isfinite(*row->sliderValue))return false;
        const double from=editingProportion==id?editedProportion:*row->sliderValue;
        const double target=std::clamp(reset?100./slider.displayFactor:from+ticks*slider.step,slider.low,slider.high);
        editingProportion=-1;
        return commitBodyProportion(slider,(target-slider.low)/(slider.high-slider.low));
    }

    bool editBodyProportion(std::string_view key,int multiplier=1) {
        if(editingProportion<0)return false;
        for(const auto& slider:panel46::bodyProportionSliders){
            if(slider.id!=editingProportion)continue;
            if(key=="left" || key=="right"){
                editedProportion=std::clamp(editedProportion+(key=="left"?-slider.step:slider.step)*multiplier,
                                            slider.low,slider.high);
            }else if(key=="ok" || key=="back"){
                editingProportion=-1;
                if(key=="ok")commitBodyProportion(slider,(editedProportion-slider.low)/(slider.high-slider.low));
            }else if(key!="up" && key!="down")return false;
            dirty=true;
            return true;
        }
        return false;
    }

    static const char* tattooTitle(){return psq::localization::Display("纹身","Tattoos","タトゥー","紋身", "문신");}
    int transformCategory() const {
        if(transformSide==TransformSide::tattoo)return 5;
        if(transformSide==TransformSide::bonus)return 2;
        if(transformSide==TransformSide::advanced)return advancedCategories[advancedSection];
        if(transformPart==0)return 1;
        if(transformPart==5 && transformSection>=2)return 1;
        if(transformPart==8 && transformSection==1)return 0;
        return sourceCategory[transformPart];
    }
    static bool oneOf(std::string_view key,std::initializer_list<std::string_view> keys) {
        return std::find(keys.begin(),keys.end(),key)!=keys.end();
    }
    bool transformRow(const Row& row) const {
        const auto& k=row.key;
        if(k=="GearUndo50")return false;
        if(transformSide==TransformSide::tattoo){
            if(row.slot>=0)return row.slot==inkArea && row.settingsCategory==tattooSection;
            return !tattooSection && oneOf(k,{"InkRepair","InkRefresh","InkStatus","TattooTransformOnly","Ink:all"});
        }
        if(transformSide==TransformSide::bonus)return k=="SuccubusArmorMagnitude";
        if(transformSide==TransformSide::advanced){
            if(k=="ArmorCurrent" || k=="SuccubusArmorMagnitude")return false;
            if(advancedSection==0 && (row.flags&1) && oneOf(k,{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"}))return false;
            if(advancedSection<2)return k!="Header";
            return k=="HideOriginalAccessories";
        }
        // The outfitter supplies one combined TransformPart selector per body
        // part. Only head accessories retain separate rows and a subpage.
        if(k.starts_with("SG:"))
            return transformPart==5 && transformSection==1 && row.slot==3 &&
                (k=="SG:p3" || k=="SG:x3" || k.starts_with("SG:h"));
        switch(transformPart){
        case 0:
            if(transformSection==0)return k=="BodySelection";
            if(transformSection==1)return k=="BCNGTransformSkin";
            return oneOf(k,{"HenshinSkin","PSQSkinColor","HenshinSkinColorfulness","SetSkinColor"});
        case 3:
            return k==(transformSection==0?"PlayerSuccubusSchlong":"PlayerHumanSchlong") ||
                oneOf(k,{"EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus",
                    "SuccubusGenitals","SuccubusScrotum"}) || (transformSection==0 && k=="HenshinPenis");
        case 5:
            switch(transformSection){
            case 0:return k=="TransformPart3";
            case 1:return false;
            case 2:return k=="SuccubusEyeMaterial";
            case 3:return k=="TransformHairMenu";
            default:return oneOf(k,{"HenshinHairColor","PSQSuccubusHairColorInt","SetHairColor"});
            }
        case 8:
            if(transformSection==1)return k=="HideOriginalAccessories";
            return oneOf(k,{"SuccubusHeight","TransformChestScale04","SuccubusButt"});
        default:return k==outfitKey[transformPart];
        }
    }
    float sidebarProgress() const {
        return sidebarClosed?1.f:0.f;
    }
    bool changeTransformSection(int id,int step){
        if(sourceControl(id)){
            const int part=id-dsrFirst;
            if(pending||writing||deferDraw||!dsr52::edit(part,step))return false;
            sheet=0;focus=id;dirty=true;notice.clear();
            if(part==psq::seducer::wings){
                // The normal SwitchWings row and the source row share HenshinWings.
                pages[0].reset();triedSummary[0]=false;rows.clear();request(Task::draw);
            }
            return true;
        }
        if(id>=inkAreaFirst && id<inkAreaFirst+5 && transformSide==TransformSide::tattoo){
            if(fullInkActive()&&id!=inkAreaFirst&&(!tattooSection||(id!=inkAreaFirst+2&&id!=inkAreaFirst+3)||!inkOn(id-inkAreaFirst)))return false;
            inkArea=id-inkAreaFirst;sheet=0;notice.clear();focus=id;dirty=true;return true;
        }
        if(id==sideToggle){
            sidebarClosed=!sidebarClosed;
            focus=id;dirty=true;return true;
        }
        if(id>=sidePart&&id<=sideTattoo){
            transformSide=static_cast<TransformSide>(id-sidePart);
        }else if(id>=partFirst&&id<partFirst+int(transformNames.size())){
            transformSide=TransformSide::part;transformPart=id-partFirst;transformSection=0;
        }else if(id>=subsectionFirst&&id<subsectionFirst+5){
            if(transformSide==TransformSide::advanced){
                if(id-subsectionFirst>=int(advancedCategories.size()))return false;
                advancedSection=id-subsectionFirst;
            }else if(transformSide==TransformSide::tattoo && id-subsectionFirst<3){
                tattooSection=id-subsectionFirst;
                if(!tattooSection)inkArea=0;
            }
            else if(transformSide==TransformSide::part){
                constexpr std::array sectionCount{3,0,0,2,0,5,0,0,2};
                if(id-subsectionFirst>=sectionCount[transformPart])return false;
                transformSection=id-subsectionFirst;
            }
            else return false;
        }else return false;
        if(sidebarClosed){
            sidebarClosed=false;
        }
        const int next=transformCategory();
        if(pending && next!=category && transform47::IsDrawing(pending)){transform47::Cancel(pending);pending=0;}
        const bool reload=next!=category || (!pending && rows.empty());
        category=next;sheet=0;focus=id;dirty=true;notice.clear();
        if(reload){rows.clear();request(Task::draw);}
        return true;
    }
    bool scrollTransformList(int step){
        if(sidebarClosed || (screen!=Screen::rows && screen!=Screen::choices))return false;
        const bool choices=screen==Screen::choices;
        const int total=choices?int(dialog.options.size()):int(filtered().size());
        const int count=choices?choicePageSize():transformRowsPerSheet;
        int& page=choices?choicesPage:sheet;
        const int next=std::clamp(page+step,0,(std::max)(0,total-count));
        if(next==page)return false;
        page=next;

        dirty=true;
        return true;
    }
    static std::string scrollRange(int page,int total,int count){
        return std::string(psq::localization::Display("滚轮浏览","Scroll","ホイールでスクロール","滾輪瀏覽", "롤러 탐색"))+"    "+std::to_string(page+1)+"–"+std::to_string((std::min)(page+count,total))+" / "+std::to_string(total);
    }
    void paintTransform(std::vector<Op>& out,const panel46::Report* report) const {
        auto add=[&](const char* kind,int x,int y,int w,int h,std::string a={},std::string b={},int id=-1){
            out.push_back({kind,x,y,w,h,id,std::move(a),std::move(b)});
        };
        const float progress=sidebarProgress();
        const int right=720+int(std::round(444.f*progress)), stageRight=right-12;
        const int center=(27+stageRight)/2;
        const int sideWidth=1252-right;
        Canvas c{out};
        c.leather(27,stageRight-27);
        c.panel(right,sideWidth);
        const int family=IsUBEActor(nullptr,RE::PlayerCharacter::GetSingleton());
        add("sgTitleCenter",center-160,116,320,31,"变身外观");
        add("centerSmall",center-100,626,200,25,family==1?"UBE":family==0?"3BA":"");
        add("transformArt",center-153,143,306,476,"portrait");
        constexpr std::array bx{45,40,25,45,43,55,77,60,56};
        constexpr std::array by{19,27,35,48,83,7,25,43,56};
        for(int i=0;i<int(transformNames.size());++i){
            const bool left=i<5;
            const int x=left?50:stageRight-192;
            const int y=left?164+99*i:192+116*(i-5);
            const int px=center-153+306*bx[i]/100, py=143+476*by[i]/100;
            const bool active=transformSide==TransformSide::part&&i==transformPart;
            add("transformLink",left?x+164:x,y+25,px,py,active?"active":"");
        }
        for(int i=0;i<int(transformNames.size());++i){
            const int x=i<5?50:stageRight-192;
            const int y=i<5?164+99*i:192+116*(i-5);
            const bool active=transformSide==TransformSide::part&&i==transformPart;
            std::string current;
            const std::array<std::string_view,9> summaries{"BodySelection","TransformPart0","TransformPart2",
                "PlayerSuccubusSchlong","TransformPart1","TransformPart3","SwitchWings","TransformPart4","SuccubusHeight"};
            if(const auto& saved=pages[sourceCategory[i]]){
                const auto found=std::find_if(saved->begin(),saved->end(),[&](const Row& row){return row.key==summaries[i];});
                if(found!=saved->end())current=psq::paneltext::CardLabel(found->value)+(i==5?found->member:std::string{});
            }
            if(i==8)current=heightCard(std::move(current));
            add("transformPick",x,y,164,50,transformNames[i],std::string(transformArt[i])+(active?"|active|":"||")+current,partFirst+i);
        }
        if(screen!=Screen::rows){
            paintTransformDialog(out,right,sideWidth);
            return;
        }
        add("option",sidebarClosed?1174:1204,117,sidebarClosed?66:32,34,sidebarClosed?"展开":"›","",sideToggle);out.back().role="sgFold";
        if(progress>.82f){
            add("option",1172,174,53,33,"部位","",sidePart);
            add("option",1172,215,53,33,"进阶","",sideAdvanced);
            add("option",1172,256,53,33,"加成","",sideBonus);
            add("option",1172,297,53,33,tattooTitle(),"",sideTattoo);
            return;
        }
        if(progress>.05f)return;
        const std::array sideLabels{
            psq::localization::Display("部位设置","Part settings","部位設定","部位設定", "부위 설정"),
            psq::localization::Display("进阶设置","Advanced","詳細設定","進階設定", "고급 설정"),
            psq::localization::Display("变身加成","Form bonuses","変身ボーナス","變身加成", "변신 보너스"),tattooTitle()};
        const int x=right+24,w=sideWidth-48;
        panel46::Grid nav{x,w-25,9,4};
        for(int i=0;i<4;++i)add("tab",nav.x(i),116,nav.width(i),35,sideLabels[i],i==int(transformSide)?"active":"",sidePart+i);
        int y=226;
        if(transformSide==TransformSide::bonus){
            add("head",x,186,w,34,"变身属性加成");
            if(report && report->rank>0 && !pending){
                auto* quest=weilong::form<RE::TESQuest>(0xd62);
                transform47::snapshot50::Job j;j.quest=quest;if(quest)j.q=GameplayQuest(quest);
                auto* actor=RE::PlayerCharacter::GetSingleton();
                if(j.q && actor){
                    int mode=j.integer("HenshinBuffMode");
                    if(mode<0||mode>2)mode=j.flag("HenshinBuff")?2:0;
                    const int rank=std::clamp(report->rank,1,10);
                    std::vector<float> totals(4,0.f);
                    if(mode)totals=TransformBonuses(nullptr,actor,mode,rank,
                        j.field("HenshinBuffRateHealth").GetFloat(),j.field("HenshinBuffRateMagicka").GetFloat(),
                        j.field("HenshinBuffRateStamina").GetFloat(),j.field("HenshinBuffRateCarry").GetFloat());
                    if(totals.size()==4){
                        totals.push_back(rank*(mode==1?50.f:mode==2?(std::max)(0.f,j.field("SuccubusArmorMagnitude").GetFloat()):0.f));
                        constexpr std::array labels{"生命上限","法力上限","耐力上限","负重上限","护甲值"};
                        add("row",x,y,w,35,"加成模式",std::array{"关闭","按魅魔等级","手动调节"}[mode]);y+=39;
                        for(int i=0;i<5;++i,y+=38)add("row",x,y,w,34,labels[i],"+"+panel46::number(totals[i]));
                    }
                }
            }else if(!pending)add("small",x,y,w,30,"当前没有可用的魅魔等级数据。");
            const auto armor=filtered();
            if(!pending && report && report->rank>0 && !armor.empty()){
                const auto& rate=*armor.front();
                const bool adjustable=(rate.flags&1)==0;
                add(adjustable?"option":"disabled",x,485,w,33,rate.label,rate.value,adjustable?rowId(0):-1);
            }
            add("option",x,554,w,33,"调节加成","›",subsectionFirst);
        }else{
            if(transformSide==TransformSide::tattoo){
                constexpr std::array tabs{"图案与显示","颜色与发光","能量变化"};
                panel46::Grid sections{x,w,8,3};
                for(int i=0;i<3;++i){
                    add("tab",sections.x(i),172,sections.width(i),34,tabs[i],i==tattooSection?"active":"",subsectionFirst+i);
                    out.back().role="sgSub";
                }
                if(rows.empty()){add("centerSmall",x,315,w,32,pending?"正在读取纹身设置":"暂时无法读取纹身设置");return;}
                if(!tattooSection){paintInkPatterns(c,x,w);return;}
                const bool full=fullInkActive();
                const int count=full?1+int(inkOn(3))+int(inkOn(2)):5;
                panel46::Grid parts{x,w,7,count};
                int at=0;
                for(int i:{0,1,2,3,4}){
                    if(full&&i&&((i!=2&&i!=3)||!inkOn(i)))continue;
                    std::string name=i?transform47::ink50::areas[i]:full?"身体":"主图案";
                    add("tab",parts.x(at),225,parts.width(at),35,name,i==inkArea?"active":"",inkAreaFirst+i);
                    out.back().role="sgSub";++at;
                }
                add("centerSmall",x,274,w,26,full?"全身进化会覆盖其他所有 PSQ 纹身":inkOn(inkArea)?"单独调整当前部位":"请先在图案与显示中启用此部位");
                y=311;
                if(tattooSection==2 && !rows.empty()){paintEnergyInk(c,x,w);return;}
            }else if(transformSide==TransformSide::advanced){
                add("head",x,186,w,34,"进阶设置");
                for(int i=0;i<int(advancedNames.size());++i)add("tab",x+(i%2)*(w/2),227+(i/2)*31,(i==2?w:w/2)-4,28,advancedNames[i],
                    i==advancedSection?"active":"",subsectionFirst+i);
                y=297;
            }else {
                const char* art=transformArt[transformPart];
                if(transformPart==5 && transformSection>=1){
                    constexpr std::array headArt{"horn","crown","eye","hair","hair"};
                    art=headArt[transformSection];
                }
                add("transformArt",x,169,39,39,art);
                c.header(x+49,171,w-49,transformNames[transformPart]);
                c.divider(x,206,w);
                std::vector<std::string> labels;
                if(transformPart==0)labels={"身形预设","皮肤预设","肤色"};
                if(transformPart==3){
                    for(int i=0;i<2;++i)c.draw("tab",x+w-174+i*87,171,85,34,i?"人类形态":"魅魔形态",i==transformSection?"active":"",subsectionFirst+i,"sgSub");
                    paintScale(c,x,w);return;
                }
                if(transformPart==5)labels={"恶魔角","头饰","眼睛","发型","发色"};
                if(transformPart==8)labels={"比例","原有配件"};
                if(!labels.empty()){
                    const int step=w/int(labels.size());
                    for(int i=0;i<int(labels.size());++i)c.draw("tab",x+i*step,y,step-3,34,labels[i],
                        i==transformSection?"active":"",subsectionFirst+i,"sgSub");
                    y+=45;
                }
            }
            const int part=sourcePart();
            const auto access=dsr52::sourceAccess(part);
            if(access!=psq::seducer::Access::hidden){
                using psq::localization::Display;
                const std::array names{
                    Display("脸型与发型","Face and hair","顔と髪","臉型與髮型","얼굴과 머리"),
                    Display("身形来源","Body source","体型の設定","身形來源","체형 설정"),
                    Display("角的来源","Horn source","角の設定","角的來源","뿔 설정"),
                    Display("尾巴来源","Tail source","尻尾の設定","尾巴來源","꼬리 설정"),
                    Display("爪","Claws","爪","爪","발톱"),
                    Display("翅膀来源","Wing source","翼の設定","翅膀來源","날개 설정")};
                const bool keep=access==psq::seducer::Access::keepBase;
                const int pick=keep?psq::seducer::race:dsr52::choice(part);
                auto value=pick==psq::seducer::psq?"PSQ":
                    pick==psq::seducer::off?Display("关闭","Off","オフ","關閉","끄기"):
                    part==psq::seducer::face?Display("双形态","Dual presets","個別設定","雙形態","개별 설정"):
                    part==psq::seducer::body?Display("保留原身形","Keep base","元の体型","保留原身形","기본 체형"):"DSR";
                const bool can=access==psq::seducer::Access::editable && !pending && !writing && !deferDraw;
                c.draw("option",x,y,w,42,names[part],value,can?dsrFirst+part:-1,can?"sgChoice":"sgPlain");
                y+=46;
                if(keep || access==psq::seducer::Access::locked || (part==psq::seducer::face && pick==psq::seducer::race))
                    add("helpText",x,478,w,58,keep?
                        Display("当前身形保留原有比例。","The current body keeps its proportions.","元の体型を維持します。","目前身形保留原有比例。","기본 체형을 유지합니다."):
                        access==psq::seducer::Access::locked?
                        Display("解除变身后可调整。","Change after reverting.","変身解除後に設定できます。","解除變身後可調整。","변신 해제 후 변경할 수 있습니다."):
                        Display("在 RaceMenu 的 DSR 页面分别编辑人类与魅魔形态。","Edit both faces under DSR in RaceMenu.","RaceMenu の DSR で各形態を編集。","在 RaceMenu 的 DSR 頁面分別編輯人類與魅魔形態。","RaceMenu의 DSR에서 각 형태를 편집합니다."));
            }
            const auto items=filtered();
            if(items.empty() && !pending && access==psq::seducer::Access::hidden)add("small",x,y,w,49,transformPart==5&&transformSection==1&&transformSide==TransformSide::part?
                "当前身形或已安装的适配不提供头饰。":"当前没有可用设置。");
            const bool headwear=transformSide==TransformSide::part && transformPart==5 && transformSection==1;
            if(headwear && !items.empty()){c.divider(x,y,w,"头饰搭配");y+=30;}
            const int slotHeight=(std::min)(headwear?40:46,(std::max)(31,(594-y)/(std::clamp)(int(items.size()),1,transformRowsPerSheet)));
            bool scroll=items.size()>transformRowsPerSheet;
            if(scroll)add("listViewport",x,y-1,w,transformRowsPerSheet*slotHeight+1,std::to_string(sheet),std::to_string(slotHeight));
            for(int local=0;local<transformRowsPerSheet && sheet+local<int(items.size());++local){
                const auto& row=*items[sheet+local];
                const bool disabled=(row.flags&1)||row.kind=="read";
                if(bodyProportionPage()){
                    const auto* slider=panel46::bodyProportionSlider(row.key);
                    const int top=y+8+local*63;
                    if(slider && row.sliderValue && std::isfinite(*row.sliderValue)){
                        const double shown=editingProportion==slider->id?editedProportion:*row.sliderValue;
                        add("range",x,top,w,46,psq::paneltext::Resolve(row.label)+" (%)",
                            panel46::sliderRangeText(row.key,shown,slider->low,slider->high,slider->step)+
                                defaultMark(100./slider->displayFactor,slider->low,slider->high),
                            disabled||(pending&&!writingShape())?-1:slider->id);
                    }
                    continue;
                }
                const int yy=y+local*slotHeight;
                if(row.key=="InkStatus"){add("small",x,yy,w,28,inkFeedback());continue;}
                c.edit(disabled?-1:rowId(local),x,yy,w,slotHeight-4,row);
                if(!out.empty())out.back().key=(scroll?"list:":"")+row.key;
            }
            if(scroll){
                add("scrollThumb",x+w+3,y,9,slotHeight*transformRowsPerSheet,std::to_string(sheet),std::to_string(int(items.size())-transformRowsPerSheet),209);
                add("centerSmall",x,586,w,23,scrollRange(sheet,int(items.size()),transformRowsPerSheet));
            }
            if(headwear && !items.empty() && !scroll){
                auto* horn=byKey("TransformPart3");
                c.draw("transformArt",x,554,38,38,"horn");
                c.draw("small",x+51,545,w-150,26,horn?psq::paneltext::Format("恶魔角 · {}",psq::paneltext::Resolve(horn->value)):"恶魔角");
                c.draw("small",x+51,573,w-150,26,"耳饰互斥，眼罩可单独搭配。");
                c.draw("option",x+w-86,556,86,34,"换角","",changeHorn,"sgAction");
            }
        }
        if(screen==Screen::rows && !pending && notice.empty() && editingProportion<0){
            if(transformSide==TransformSide::tattoo)inkTray(c,x,w);
            else tray(c,x,w,gearUndo()!=nullptr,false);
            return;
        }
        if(editingProportion>=0)add("small",x,608,w,27,psq::localization::Display(
            "左右调整 · 确认应用 · 返回取消","Left / Right: adjust · Confirm: apply · Back: cancel",
            "左右で調整・決定で適用・戻るで取消","左右調整 · 確認套用 · 返回取消"));
        else if(pending)add("small",x,608,w,27,"正在读取或应用设置…");
        else if(!notice.empty())add("helpText",x,598,w,39,notice);
        else if(screen==Screen::rows && rowIndex(focus)>=0){
            const auto items=filtered();
            const auto index=sheet+rowIndex(focus);
            if(index<int(items.size())){
                const auto key="$PSQ_"+items[index]->key+"Info";
                const auto description=transform47::translate(key);
                if(description!=key)add("helpText",x,602,w,34,description);
            }
        }
    }
    void paintTransformDialog(std::vector<Op>& out,int right,int width) const {
        const int x=right+15,w=width-30;
        auto add=[&](const char* kind,int ox,int y,int aw,int h,std::string a,std::string b={},int id=-1){
            out.push_back({kind,x+ox,y,aw,h,id,std::move(a),std::move(b)});
        };
        add("head",0,140,w-(eyeList()||wingList()||screen==Screen::color||screen==Screen::number?175:0),38,selected.label);
        if(screen==Screen::choices){
            const int count=choicePageSize();
            if(eyeList() || wingList())add("option",w-155,133,155,35,wingList()?"查找翅膀":"查找材质 ID","",showEntry);
            for(int i=0;i<count&&choicesPage+i<int(dialog.options.size());++i){
                const int index=choicesPage+i;
                add("option",0,186+i*35,w,31,dialog.options[index],index==int(dialog.start)?"$PSQPanel_Selected":"",rowId(i));
                if(index==int(dialog.start))out.back().role="choice";
                if(selected.key=="Ink:design"){
                    int art=psq::inkChoice::fromMenu(index,dialog.options.size()==std::size(scarlet::designs)+1);
                    if(art>0 && art<=psq::inkChoice::last)out.back().role="sgMark"+std::to_string(art);
                }
                if(eyeList() && index!=int(dialog.start))out.back().b=eyeId(dialog.options[index]);
                if(wingList() && index!=int(dialog.start))out.back().b="#"+std::to_string(index+1);
                out.back().key="list:choice:"+std::to_string(index);
            }
            add("listViewport",0,184,w,count*35+2,std::to_string(choicesPage),"35");
            if(int(dialog.options.size())>count)add("scrollThumb",w+1,186,8,313,std::to_string(choicesPage),std::to_string(int(dialog.options.size())-count),209);
            if(int(dialog.options.size())>count)add("centerSmall",0,510,w,28,scrollRange(choicesPage,int(dialog.options.size()),count));
        }else if(screen==Screen::help){
            add("helpText",0,190,w,335,notice);
        }else if(screen==Screen::color || screen==Screen::number){
            const bool color=screen==Screen::color;
            add("option",w-166,131,166,35,color?"输入 HEX 色值":"输入数值","",showEntry);
            if(color)add("swatch",w-62,175,62,26,hex(int(value)));
            for(int i=0;i<(color?3:1);++i){
                const int y=216+i*67;
                const double n=color?(int(value)>>(16-i*8))&255:value;
                const double lo=color?0:dialog.low,hi=color?255:dialog.high;
                const std::string_view key=color?std::string_view{}:std::string_view(selected.key);
                const auto info=panel46::sliderRangeText(key,n,lo,hi,color?1.:dialog.step>0?dialog.step:1.)+
                    (color?std::string{}:defaultMark(dialog.def,lo,hi));
                const auto label=color?std::string(std::array{"红","绿","蓝"}[i]):
                    psq::paneltext::Resolve(selected.label)+(panel46::bodyProportionDisplayFactor(key)>0?" (%)":"");
                add("option",0,y+2,29,34,"−","",40+i*3);
                add("range",37,y,w-74,39,label,info,41+i*3);
                add("option",w-29,y+2,29,34,"＋","",42+i*3);
            }
            if(color)for(int i=0;i<int(palette.size());++i){
                add("paletteChip",i*(w/6),440,w/6-5,25,hex(palette[i]),"",paletteFirst+i);
                if(int(value)==palette[i])out.back().role="selected";
            }
            add("option",0,491,(w-10)/2,33,"恢复默认","",30);
            add("option",(w+10)/2,491,w-(w+10)/2,33,"应用","",31);out.back().role="confirm";
        }
        if(screen!=Screen::help)add("option",0,555,(w-10)/2,33,"选项说明","",32);
        add("option",(w+10)/2,555,w-(w+10)/2,33,"返回","‹",29);
        if(pending)add("small",0,603,w,27,"正在读取或应用设置…");
    }
