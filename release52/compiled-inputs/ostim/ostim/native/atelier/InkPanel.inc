// The scheme decides visibility. Never display dormant per-area flags as
// active alongside the evolving set. Styling still uses the original rows.
    void paintInkPatterns(Canvas c,int x,int w)const{
        auto data=filtered();
        auto at=[&](std::string_view k)->const Row*{
            for(auto* r:data)if(r->key==k)return r;
            return nullptr;
        };
        auto place=[&](std::string_view k,int y,std::string label){
            if(auto* r=at(k))c.edit(buttonFor(k),x,y,w,34,*r,std::move(label));
        };
        const auto* choice=byKey("Ink:design");
        const bool full=choice&&choice->member=="full";
        const bool linked=full&&inkOn(0);
        const bool belly=choice&&choice->member=="belly";
        if(linked){
            c.draw("centerSmall",x,224,w,25,"变身时显示   ·   随魅魔等级成长");
        }else{
            panel46::Grid nav{x,w,6,5};
            for(int i=0;i<5;++i)
                c.draw("tab",nav.x(i),222,nav.width(i),32,transform47::ink50::areas[i],
                       i==inkArea?"active":"",inkAreaFirst+i,"sgSub");
        }
        if(!inkArea&&choice){
            c.draw("option",x,270,w,39,choice->value,"",(choice->flags&1)?-1:buttonFor(choice->key),
                   "sgSelector",choice->key);
            place("Ink:active",317,full?"启用全身进化":belly?"启用腹部进化":"启用固定图案");
            if(full){
                c.draw("helpText",x,365,w,29,"开启全身进化会覆盖其他所有 PSQ 纹身。");
                c.draw("small",x,397,w,25,"关闭后恢复各部位设置，不影响其他模组的纹身。");
                c.draw("small",x,428,w,26,"1 级身体纹身     2 级增加手纹     3 级增加面纹");
                if(linked)place("Ink:evolve",472,"逐纹流光");
                else c.draw("centerSmall",x,476,w,26,"尚未启用全身进化，当前按部位显示");
            }else{
                c.draw("small",x,363,w,28,belly?"只有腹纹随等级变化，其他部位可单独搭配。":"图案不随等级变化，可与其他部位搭配。");
                place("TattooTransformOnly",405,"仅变身时显示");
                place("Ink:all",455,"同时启用身体、面部、双手和双脚");
            }
        }else if(inkArea&&!linked){
            place("Ink:active",278,std::string("显示")+transform47::ink50::areas[inkArea]+"纹身");
            c.draw("small",x,330,w,26,"可在颜色与发光中单独调整这个部位。");
            c.draw("small",x,365,w,26,"开启全身进化后，此处的设置将暂时停用。");
            place("TattooTransformOnly",405,"所有部位仅变身时显示");
            place("Ink:all",455,"同时启用身体、面部、双手和双脚");
        }
        c.divider(x,512,w);
        c.draw("helpText",x,548,w-235,47,notice.empty()?inkFeedback():notice);
        auto action=[&](const char* key,int off,const char* name){
            if(auto* r=at(key))c.draw("option",x+w-off,544,104,38,name,"",(r->flags&1)?-1:buttonFor(key),"sgAction",key);
        };
        action("InkRefresh",219,"刷新纹身");
        action("InkRepair",104,"修复纹身");
        inkTray(c,x,w);
    }
