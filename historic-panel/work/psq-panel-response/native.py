from pathlib import Path
d=Path.home()/'TOOLS_ROOT/psq04-build/source/native';bk=Path(__file__).parent/'before';bk.mkdir(exist_ok=True)
def edit(n,replacements):
 p=d/n;s=p.read_text('utf8');(bk/n).write_bytes(p.read_bytes())
 for a,b in replacements:
  assert s.count(a)==1,a
  s=s.replace(a,b)
 p.write_text(s,'utf8')
edit('TransformView47.inc',[
('int memberSlot=-1;', 'int memberSlot=-1; RE::FormID memberOwner=0; bool deferDraw=false;'),
('tab=section;memberSlot=-1;', 'tab=section;memberSlot=-1;memberOwner=0;deferDraw=true;'),
('focus=category;request(Task::draw);}', 'focus=category;dirty=true;}'),
('void leave(){if(pending)', 'void leave(){deferDraw=false;if(pending)'),
('if(!pending)return false;', 'if(deferDraw){deferDraw=false;request(Task::draw);return false;}\n        if(!pending)return false;'),
('pending=0;writing=false;dirty=true;', '''pending=0;writing=false;dirty=true;
        if(r->task==Task::commit)SKSE::log::info("[PSQ-PERF] panel.write ticket={} key={} status={} requestToReplyMs={:.1f}",r->ticket,r->key,r->error?"error":"ack",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-r->drawRequested).count());'''),
('rows=std::move(r->rows);','''if(tab==3){
                auto detail=std::find_if(r->rows.begin(),r->rows.end(),[](const Row& row){return row.key=="ThrallSkillsBack";});
                if(detail!=r->rows.end() && (memberSlot<0 || detail->slot!=memberSlot || !memberOwner || detail->owner!=memberOwner))return true;
                if(detail==r->rows.end() && memberSlot>=0 && std::none_of(r->rows.begin(),r->rows.end(),[&](const Row& row){return row.slot==memberSlot && row.owner==memberOwner;})){memberSlot=-1;memberOwner=0;}
            }
            rows=std::move(r->rows);'''),
('if(pending)return Sound::silent;', '''if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !rosterDetail() && !writing){
            auto slot=id-61;auto it=std::find_if(rows.begin(),rows.end(),[&](const Row& row){return row.slot==slot&&row.owner;});
            if(slot>=0 && it==rows.end())return Sound::silent;
            if(pending && !transform47::IsDrawing(pending)){transform47::Cancel(pending);pending=0;}
            memberSlot=slot;memberOwner=slot>=0?it->owner:0;selected={};sheet=0;focus=id;notice.clear();dirty=true;return Sound::accept;
        }
        if(pending||deferDraw)return Sound::silent;'''),
('        if(tab==3 && screen==Screen::rows && id>=60 && id<=64 && !rosterDetail()){memberSlot=id-61;sheet=0;return Sound::accept;}',''),
('if(!pending && !lastDrawFailed','if(!pending && !deferDraw && !lastDrawFailed'),
('if(pending&&!rows.empty())','if(deferDraw || (pending&&!rows.empty()))'),
('std::to_string(hi>lo?(n-lo)/(hi-lo):0),41+i*3','std::to_string(hi>lo?(n-lo)/(hi-lo):0)+"|"+std::to_string(lo)+"|"+std::to_string(hi)+"|"+std::to_string(channels==3?1.:dialog.step>0?dialog.step:1.),41+i*3')])
edit('PanelMovie46.inc',[
('if(timingTab && transform && !settings.pending)','if(timingTab && transform && !settings.pending && !settings.deferDraw)'),
('        int click=Mouse','''        int press=Mouse("_root.pressID");
        if(press>=0)SKSE::log::info("[PSQ-PERF] panel.feedback tab={} button={} pressToVisualUpdateMs={}",transform,press,Mouse("_root.feedbackMs"));
        int click=Mouse'''),
('if(known(hover)&&hover!=focus){pointer(hover);if(click<0)Sound(panel46::Sound::focus);}', 'if(known(hover)&&hover!=focus){pointer(hover);if(click<0 && (hover>=90 && hover<=95))Sound(panel46::Sound::focus);}'),
('if(transform && settings.pending && !transform47::IsDrawing(settings.pending))return;', 'if(transform && settings.writing)return;'),
('if(click>=0)activate(click,true);','''if(click>=0){
            auto activated=Clock::now();activate(click,true);
            SKSE::log::info("[PSQ-PERF] panel.click button={} tab={} ticket={} dispatchMs={:.2f}",click,transform,transform?settings.pending:0,std::chrono::duration<double,std::milli>(Clock::now()-activated).count());
        }''')])
edit('PanelPurchase59.inc',[('int ticket,choice;', 'int ticket,choice;std::chrono::steady_clock::time_point sent=std::chrono::steady_clock::now();'),('[t=ticket,c=choice,v=result.IsInt()', '[t=ticket,c=choice,start=sent,v=result.IsInt()'),('current->purchase=0;current->purchaseChanged=true;', '''SKSE::log::info("[PSQ-PERF] panel.upgrade ticket={} choice={} result={} requestToReplyMs={:.1f}",t,c,v,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
            current->purchase=0;current->purchaseChanged=true;''')])
