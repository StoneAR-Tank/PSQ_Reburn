"""Instrument the actual menu paint and let players leave slow read-only tabs."""
def once(src, before, after):
    if src.count(before) != 1:
        raise ValueError('Expected one copy: ' + before)
    return src.replace(before, after)


def modify_dispatch(src):
    marker = 'template<class F> void edit(int id,F fn)'
    return once(src, marker, '''bool IsDrawing(int id) {
    std::scoped_lock lock(guard);
    return active && active->ticket==id && active->task==Task::draw;
}
''' + marker)


def modify_settings(src):
    src = once(src, 'bool writing{},closeAfterWrite{};', 'bool writing{},closeAfterWrite{},lastDrawFailed{};')
    return once(src, 'pending=0;writing=false;dirty=true;', '''pending=0;writing=false;dirty=true;
        if(r->task==Task::draw)lastDrawFailed=r->error;''')


def modify_movie(src):
    src = once(src, 'int animationFrame=-1;', '''int animationFrame=-1;
    Clock::time_point tabOpened{};
    bool timingTab{};''')
    src = once(src, '    void Paint() {', '''    void Paint() {
        auto paintStarted=Clock::now();''')
    src = once(src, '        animationFrame=-1;', '''        if(timingTab && transform && !settings.pending){
            auto now=Clock::now();
            SKSE::log::info("[PSQ-PERF] panel51 tab={} result={} rows={} clickToPaintMs={:.1f} paintMs={:.1f}",
                transform,settings.lastDrawFailed?"error":"ready",settings.rows.size(),
                std::chrono::duration<double,std::milli>(now-tabOpened).count(),
                std::chrono::duration<double,std::milli>(now-paintStarted).count());
            timingTab=false;
        }
        animationFrame=-1;''')
    return once(src, '                if(transform&&settings.pending)return;', '''                if(transform && settings.pending && !transform47::IsDrawing(settings.pending))return;
                tabOpened=Clock::now();
                timingTab=next!=0;''')
