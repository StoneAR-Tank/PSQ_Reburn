    // Tab 1 reuses the original dialogs and transaction paths. These IDs only select the visual layout.
    enum class TransformSide {part,advanced,bonus,tattoo};
    TransformSide transformSide=TransformSide::part;
    int transformPart=1, transformSection=0, advancedSection=0, tattooSection=0;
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
    static constexpr std::array advancedCategories{2,3,0};
    static constexpr std::array outfitKey{"","TransformPart0","TransformPart2","","TransformPart1","","SwitchWings","TransformPart4",""};
    static constexpr std::array sourceCategory{1,0,0,4,0,0,0,0,4};

    bool bodyProportionPage() const {
        return transformSide==TransformSide::part && transformPart==8 && transformSection==0;
    }

    bool commitBodyProportion(const panel46::BodyProportionSlider& slider,double ratio) {
        if(sidebarClosed || sidebarProgress()>.05f || !std::isfinite(ratio) || ratio<0.)return false;
        const auto row=std::find_if(rows.begin(),rows.end(),[&](const Row& r){return r.key==slider.key;});
        if(row==rows.end() || !row->sliderValue || !std::isfinite(*row->sliderValue) || (row->flags&1))return false;
        const double next=slider.at((std::min)(ratio,1.));
        selected=*row;
        value=next;
        request(Task::commit,next);
        return true;
    }

    bool editBodyProportion(std::string_view key) {
        if(editingProportion<0)return false;
        for(const auto& slider:panel46::bodyProportionSliders){
            if(slider.id!=editingProportion)continue;
            if(key=="left" || key=="right"){
                editedProportion=std::clamp(editedProportion+(key=="left"?-slider.step:slider.step),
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

    static const char* tattooTitle(){return psq::localization::Display("纹身","Tattoos","タトゥー","紋身");}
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
        if(transformSide==TransformSide::tattoo){
            const bool display=oneOf(k,{"TattooTransformOnly","HenshinTattoo","DragonbornSuccubusTattoo","SuccubusTattooSelection"});
            return isPlayerTattoo(k) && display==(tattooSection==0);
        }
        if(transformSide==TransformSide::bonus)return k=="SuccubusArmorMagnitude";
        if(transformSide==TransformSide::advanced){
            if(k=="ArmorCurrent" || k=="SuccubusArmorMagnitude")return false;
            if(advancedSection==0 && (row.flags&1) && oneOf(k,{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"}))return false;
            if(advancedSection<2)return k!="Header";
            return k=="HideOriginalAccessories";
        }
        switch(transformPart){
        case 0:
            if(transformSection==0)return k=="BodySelection";
            if(transformSection==1)return k=="BCNGTransformSkin";
            return oneOf(k,{"HenshinSkin","PSQSkinColor","HenshinSkinColorfulness","SetSkinColor"});
        case 3:
            return k==(transformSection==0?"PlayerSuccubusSchlong":"PlayerHumanSchlong") ||
                oneOf(k,{"EnableFutanariPower","EnableGenitalsChangeSuccubus","EnableScrotumChangeSuccubus",
                    "SuccubusGenitals","SuccubusScrotum"}) || (transformSection==0 && k=="HenshinPenis");
        case 5:
            switch(transformSection){
            case 0:return k=="TransformPart3";
            case 1:return k=="WLCrown";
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
    bool changeTransformSection(int id){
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
            }else if(transformSide==TransformSide::tattoo && id-subsectionFirst<2)tattooSection=id-subsectionFirst;
            else if(transformSide==TransformSide::part)transformSection=id-subsectionFirst;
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
        return std::string(psq::localization::Display("滚轮浏览","Scroll","ホイールでスクロール","滾輪瀏覽"))+"    "+std::to_string(page+1)+"–"+std::to_string((std::min)(page+count,total))+" / "+std::to_string(total);
    }
    void paintTransform(std::vector<Op>& out,const panel46::Report* report) const {
        auto add=[&](const char* kind,int x,int y,int w,int h,std::string a={},std::string b={},int id=-1){
            out.push_back({kind,x,y,w,h,id,std::move(a),std::move(b)});
        };
        const float progress=sidebarProgress();
        const int right=867+int(std::round(297.f*progress)), stageRight=right-15;
        const int center=(48+stageRight)/2;
        const int sideWidth=1232-right;
        add("transformStage",48,109,stageRight-48,533);
        add("transformSide",right,109,sideWidth,533);
        add("head",66,122,188,33,"变身外观");
        const int family=IsUBEActor(nullptr,RE::PlayerCharacter::GetSingleton());
        add("small",stageRight-144,123,126,29,family==1?"UBE":family==0?"3BA":"");
        add("transformArt",center-153,126,306,483,"portrait");
        constexpr std::array bx{45,40,25,45,43,55,77,60,56};
        constexpr std::array by{19,27,35,48,83,7,25,43,56};
        for(int i=0;i<int(transformNames.size());++i){
            const bool left=i<5;
            const int x=left?66:stageRight-182;
            const int y=left?174+88*i:174+116*(i-5);
            const int px=center-153+306*bx[i]/100, py=126+483*by[i]/100;
            const bool active=transformSide==TransformSide::part&&i==transformPart;
            add("transformLink",left?x+164:x,y+25,px,py,active?"active":"");
        }
        for(int i=0;i<int(transformNames.size());++i){
            const int x=i<5?66:stageRight-182;
            const int y=i<5?174+88*i:174+116*(i-5);
            const bool active=transformSide==TransformSide::part&&i==transformPart;
            std::string current;
            const std::array<std::string_view,9> summaries{"BodySelection","TransformPart0","TransformPart2",
                "PlayerSuccubusSchlong","TransformPart1","TransformPart3","SwitchWings","TransformPart4","SuccubusHeight"};
            if(const auto& saved=pages[sourceCategory[i]]){
                const auto found=std::find_if(saved->begin(),saved->end(),[&](const Row& row){return row.key==summaries[i];});
                if(found!=saved->end())current=found->value;
            }
            add("transformPick",x,y,164,50,transformNames[i],std::string(transformArt[i])+(active?"|active|":"||")+current,partFirst+i);
        }
        if(screen!=Screen::rows){
            paintTransformDialog(out,right,sideWidth);
            return;
        }
        add("transformPick",1224-(sidebarClosed?54:62),sidebarClosed?125:133,sidebarClosed?54:62,30,sidebarClosed?"展开":"收起",sidebarClosed?"chevron|back":"chevron",sideToggle);
        if(progress>.82f){
            add("option",1172,174,53,33,"部位","",sidePart);
            add("option",1172,215,53,33,"进阶","",sideAdvanced);
            add("option",1172,256,53,33,"加成","",sideBonus);
            add("option",1172,297,53,33,tattooTitle(),"",sideTattoo);
            return;
        }
        if(progress>.05f)return;
        const std::array sideLabels{
            psq::localization::Display("部位设置","Part settings","部位設定","部位設定"),
            psq::localization::Display("进阶设置","Advanced","詳細設定","進階設定"),
            psq::localization::Display("变身加成","Form bonuses","変身ボーナス","變身加成"),tattooTitle()};
        const int column=(sideWidth-80)/2;
        for(int i=0;i<int(sideLabels.size());++i)add("tab",right+10+(i%2)*column,116+(i/2)*33,column-4,30,sideLabels[i],
            i==int(transformSide)?"active":"",sidePart+i);
        const int x=right+15,w=sideWidth-30;
        int y=230;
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
                add("head",x,186,w,34,tattooTitle());
                const std::array tabs{
                    psq::localization::Display("显示与纹样","Display & designs","表示と模様","顯示與紋樣"),
                    psq::localization::Display("发光与能量","Glow & energy","発光とエネルギー","發光與能量")};
                for(int i=0;i<int(tabs.size());++i)
                    add("tab",x+i*w/2,y,w/2-4,28,tabs[i],i==tattooSection?"active":"",subsectionFirst+i);
                y+=38;
            }else if(transformSide==TransformSide::advanced){
                add("head",x,186,w,34,"进阶设置");
                for(int i=0;i<int(advancedNames.size());++i)add("tab",x+(i%2)*(w/2),227+(i/2)*31,w/2-4,28,advancedNames[i],
                    i==advancedSection?"active":"",subsectionFirst+i);
                y=297;
            }else {
                const char* art=transformArt[transformPart];
                if(transformPart==5 && transformSection>=1){
                    constexpr std::array headArt{"horn","crown","eye","hair","hair"};
                    art=headArt[transformSection];
                }
                add("transformArt",x,185,30,30,art);
                add("head",x+37,186,w-37,34,transformNames[transformPart]);
                std::vector<std::string> labels;
                if(transformPart==0)labels={"身形预设","皮肤预设","肤色"};
                if(transformPart==3)labels={"变身装备","常态装备"};
                if(transformPart==5)labels={"犄角","头饰","眼睛","发型","发色"};
                if(transformPart==8)labels={"比例","原有配件"};
                if(!labels.empty()){
                    const int step=w/int(labels.size());
                    for(int i=0;i<int(labels.size());++i)add("tab",x+i*step,y,step-3,28,labels[i],
                        i==transformSection?"active":"",subsectionFirst+i);
                    y+=38;
                }
            }
            const auto items=filtered();
            if(items.empty() && !pending)add("small",x,y,w,49,transformPart==5&&transformSection==1&&transformSide==TransformSide::part?
                "当前身形或已安装的适配不提供头饰。":"当前没有可用设置。");
            if(!bodyProportionPage())add("listViewport",x,y-2,w,transformRowsPerSheet*32+2,std::to_string(sheet),"32");
            for(int local=0;local<transformRowsPerSheet && sheet+local<int(items.size());++local){
                const auto& row=*items[sheet+local];
                const bool disabled=(row.flags&1)||row.kind=="read";
                if(bodyProportionPage()){
                    const auto* slider=panel46::bodyProportionSlider(row.key);
                    const int top=y+8+local*63;
                    if(slider && row.sliderValue && std::isfinite(*row.sliderValue)){
                        const double shown=editingProportion==slider->id?editedProportion:
                            writing && selected.key==row.key?value:*row.sliderValue;
                        add("range",x,top,w,46,row.label+" (%)",
                            panel46::sliderRangeText(row.key,shown,slider->low,slider->high,slider->step),
                            disabled||pending?-1:slider->id);
                    }
                    continue;
                }
                add(rowKind(row,disabled),x,y+local*32,w,29,row.label,row.value.empty()&&!disabled?"›":row.value,
                    disabled?-1:rowId(local));
                out.back().key="list:"+row.key;
            }
            if(items.size()>transformRowsPerSheet){
                add("scrollThumb",x+w+1,y,8,285,std::to_string(sheet),std::to_string(int(items.size())-transformRowsPerSheet),209);
                add("centerSmall",x,y+286,w,24,scrollRange(sheet,int(items.size()),transformRowsPerSheet));
            }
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
        add("head",0,140,w,38,selected.label);
        if(screen==Screen::choices){
            const int count=choicePageSize();
            for(int i=0;i<count&&choicesPage+i<int(dialog.options.size());++i){
                const int index=choicesPage+i;
                add("option",0,186+i*35,w,31,dialog.options[index],index==int(dialog.start)?"$PSQPanel_Selected":"",rowId(i));
                if(index==int(dialog.start))out.back().role="choice";
                out.back().key="list:choice:"+std::to_string(index);
            }
            add("listViewport",0,184,w,count*35+2,std::to_string(choicesPage),"35");
            if(int(dialog.options.size())>count)add("scrollThumb",w+1,186,8,313,std::to_string(choicesPage),std::to_string(int(dialog.options.size())-count),209);
            if(int(dialog.options.size())>count)add("centerSmall",0,510,w,28,scrollRange(choicesPage,int(dialog.options.size()),count));
        }else if(screen==Screen::help){
            add("helpText",0,190,w,335,notice);
        }else if(screen==Screen::color || screen==Screen::number){
            const bool color=screen==Screen::color;
            if(color)add("swatch",w-62,175,62,26,hex(int(value)));
            for(int i=0;i<(color?3:1);++i){
                const int y=216+i*67;
                const double n=color?(int(value)>>(16-i*8))&255:value;
                const double lo=color?0:dialog.low,hi=color?255:dialog.high;
                const std::string_view key=color?std::string_view{}:std::string_view(selected.key);
                const auto info=panel46::sliderRangeText(key,n,lo,hi,color?1.:dialog.step>0?dialog.step:1.);
                const auto label=color?std::string(std::array{"红","绿","蓝"}[i]):
                    selected.label+(panel46::bodyProportionDisplayFactor(key)>0?" (%)":"");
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
