from pathlib import Path
s=Path('../main/native/Aura51.inc').read_text('utf8')
def cut(a,b):return s[s.index(a):s.index(b,s.index(a))]
body=cut('    struct Binding','    RE::BSSoundHandle')+cut('    void release(){\n        for','    void stop(')+cut('    bool lightWing(','    static bool contains')+cut('    static bool contains','    void draw(')+s[s.index('    void wings('):]
Path('probe.inc').write_text(body.replace('Ref<Property>(p)','g->rt.shaderProperty'),encoding='utf8')
