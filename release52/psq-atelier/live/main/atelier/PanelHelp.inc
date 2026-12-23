// Use the installed movie's own rollover and rollout handlers. They own the
// fade and cancel it immediately on leave or repaint. No Papyrus timer.
    bool footerChecked{};
    void trimFooter(){
        if(footerChecked)return;
        Value keys;
        if(!uiMovie->GetVariable(&keys,"_root.sgGeneralKeys")||!keys.IsArray())return;
        footerChecked=true;
        if(keys.GetArraySize()!=6)return;
        Value pair,key,esc;
        if(!keys.GetElement(4,&pair)||!pair.IsArray()||!pair.GetElement(0,&key)||!key.IsString()||
           std::string_view(key.GetString())!="F1"||!keys.GetElement(5,&esc)||!esc.IsArray())return;
        if(keys.SetElement(4,esc)&&!keys.SetArraySize(5))keys.SetElement(4,pair);
    }
    std::string describeOp(const panel46::Op& op)const{
        const auto& a=op.a;
        const auto& k=op.key;
        if(op.id==92 || op.role=="close")return "关闭魅魔菜单。";
        if(op.kind=="tab"){
            switch(op.id){
                case 90:return "查看魅魔等级、能量和已学会的能力。";
                case 91:return "选择变身后的装备、身形、皮肤和纹身。";
                case 93:return "调整吸取方式、能量收益和药剂。";
                case 94:return "查看眷属，调整眷属外观。魅魔达到 7 级后开放。";
                case 95:return "调整热键、界面显示和音效。";
            }
        }
        if(a=="纹身"||a=="图案与显示")return "选择全身进化、腹部进化或固定图案。全身进化会覆盖其他所有 PSQ 纹身。";
        if(a=="颜色与发光")return "选择部位，再调整纹身的颜色、透明度和亮度。";
        if(a=="能量变化")return "设定能量充足和不足时的颜色与亮度。";
        if(a=="方案")return "选择纹身图案，并决定是否随等级进化。";
        if(a=="部位设置")return "选择变身时各个部位穿戴的装备。";
        if(a=="变身加成")return "查看和调整魅魔形态的属性加成。";
        if(a=="进阶设置")return "调整变身过程和外观细节。";
        if(a=="全身进化"||a=="全身进化（默认）"||a=="启用全身进化")
            return "全身进化会覆盖其他所有 PSQ 纹身。仅在变身时显示，关闭后恢复各部位设置。";
        if(a=="腹部进化"||a=="启用腹部进化")return "腹纹会随等级变化，其他部位仍可单独设置。";
        if(a.starts_with("固定 · ")||a=="启用固定图案")return "保持选中的腹部图案，升级时不会更换。";
        if(a=="逐纹流光")return "让光沿着纹路流动。关闭后仍会显示纹身。";
        if(a=="仅变身时显示"||a=="所有部位仅变身时显示")return "开启后，恢复人类形态时会隐藏 PSQ 纹身。";
        if(a=="同时启用身体、面部、双手和双脚")return "一次切换四处独立纹身，不改变腹部图案和配色。";
        if(a=="基础颜色")return "选择纹身本身的颜色。发出的光可以单独设置。";
        if(a=="发光模式")return "可关闭发光，让光跟随纹身颜色，或单独选择光的颜色。";
        if(a=="不透明度")return "数值越低，皮肤透过纹路越明显。";
        if(a=="发光强度")return "数值越高，纹路越亮。";
        if(a=="发光颜色")return "只改变纹路发出的光，保留基础颜色。";
        if(a.starts_with("随能量"))return "根据当前能量，在低能量与满能量的外观之间逐渐变化。";
        if(a.starts_with("当前配色设为"))return "将现在的纹身和发光颜色保存为这一档的配色。";
        if(a=="刷新纹身")return "重新显示已选的纹身。换装或升级后图案没变时可以试试。";
        if(a=="修复纹身")return "重新检查 PSQ 纹身的位置。刷新后仍然看不见时使用。";
        if(a=="选项说明")return "查看这一页的使用说明。";
        if(a=="撤销")return "撤销最近一次可恢复的调整。";
        if(a=="重置图案")return "关闭当前部位，并恢复默认图案。";
        if(a=="重置本页")return "恢复当前部位在本页的默认设置。";
        if(a=="悬停提示")return "鼠标停留片刻后显示按钮说明。";
        if(op.role=="sgFold")return "展开或收起右侧设置。";
        if(!transform){
            if(auto choice=panel46::choiceForButton(op.id)){
                const auto& offer=panel46::offers[choice-1];
                return std::format("花费 {} 点魅魔能量，{}增加 {}。点击后可确认。",offer.cost,offer.name,offer.gain);
            }
            if(op.kind=="spellNode"||op.kind=="spellIcon")return "查看能力效果和学习条件。";
        }
        if(op.kind=="range")return "拖动滑块或滚动鼠标滚轮调整数值。";
        if(op.role=="sgColor"||op.kind=="paletteChip")return "点击选择颜色。";
        if(op.role=="sgPlay")return "试听这一项提示音。";
        if(a.empty()||a.starts_with("$")||a.size()>84)return {};
        if(op.kind=="tab")return "查看「"+a+"」的设置。";
        if(op.role.starts_with("sgSwitch")||op.role.starts_with("toggle"))
            return std::string(op.role.ends_with("On")?"点击关闭「":"点击开启「")+a+"」。";
        if(op.role=="sgChoice"||op.role=="sgSelector")return "点击查看可选的"+a+"。";
        if(k.starts_with("list:choice:"))return "选择「"+a+"」。";
        if(a=="返回")return "返回上一页。";
        return {};
    }
    void describeButton(int id){
        if(!scarlet::get().tips)return;
        const auto pos=std::find_if(previousRows.begin(),previousRows.end(),[&](const auto& o){
            return o.id==id&&panel46::controlKind(o.kind);
        });
        if(pos==previousRows.end())return;
        auto help=describeOp(*pos);
        if(!help.empty()){
            Value arg(help.c_str());
            if(!uiMovie->Invoke("_root.uxShowTip",nullptr,&arg,1))return;
        }
        // Also delay existing long-label hints. Shift into the footer so
        // the hint cannot cover the button or steal its hover.
        Value hint,since,y,scale;
        if(!uiMovie->GetVariable(&hint,"_root.uxHint")||(!hint.IsDisplayObject()&&!hint.IsObject()))return;
        if(hint.GetMember("since",&since)&&since.IsNumber())
            hint.SetMember("since",Value(since.GetNumber()+510.0));
        if(hint.GetMember("_y",&y)&&y.IsNumber()&&hint.GetMember("_yscale",&scale)&&scale.IsNumber())
            hint.SetMember("_y",Value(y.GetNumber()+.60*scale.GetNumber()));
    }
