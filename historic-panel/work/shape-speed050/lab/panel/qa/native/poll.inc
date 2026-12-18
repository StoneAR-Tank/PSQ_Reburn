    bool rosterDetail() const {return std::any_of(rows.begin(),rows.end(),[](const Row& r){return r.key=="ThrallSkillsBack";});}
    bool hasMember(int slot) const {return std::any_of(rows.begin(),rows.end(),[&](const Row& r){return r.slot==slot && r.owner;});}
    void enter(Task t=Task::draw){
        if(t==Task::draw && tab==4 && otherPage){
            rows=*otherPage;lastDrawFailed=false;dirty=true;return;
        }
            if(tab==3 && !rosterDetail()){
                if(memberSlot>=0 && !hasMember(memberSlot)){memberSlot=-1;memberOwner=0;}
                if(rosterSummary && memberPage){
                    if(transform47::roster50::merge(rows,*memberPage))rosterSummary=false;
                    else memberPage.reset();
                }
                if(memberSlot<0)for(const auto& row:rows)if(row.slot>=0 && row.slot<4 && row.owner){
                    memberSlot=row.slot;memberOwner=row.owner;focus=61+memberSlot;break;
                }
                if(rosterSummary && memberSlot>=0)request(Task::draw);
            }

    }
#define PSQ_HAS_ROSTER_BEFORE
    void before(){
            if(tab==3 && rosterSummary && memberSlot<0){
                for(auto& row:rows)if(row.slot>=0 && row.owner){
                    memberSlot=row.slot;memberOwner=row.owner;focus=61+memberSlot;request(Task::draw);break;
                }
            }

    }
