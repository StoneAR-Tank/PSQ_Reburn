struct Canvas {
        std::vector<Op>& out;
        Op& draw(std::string kind,int x,int y,int width,int h,std::string a={},std::string b={},int id=-1,std::string role={},std::string key={}) const {
            return out.emplace_back(Op{std::move(kind),x,y,width,h,id,std::move(a),std::move(b),std::move(role),std::move(key)});
        }
        void divider(int x,int y,int width,std::string title={})const{draw("sgRule",x,y,width,24,std::move(title));}
        void header(int x,int y,int width,std::string title)const{draw("sgTitle",x,y,width,36,std::move(title));}
        void panel(int x,int w)const{draw("transformSide",x,96,w,572);}
        void leather(int x,int w)const{draw("transformStage",x,96,w,572);}
        void switchAt(int id,int x,int y,int w,std::string name,bool on,bool enabled=true)const{
            draw(on?"toggleOn":"toggleOff",x,y,w,34,std::move(name),{},enabled?id:-1,"sgSwitch");
        }
        void edit(int id,int x,int y,int w,int h,const Row& r,std::string name={})const{
            if(name.empty())name=r.label;
            const bool can=!(r.flags&1)&&r.kind!="read"&&id>=0;
            if(r.kind=="toggle")switchAt(id,x,y,w,name,r.toggleState.value_or(false),can);
            else if(r.kind=="read")draw("row",x,y,w,h,name,r.value);
            else draw("option",x,y,w,h,name,r.value,can?id:-1,r.kind=="color"?"sgColor":r.kind=="text"||r.key.starts_with("SG:x")?"sgAction":r.kind=="menu" && r.key!="BodySelection"?"sgChoice":"sgPlain",r.key);
        }
    };
    void tray(Canvas c,int x,int w,bool undo,bool reset,std::string label="恢复本页默认")const{
        c.divider(x,603,w);
        if(undo)c.draw("option",x,620,109,34,"撤销","",undoID,"sgQuiet");
        c.draw("option",x+(w-148)/2,620,148,34,"选项说明","",helpGlobal,"sgQuiet");
        if(reset)c.draw("option",x+w-154,620,154,34,std::move(label),"",resetSection,"sgQuiet");
    }
    void paintScale(Canvas c,int x,int w)const{
        auto key=transformSection?"PlayerHumanSchlong":"PlayerSuccubusSchlong";
        if(auto* r=byKey(key))c.edit(buttonFor(key),x,229,w,37,*r,transformSection?"人类装备":"魅魔装备");
        if(!transformSection)if(auto* r=byKey("HenshinPenis"))c.edit(buttonFor(r->key),x,275,w,34,*r,"变身时切换装备");
        if(transformSection)c.draw("small",x,275,w,28,"两种形态分别选择装备，共用调整后的尺寸。");
        const bool can=scaleAvailable();
        c.divider(x,321,w-38,can?"尺寸与比例":pending?"读取装备中…":"请先选择可用的 TRX 装备");
        c.draw("option",x+w-36,315,36,32,"","",axisEnabled(0)||axisEnabled(1)?scaleBoth:-1,"sgReset");
        for(int i=0;i<2;++i){
            int y=359+i*118;
            auto* gate=byKey(gateKeys[i]);
            const int percent=axisValue(i);
            const bool enabled=axisEnabled(i);
            c.switchAt(scaleGate+i,x,y,166,i?"阴囊缩放":"阳根缩放",gate&&gate->toggleState.value_or(false),can&&gate&&!(gate->flags&1));
            c.draw("option",x+w-32,y,32,33,"","",enabled?scaleReset+i:-1,"sgReset");
            c.draw("range",x+32,y,w-67,95,"",panel46::sliderRangeText({},percent*.01,.25,3.,.01)+defaultMark(1,.25,3.),
                enabled?scaleID+i:-1,"sgTrx",scaleKeys[i]);
            if(enabled)c.draw("option",x+w-172,y,131,34,"","",firstScaleText+i,"sgTap");
            // The rail's top-left is transparent to pointer input. It never covers the switch.
            c.draw("option",x,y+44,30,31,"−","",enabled?scaleMinus+i*2:-1,"sgLess");
            c.draw("option",x+w-30,y+44,30,31,"＋","",enabled?scaleMinus+i*2+1:-1,"sgMore");
        }
        c.divider(x,461,w);
        if(!notice.empty())c.draw("small",x,577,w,23,psq::paneltext::Resolve(notice));
        tray(c,x,w,scaleCanUndo,axisEnabled(0)||axisEnabled(1),"重置尺寸");
    }
    void paintPreferences(Canvas c)const{
        const auto s=scarlet::get();
        constexpr int x=492,w=728;
        const bool sound=category==5;
        c.draw(sound?"potionArt":"transformArt",x,126,33,33,sound?"bottle":"shape");
        c.header(x+46,125,w-48,sound?"音效试听":"界面与操作");
        c.divider(x,163,w);
        if(sound){
            c.switchAt(soundMain,x,193,w,"菜单音效",s.audio);
            c.switchAt(soundHover,x,246,w,"悬停音效",s.hover,s.audio);
            c.draw("range",x,296,w,56,"音效音量",panel46::sliderRangeText({},s.volume,0,100,1)+"|1.0",s.audio?soundGain:-1,"sgVolume");
            c.divider(x,377,w,"绯夜回响");
            constexpr std::array cues{"打开","悬停","确认","返回","翻页","切换标签","关闭音效"};
            panel46::Grid grid{x,w,12,4};
            for(int i=0;i<7;i++)c.draw("option",grid.x(i%4),420+54*(i/4),grid.width(i%4),39,cues[i],"",s.audio&&s.volume?cueFirst+i:-1,"sgPlay");
        }else{
            c.switchAt(panelMotion,x,193,w,"界面动态效果",s.effects);
            c.switchAt(panelGlint,x,247,w,"纹章与星光",s.glints);
            c.switchAt(panelHints,x,301,w,"悬停提示",s.tips);
            c.divider(x,361,w,"滚轮操作");
            c.switchAt(panelReverse,x,400,w,"反转缩放滚轮",s.reverse);
            c.draw("option",x,448,w,37,"TRX 常规步长",std::format("{:.2f} ×",s.step*.01),panelStep,"sgChoice");
            constexpr std::array wheelName{"自动识别","机械滚轮","触控板"};
            c.draw("option",x,498,w,37,"滚轮类型",wheelName[s.wheel],wheelDevice,"sgChoice");
            c.draw("small",x,556,w,28,"Ctrl 精调 0.01    Shift 快调 0.10    右键/中键恢复 1.00");
        }
        tray(c,x,w,previousPrefs.has_value(),true);
    }
    std::string inkFeedback()const{
        std::string state,nodes;int limit;
        {std::scoped_lock guard(appearance22::jobsLock);state=appearance22::tattooStatus;nodes=appearance22::tattooNodes;limit=appearance22::bodySlotLimit;}
        if(!external33::HasNiOverride(nullptr))state="Missing";
        if(state=="Active")return nodes.empty()?psq::paneltext::Resolve("生效中"):psq::paneltext::Format("生效中 · {}",nodes);
        return psq::paneltext::Resolve("$PSQPanel_Ink"+state)+(state=="Full" && limit>=0?std::format(" (0/{})",limit):"");
    }
    std::string observedInk;
    const Row* gearUndo()const{
        if(tab!=1 || screen!=Screen::rows || sidebarClosed || transformSide!=TransformSide::part)return nullptr;
        const int g=transform47::gear50::partAt[transformPart];
        if(transformSection!=(g==3?1:0))return nullptr;
        if(g>=0)for(auto& row:rows)if(row.key=="GearUndo50" && row.slot==g)return &row;
        return nullptr;
    }
    int bellyIcon()const{
        const auto* design=byKey("Ink:design");
        const double index=design?design->sliderValue.value_or(0):0;
        return index>=1 && index<std::size(scarlet::designs)?int(index):0;
    }
    bool inkUndo()const{
        return std::any_of(rows.begin(),rows.end(),[&](auto& r){return r.key=="Ink:history" && r.slot==inkArea && r.settingsCategory==-10-tattooSection;});
    }
    bool inkReset()const{
        return std::any_of(rows.begin(),rows.end(),[&](auto& r){
            return r.slot==inkArea && !(r.flags&1) && (tattooSection?r.settingsCategory==tattooSection:r.key=="Ink:active"||r.key=="Ink:design");
        });
    }
    void inkTray(Canvas c,int x,int w)const{
        tray(c,x,w,!pending && inkUndo(),!pending && inkReset(),tattooSection?"重置本页":"关闭本部位");
    }
    static constexpr int toneHigh=350,toneLow=351;
    bool canSaveTone()const{
        if(screen!=Screen::rows || tab!=1 || sidebarClosed || transformSide!=TransformSide::tattoo || tattooSection!=2)return false;
        for(auto& row:rows)if(row.key=="Ink:active" && row.slot==inkArea)
            return !(row.flags&1) && row.toggleState.value_or(false);
        return false;
    }
    void paintEnergyInk(Canvas c,int x,int w)const{
        auto data=filtered();
        for(int i=0;i<int(data.size());i++){
            auto& row=*data[i];
            if(i<4)c.edit(rowId(i),x+(i%2)*(w/2+4),312+i/2*39,w/2-5,34,row);
            else c.edit(rowId(i),x,396+(i-4)*39,w,35,row);
        }
        c.draw("option",x,559,w/2-4,36,"当前配色设为满能量","",canSaveTone()?toneHigh:-1,"sgAction");
        c.draw("option",x+w/2+4,559,w/2-4,36,"当前配色设为低能量","",canSaveTone()?toneLow:-1,"sgAction");
        inkTray(c,x,w);
    }
    void paintInkPatterns(Canvas c,int x,int w) const{
        const auto data=filtered();
        auto at=[&](std::string_view key)->const Row*{
            for(auto* r:data)if(r->key==key)return r;return nullptr;
        };
        auto place=[&](std::string_view key,int ox,int top,int aw,std::string label={}){
            if(auto* r=at(key))c.edit(buttonFor(key),ox,top,aw,34,*r,label);
        };
        const int mark=inkArea?19+inkArea:bellyIcon();
        c.draw("sgMark",x+6,315,114,103,std::to_string(mark));
        place("Ink:active",x+136,316,w-136);
        if(auto* d=at("Ink:design")){
            c.draw("option",x+136,359,w-136,37,d->value,"",(d->flags&1)?-1:buttonFor(d->key),"sgSelector",d->key);
            c.draw("small",x+136,399,w-136,25,psq::paneltext::Format("腹部图案 · {} 款",std::size(scarlet::designs)-1));
        }else{
            if(auto* d=at("Ink:only"))c.draw("small",x+136,360,w-136,35,d->value);
            if(auto* d=at("Ink:compat"))c.draw("small",x+136,399,w-136,25,d->value);
        }
        c.divider(x,420,w);
        place("Ink:evolve",x,441,w/2-9);
        place("TattooTransformOnly",x+(inkArea?0:w/2),441,inkArea?w:w/2,"仅变身时显示");
        c.divider(x,477,w);
        place("Ink:all",x,495,w,"原版套组 · 身体／面部／双手／双脚");
        c.divider(x,529,w);
        if(auto* r=at("InkRefresh"))
            c.draw("option",x+w-132,550,132,36,r->label,"",(r->flags&1)?-1:buttonFor(r->key),"sgAction");
        c.draw("helpText",x,545,w-145,63,notice.empty()?psq::paneltext::Format("纹身状态 · {}",inkFeedback()):notice);
        inkTray(c,x,w);
    }
    void describeSheet(){
        std::string msg;
        if(tab==1){
            if(transformSide==TransformSide::tattoo)
                msg="腹部与身体各占一个身体覆层。面部、双手、双脚各自分配槽位。原版套组只开关后四个部位，保留各自配色。能量影响透明度时最低为 15%。";
            else if(scalePage())msg="将鼠标放在滑轨或数值上滚动。按住 Ctrl 细调，按住 Shift 快调，右键/中键恢复 1.00。人类和魅魔分别选择装备，主动调整后共用尺寸。关闭缩放会保留上次的设定。";
            else if(transformSide==TransformSide::part && transformPart==5)msg="为龙的龙角放在恶魔角中。头冠、耳饰、面纱与眼罩可分别设置。不同耳饰互斥，清空头饰保留恶魔角。";
            else if(transformSide==TransformSide::part)msg="胸甲、手套和鞋靴各选一款，为龙套装与其他服装列在一起。配套饰件随主件切换。龙角在头部的恶魔角中选择，其他头饰可以单独搭配。";
            else msg="手动变身按设置扣费，外部形态结束后的自动恢复免费。原有配件选项只影响人类形态的饰品。";
        }else if(tab==2)msg="每积累 50 点原料可领取一瓶，余量结转。浓缩按实际库存扣除原料。吸取效率为魅魔等级成长与吸取倍率的乘积，实际收益另受目标状态与能量上限影响。技能及属性吸取按等级自动结算。";
        else if(tab==3)msg="选择左侧眷属，再调整纹身和眼睛材质。外观不可用时请检查对应资源与 RaceMenu。解除关系需要再次确认。";
        else msg="设置跟随当前存档保存。音效试听使用绯夜回响的七个提示音。语言沿用安装时的选择。按 F1 可查看选中项说明。";
        selected={};selected.label="选项说明";helpReturn=screen;screen=Screen::help;notice=msg;focus=29;dirty=true;
    }
