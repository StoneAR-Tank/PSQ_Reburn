static constexpr int rosterRefresh=302;
    void paintRoster(Canvas c) const {
        constexpr int x=491,w=727;
        c.leather(27,413);c.panel(452,800);
        c.draw("sgTitleCenter",52,137,362,36,"我的魅魔眷属");
        c.draw("sgRule",74,193,318,22);
        auto overview=[&](std::string_view key)->std::string{
            for(const auto& r:rows)if(r.key==key && r.slot==-1)return r.value;
            return {};
        };
        if(!rosterDetail() && overview("$PSQ_ThrallCapacity")=="0 / 0"){
            c.header(x,139,w,"眷属契约");
            c.divider(x,188,w);
            c.draw("centerSmall",x,284,w,44,psq::localization::Display("魅魔等级达到 7 级后解锁眷属功能。","Thralls unlock at succubus level 7.","魅魔レベル7で眷属が解放されます。","魅魔等級達到 7 級後解鎖眷屬功能。","서큐버스 레벨 7에 권속 기능이 해금됩니다."));
            return;
        }
        if(!rosterDetail()){
            c.draw("row",64,230,341,32,"眷属数量／容量",overview("$PSQ_ThrallCapacity"));
            c.draw("centerSmall",53,277,358,28,"7 级 1 名，8 级 2 名，9 级 3 名，10 级 4 名");
            int y=318;
            for(int i=0;i<4;++i){
                auto it=std::find_if(rows.begin(),rows.end(),[i](const Row& r){return r.slot==i && r.owner;});
                if(it==rows.end())continue;
                std::string level,life;
                for(const auto& r:rows)if(r.slot==i){
                    if(r.key=="$PSQ_ThrallLevel")level="Lv. "+r.value;
                    if(r.key=="$PSQ_ThrallStatus")
                        life=r.value==transform47::translate("$PSQ_ThrallDead")?
                            psq::localization::Display("已故","Dead","死亡","已故","사망"):psq::paneltext::Resolve(r.value);
                }
                if(!life.empty())level=life+"  "+level;
                c.draw("option",60,y,346,44,it->member,level,61+i,i==memberSlot?"selected":"sgMember","thrall:"+std::to_string(it->owner));
                y+=52;
            }
            if(y==318 && !pending)c.draw("centerSmall",50,378,370,31,"尚未缔结眷属契约");
            c.draw("option",62,550,344,39,"刷新眷属信息","",rosterRefresh,"sgAction");
            c.draw("centerSmall",48,612,370,28,"保留原种族，不会自动加入随从队伍。");
        }
        const auto data=filtered();
        if(rosterDetail()){
            c.header(x,128,w,"技能明细");
            int i=0;
            for(int j=0;j<int(data.size());++j){
                auto& r=*data[j];
                if(r.key=="ThrallSkillsBack")c.draw("option",65,555,339,38,"返回眷属信息","‹",rowId(j));
                else if(r.key=="Header"){
                    if(!r.member.empty())c.draw("centerSmall",60,266,340,32,r.member);
                }else{
                    if(r.key=="$PSQ_ThrallSkillRate"){c.draw("row",70,347,325,30,r.label,r.value);continue;}
                    c.draw("row",x+i/10*376,185+(i%10)*40,336,26,r.label,r.value);++i;
                }
            }
            return;
        }
        if(memberSlot<0 || data.empty()){
            c.header(x,139,w,"眷属契约");
            c.divider(x,188,w);
            c.draw("helpText",x,240,w,145,pending?"正在读取眷属名册…":transform47::translate("$PSQ_ThrallInfo"));
            c.draw("small",x,427,w,34,"选择左侧眷属，可查看状态并更换纹身和眼睛材质。");
            if(!notice.empty())c.draw("helpText",x,485,w,101,notice);
            tray(c,x,w,false,false);
            return;
        }
        auto valueOf=[&](std::string_view key)->std::string{
            for(auto* r:data)if(r->key==key)return r->value;
            return {};
        };
        c.draw("transformArt",x,127,40,37,"crown");
        c.header(x+51,126,298,data.front()->member);
        c.draw("small",x+355,133,370,28,psq::paneltext::Resolve(valueOf("$PSQ_ThrallRace"))+"    Lv. "+valueOf("$PSQ_ThrallLevel")+"    "+psq::paneltext::Resolve(valueOf("$PSQ_ThrallStatus")));
        c.divider(x,162,w);
        constexpr std::array stats{"$PSQ_ThrallHealth","$PSQ_ThrallMagicka","$PSQ_ThrallStamina"};
        constexpr std::array labels{"生命","法力","耐力"};
        for(int i=0;i<3;++i)c.draw("sgPool",x+i*247,192,222,40,labels[i],valueOf(stats[i]));
        c.divider(x,248,w,"眷属外观");
        for(int i=0;i<int(data.size());++i){
            const auto& r=*data[i];
            bool mark=r.key.starts_with("ThrallTattoo"),eye=r.key.starts_with("ThrallEyes");
            if(mark || eye){
                int y=mark?305:365;
                if(eye)c.draw("transformArt",x+19,y,43,41,"eye");
                else if(const int pattern=markId(r.value))
                    c.draw("sgMark",x+15,y-6,51,51,std::to_string(pattern));
                c.edit(rowId(i),x+80,y,w-94,38,r,eye?"眼睛材质":"眷属纹身");
                c.out.back().key+=":"+std::to_string(r.owner);
            }
            int act=r.key.starts_with("ThrallSkillDetails")?0:r.key.starts_with("ThrallRecall")?1:r.key.starts_with("ThrallRelease")?2:-1;
            if(act>=0)c.draw("option",x+act*246,551,232,37,act==0?"查看全部技能":act==1?"召回眷属":"解除眷属关系","",(r.flags&1)?-1:rowId(i),act==2?"danger":"sgAction",r.key+":"+std::to_string(r.owner));
        }
        c.divider(x,451,w,"眷属信息");
        c.draw("row",x,496,345,26,"成为眷属时长",valueOf("$PSQ_ThrallJoined"));
        c.draw("row",x+377,496,345,26,"技能成长加速",valueOf("$PSQ_ThrallSkillRate"));
        if(!notice.empty())c.draw("helpText",x,595,w,57,notice);
        else tray(c,x,w,false,false);
    }
    void paintOther(Canvas c) const{
        const std::array<const char*,6> names{"能量条","视觉设置","互动与飞行",panelKeys::title(),"界面与操作","音效试听"};
        constexpr int x=492,w=727;
        c.leather(27,413);c.panel(452,800);
        c.draw("sgTitleCenter",67,137,332,37,"其他设置");
        c.draw("sgRule",80,183,302,23);
        for(int i=0;i<6;++i)c.draw("option",62,225+i*65,342,43,names[i],"",i,i==category?"selected":"sgSection");
        if(prefPage()){paintPreferences(c);return;}
        c.header(x,125,w,names[category]);
        c.divider(x,163,w);
        if(category==3){
            for(int i=0;i<panelKeys::count;++i)c.draw("option",x,194+67*i,w,43,panelKeys::label(i),panelKeys::capture==i?"等待按键…":panelKeys::name(i),130+i,"sgPlain");
            c.draw("helpText",x,496,w,86,notice.empty()?"选择一项后按下键盘按键。Delete 解除绑定，Esc 取消。":notice);
        }else{
            auto items=filtered();
            const int total=int(items.size());
            int count=std::clamp(total-sheet*perSheet,0,perSheet);
            const bool wide=count<=10;
            const int split=wide?10:(count+1)/2;
            int step=wide?42:34;
            if(category==0 && count==16)step=42;
            for(int i=0;i<count;++i){
                const auto& r=*items[sheet*perSheet+i];
                int ox=x+i/split*375,top=186+(i%split)*step,width=wide?w:348;
                if(r.key=="Header"){c.divider(ox,top+4,width,r.label);continue;}
                if(r.key=="FlightInfo"){c.draw("small",ox,top+6,width,30,r.label);continue;}
                if(r.key=="HotkeyNightEye"){
                    c.draw("option",ox,top,width,step-5,"夜视热键",panelKeys::name(0),130,"sgPlain");
                    continue;
                }
#if !defined(PSQ_TARGET_OSTIM)
                if(r.key=="AutoGenderSwitch"){
                    c.switchAt(rowId(i),ox,top,width,"扶她视为男性 · SexLab",r.toggleState.value_or(false),!(r.flags&1));
                    continue;
                }
#endif // PSQ_TARGET_OSTIM
                if(r.key=="EnergyBarDisplay"){
                    int left=ox;
                    for(int j=0;j<3;++j){
                        auto name=transform47::translate(energyStyles[j]);
                        c.draw("option",left,top,width/3-5,31,name,"",(r.flags&1)?-1:energyStyleFirst+j,r.value==name?"selected":"sgSection");
                        left+=width/3;
                    }
                    continue;
                }
                c.edit(rowId(i),ox,top,width,step-5,r);
            }
            if(category==1 && total && !notice.empty())c.draw("small",x,354,w,33,notice);
            if(!total)c.draw("small",x,220,w,32,pending?"正在读取存档设置…":notice.empty()?"当前没有可用设置。":notice);
            if(total>perSheet){
                if(sheet)c.draw("option",x,607,135,35,"上一页","‹",24);
                if((sheet+1)*perSheet<total)c.draw("option",x+w-135,607,135,35,"下一页","›",25);
            }
        }
        if(category==3 || int(filtered().size())<=perSheet)tray(c,x,w,false,false);
    }
