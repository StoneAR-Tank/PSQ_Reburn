    Task freeSlot(const char* area,int slot){
        auto stored=co_await read(attributes[0]);
        if(!EmptyTexture(stored.GetString()))co_return 0;
        auto diffuse=co_await pass.global("NiOverride","GetNodePropertyString",j.ref(),false,String(node),9,0);
        if(!EmptyTexture(diffuse.GetString()))co_return 0;
        if((co_await has({6,-1,Kind::texture})).GetBool()) {
            auto txst=co_await pass.global("NiOverride","GetNodeOverrideTextureSet",j.ref(),female,String(node),6,-1);
            if(txst.IsObject() && txst.GetObject())co_return 0;
        }
        if(external33::PluginLoaded(nullptr,"SlaveTats.esp")){
            try {
                auto match=co_await pass.global("SlaveTats","get_applied_tattoo_in_slot",j.actor,String(area),slot);
                if(match.IsInt() && psq::tattoo::reservedSlot(match.GetSInt()))co_return 0;
            }catch(const Job::DispatchRejected&){
                // The optional catalog did not answer. Both diffuse checks
                // and the explicit TextureSet check above still protect the slot.
            }
        }
        co_return 1;
    }
    Task release(bool owned,const char* legacyActive=nullptr){
        PaintPass40::Scope phase(pass,PaintPhase40::write);
        if(owned)j.field("TattooPresentationNeedsApply").SetBool(true);
        // Diffuse is also the ownership marker. Restore it last so a model
        // reset after any style write can resume from the intact receipt.
        if(owned)for(size_t remaining=std::size(attributes);remaining>0;--remaining){
            const auto a=attributes[remaining-1];
            auto key=prefix+"_"+std::to_string(a.key);
            auto v=a.kind==Kind::texture?Text(String(psq::tattoo::blankTexture)):
                a.kind==Kind::color?Color(a.key==7?-1:0):Amount(0);
            if((co_await getInt(key+"_Present")).GetSInt()==1){
                if(a.kind==Kind::texture){
                    auto old=co_await getString(key);
                    if(!old.GetString().empty())v=old;
                }
                else if(a.kind==Kind::color)v=co_await getInt(key);
                else v=co_await pass.global("StorageUtil","GetFloatValue",j.form(),String(key),0.f);
            }
            co_await write(a,v);
        }
        // Keep receipts until every original value has been restored.
        co_await unset("UnsetIntValue",legacyActive?std::string(legacyActive):prefix+"_Active");
        for(const auto a:attributes){
            auto key=prefix+"_"+std::to_string(a.key);
            co_await unset("UnsetIntValue",key+"_Present");
            co_await unset(a.kind==Kind::texture?"UnsetStringValue":a.kind==Kind::color?"UnsetIntValue":"UnsetFloatValue",key);
        }
        co_return owned;
    }
    Task drawBuiltin(bool show,String texture,int glow,float ratio,const char* area,int slot){
        bool active=(co_await getInt(prefix+"_Active")).GetSInt()==1;
        if(active){
            // Older builtin layers always used the female override table.
            const bool oldFemale=psq::tattoo::receiptFemale((co_await getInt(prefix+"_Sex",1)).GetSInt());
            if(oldFemale!=female || !show){
                const bool desiredFemale=female;
                female=oldFemale;
                const int released=co_await draw(false,texture,glow,ratio);
                female=desiredFemale;
                if(!show)co_return released;
                active=false;
            }
        }
        if(!show)co_return 0;
        if(!pass.hasNode(node))co_return -2;
        auto current=co_await read(attributes[0]);
        if(active && !psq::tattoo::sameTexture(current.GetString(),texture)){
            // Another writer acquired the slot. Dispose only of PSQ's receipt.
            co_await release(false);
            active=false;
        }
        if(active)co_return co_await draw(true,texture,glow,ratio,&texture,true);
        if(!(co_await freeSlot(area,slot)))co_return -3;
        co_await setInt(prefix+"_Sex",psq::tattoo::receiptSex(female));
        const String empty;
        co_return co_await draw(true,texture,glow,ratio,&empty);
    }