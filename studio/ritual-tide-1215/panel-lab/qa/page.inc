struct Page {
    std::vector<Row> rows;
    int slot=-1;
    RE::FormID actor{};
    std::string member;
    void add(std::string key,std::string label,std::string value,int flags,std::string kind) {
        label=translate(std::move(label));value=translate(std::move(value));
        if(key=="SetHairColor")label="采用当前发色";
        if(key=="SetSkinColor")label="采用当前肤色";
        if(label.empty()){label=std::move(value);value.clear();}
        rows.push_back({std::move(key),std::move(kind),std::move(label),std::move(value),flags,slot,actor,member});
    }
    void toggle(const char* key,const char* label,bool on,int flags=0){
        add(key,label,on?"$PSQPanel_On":"$PSQPanel_Off",flags,"toggle");
        rows.back().toggleState=on;
    }
    void slider(const char* key,const char* label,float value,bool percent=false,int flags=0){add(key,label,std::string_view(key)=="DrainValueMultipliers"?std::format("{:.2f} ×",value):panel46::number(value)+(percent?"%":""),flags,"slider");rows.back().sliderValue=value;}
    void color(const char* key,const char* label,int rgb){add(key,label,std::format("#{:06X}",rgb&0xffffff),0,"color");}
    void header(std::string label){add("Header",std::move(label),"",1,"read");}
    void read(std::string label,std::string value){auto key=label.starts_with("$PSQ_Thrall")?label:"Read";add(key,std::move(label),std::move(value),1,"read");}
};
