Task PlayerSlot(Job& j,PaintPass40& pass,bool show,bool ube,bool female,std::string& node,String& committed,String& observed){
    Overlay layer{{j,pass},"Body [Ovl6]","PSQ_DragonbornTattoo",true};
    if((co_await layer.getInt("PSQ_DragonbornTattoo_Active")).GetSInt()==1){
        auto old=co_await layer.read(attributes[0]);
        co_await layer.release(OwnsTattooTexture(nullptr,old.GetString()));
    }
    layer.prefix="PSQ_PlayerTattoo";
    auto stored=co_await layer.getString("PSQ_PlayerTattoo_Node");
    layer.node=stored.GetString();
    int limit=show?(co_await pass.global("NiOverride","GetNumBodyOverlays")).GetSInt():0;
    if(!layer.node.empty()){
        int slot=(co_await layer.getInt("PSQ_PlayerTattoo_Slot",psq::tattoo::fallbackPlayerSlot(layer.node))).GetSInt();
        layer.female=psq::tattoo::receiptFemale((co_await layer.getInt("PSQ_PlayerTattoo_Female",0)).GetSInt());
        bool active=(co_await layer.getInt("PSQ_PlayerTattoo_Active")).GetSInt()==1;
        if(active){
            bool same=show && layer.female==female && slot>=0 && slot<limit && (slot!=5 || ube) &&
                      layer.node==std::format("Body [Ovl{}]",slot);
            auto saved=co_await layer.getString("PSQ_PlayerTattoo_Texture");
            auto live=co_await layer.read(attributes[0]);
            bool owned=!saved.GetString().empty() && psq::tattoo::sameTexture(live.GetString(),saved.GetString());
            if(!owned){
                // A save may fall between writing the texture and committing
                // its receipt. Recognize only the exact recorded replacement.
                auto pending=co_await layer.getString("PSQ_PlayerTattoo_PendingTexture");
                owned=!pending.GetString().empty() && psq::tattoo::sameTexture(live.GetString(),pending.GetString());
                if(same && owned){
                    // Commit the observed pending change before a different new
                    // selection can replace the journal entry.
                    saved=pending;
                    co_await layer.setString("PSQ_PlayerTattoo_Texture",String(saved.GetString()));
                }
            }
            if(same && owned){
                if(!pass.hasNode(layer.node))co_return 0; // Covered gear does not revoke ownership.
                node=layer.node;committed=String(saved.GetString());observed=String(live.GetString());co_return 1;}
            co_await layer.release(owned);
        }
    }
    // With no recorded slot these fields are inert. Forced refresh and
    // invalidated/load passes also clean partial receipts from old saves.
    if(!layer.node.empty() || (!show && (j.option || !j.flag("TattooPresentationValid")))){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_Node");
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_Texture");
        co_await layer.unset("UnsetStringValue","PSQ_PlayerTattoo_PendingTexture");
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Female");
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Slot");
    }
    layer.female=female;
    for(int i=0;i<limit;++i){
        if(i==5 && !ube)continue;
        layer.node=std::format("Body [Ovl{}]",i);
        if(!pass.hasNode(layer.node))continue;
        if(!(co_await layer.freeSlot("Body",i)))continue;
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.setString("PSQ_PlayerTattoo_Node",String(layer.node));
        co_await layer.setInt("PSQ_PlayerTattoo_Slot",i);
        co_await layer.setInt("PSQ_PlayerTattoo_Female",psq::tattoo::receiptSex(female));
        co_await layer.unset("UnsetIntValue","PSQ_PlayerTattoo_Deferred");
        j.field("TattooPresentationNeedsApply").SetBool(true);
        node=layer.node;co_return 1;
    }
    if(show){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        co_await layer.setInt("PSQ_PlayerTattoo_Deferred",1);
    }
    co_return 0;
}
