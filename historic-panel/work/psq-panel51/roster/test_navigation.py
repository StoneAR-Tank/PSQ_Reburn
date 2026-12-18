"""Compile the production ticket guard, settings, tab branches and paint against a fake clock/movie."""
from pathlib import Path
import os
import subprocess
import sys
import tempfile

folder = Path(__file__).resolve().parent
native = folder.parent/'native'
work = folder.parents[1]
sys.path.insert(0, str(work/'psq-native-28-planner/tests'))
from test_outfit_catalog import compile_driver

if os.name == 'nt':
    os.environ['_CL_'] = (os.environ.get('_CL_', '') + ' /utf-8').strip()
movie = (native/'PanelMovie46.inc').read_text('utf8')
dispatch = (native/'TransformPanel47.inc').read_text('utf8')
settings_source = (native/'TransformView47.inc').read_text('utf8')
if '--generator' in sys.argv:
    sys.path.insert(0,str(folder.parent))
    from menu_timing import modify_dispatch, modify_movie, modify_settings
    old = work/'psq-panel48/native'
    movie = modify_movie((old/'PanelMovie46.inc').read_text('utf8'))
    dispatch = modify_dispatch((work/'psq-perf50/native/TransformPanel47.inc').read_text('utf8'))
    settings_source = modify_settings((old/'TransformView47.inc').read_text('utf8'))

def between(s,a,b):
    start = s.index(a)
    return s[start:s.index(b,start)]

prefix = r'''
#include <cassert>
#include <format>
#include <chrono>
#include <memory>
#include <utility>
#include <mutex>
#include "Panel46.h"
using namespace std::chrono_literals;
namespace RE {using FormID=unsigned; struct GViewport {int width{},height{};};}
namespace transform47 {
using Tag=int;
'''
guard = between(dispatch,'struct Row {','String Key(')
take = between(dispatch,'std::shared_ptr<Result> take(', 'void Bind(')
begin = between(dispatch,'    auto request=std::make_shared<Result>();','    int id=request->ticket;')
select = between(movie,'            if(id==90||id==91||id==93||id==94){','            if(!transform){Sound(state.choose')
fields = between(movie,'    std::shared_ptr<Snapshot> data;', '    Menu() {')
paint = between(movie,'    void Paint() {','    void Focus() {')
send = 'int send(Task task,const Row& row,double val,int tab,bool confirmed){\n'+begin+'return request->ticket;\n}\n'
stubs = r'''
}
#include "TransformView47.inc"
struct FakeClock {
 using time_point=std::chrono::steady_clock::time_point;
 inline static time_point tick{};
 static time_point now(){return tick;}
};
namespace SKSE::log {
std::vector<std::string> timings;
template<class... A>void info(std::format_string<A...> f,A&&... a){timings.push_back(std::format(f,std::forward<A>(a)...));}
void error(const char*){}
}
struct Snapshot {panel46::Report report;};
struct Value {
 Value(){} Value(int){} Value(double){} Value(const char*){} void PushBack(const Value&){}
};
struct Renderer {
 bool ok=true;
 void CreateArray(Value*){}
 void GetViewport(RE::GViewport* v){v->width=2560;v->height=1600;}
 bool Invoke(std::string path,void*,Value*,int n){
   assert(path=="_root.present"&&(n==3||n==4));FakeClock::tick+=7ms;return ok;
 }
};
struct Menu {
 using Clock=FakeClock;
 Renderer renderer;Renderer* uiMovie=&renderer;
 inline static int accepts=0;
 void Sound(panel46::Sound){++accepts;}
 void Close(){closing=true;}
'''
checks = r'''
};
int main(){
 using namespace transform47;
 auto complete=[](int id,bool error=false){
    edit(id,[&](auto& r){r.error=error;r.done=true;r.rows.push_back({"test","read","row","val",1});});
 };
 auto& log=SKSE::log::timings;
 Menu m;m.data=std::make_shared<Snapshot>();
 m.Paint();assert(log.empty());
 m.click(91);int abandoned=m.settings.pending;
 assert(m.transform==1&&IsDrawing(abandoned));
 m.Paint();assert(log.empty());
 FakeClock::tick+=300ms;
 m.click(93);int live=m.settings.pending;
 assert(m.transform==2&&live!=abandoned&&!Valid(nullptr,abandoned));
 complete(abandoned);assert(!take(abandoned)&&!m.settings.poll()&&IsDrawing(live));
 m.Paint();assert(log.empty());
 FakeClock::tick+=15ms;
 complete(live);assert(m.settings.poll()&&m.settings.rows.size()==1);
 m.Paint();assert(log.size()==1);
 assert(log.back().find("tab=2")!=std::string::npos);
 assert(log.back().find("result=ready")!=std::string::npos);
 assert(log.back().find("clickToPaintMs=29.0")!=std::string::npos);
 assert(log.back().find("paintMs=7.0")!=std::string::npos);
 m.Paint();assert(log.size()==1);
 // No tab switch while a click/slider mutation, a drop-down open, or help callback is pending.
 for(auto task:{Task::open,Task::commit,Task::info}){
   m.settings.request(task);int busy=m.settings.pending;const int oldAccepts=Menu::accepts;
   m.click(90);assert(m.transform==2&&m.settings.pending==busy&&Menu::accepts==oldAccepts&&!IsDrawing(busy));
   m.click(94);assert(m.transform==2&&m.settings.pending==busy);
   complete(busy,true);assert(m.settings.poll()&&m.settings.pending!=busy&&IsDrawing(m.settings.pending));
   int redraw=m.settings.pending;complete(redraw);assert(m.settings.poll());m.Paint();
 }
 assert(log.size()==1);
 m.click(94);int t=m.settings.pending;
 m.Paint();assert(log.size()==1);
 m.click(90);complete(t);m.Paint();assert(m.transform==0&&!m.settings.pending&&log.size()==1);
 // A dispatch error is still painted for the player, but must not look like a successful read.
 m.click(94);t=m.settings.pending;complete(t,true);assert(m.settings.poll());m.Paint();
 assert(log.size()==2&&log.back().find("tab=3")!=std::string::npos&&log.back().find("result=error")!=std::string::npos);
 m.Paint();assert(log.size()==2);
 // A successful empty draw must not inherit the previous error.
 m.click(93);t=m.settings.pending;edit(t,[](auto& r){r.done=true;});
 assert(m.settings.poll());m.Paint();assert(log.size()==3&&log.back().find("result=ready")!=std::string::npos&&log.back().find("rows=0")!=std::string::npos);
 m.click(91);t=m.settings.pending;complete(t);assert(m.settings.poll());
 m.renderer.ok=false;m.Paint();assert(m.closing&&log.size()==3);
}
'''
fixture = prefix+guard+take+send+stubs+fields+paint+'void click(int id){\n'+select+'}\n'+checks
with tempfile.TemporaryDirectory(dir=folder) as name:
    temp = Path(name)
    (temp/'TransformView47.inc').write_text(settings_source,'utf-8-sig')
    src=temp/'navigation.cpp'
    src.write_text(fixture, 'utf-8-sig')
    exe=temp/'navigation.exe'
    compile_driver(src,exe,[native])
    subprocess.run([str(exe)],check=True)
print('PASS pending/cancelled/late reads; protected opens, commits and help; home, pending, completed and renderer-failed paint; timing once at visible rows')
