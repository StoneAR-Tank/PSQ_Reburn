from pathlib import Path
d=Path.home()/'TOOLS_ROOT/psq04-build/source/native';p=d/'PanelMovie46.inc';s=p.read_text('utf8')
s=s.replace('bool timingTab{};', '''bool timingTab{};
    Clock::time_point clickStarted{};
    int measuredButton=-1;
    bool measuredPurchase=false;''')
s=s.replace('auto activated=Clock::now();activate(click,true);','''auto activated=Clock::now();
            Value age;uiMovie->Invoke("_root.releasedAgo",&age,nullptr,0);
            activate(click,true);
            if((settings.pending || settings.deferDraw || (click==73 && previousChoice)) && measuredButton<0){
                measuredButton=click;measuredPurchase=click==73 && previousChoice;
                clickStarted=activated-std::chrono::milliseconds(age.IsNumber()?(std::max)(0,int(age.GetNumber())):0);
            }''')
s=s.replace('if(!closing)Animate();','''if(measuredButton>=0 && !settings.pending && !settings.deferDraw){
            bool ready=true;
            if(measuredPurchase){std::scoped_lock lock(mutex);ready=data->purchase==0;}
            if(ready){
                SKSE::log::info("[PSQ-PERF] panel.result button={} tab={} releaseToResultPaintMs={:.1f}",measuredButton,transform,std::chrono::duration<double,std::milli>(Clock::now()-clickStarted).count());
                measuredButton=-1;measuredPurchase=false;
            }
        }
        if(!closing)Animate();''')
s=s.replace('if(transform)settings.leave();','if(transform){settings.leave();if(!measuredPurchase)measuredButton=-1;}')
p.write_text(s,'utf8')
