from pathlib import Path

d=Path(__file__).resolve().parent

def once(src,old,new):
    assert src.count(old)==1,old
    return src.replace(old,new)

def integrate(sources):
    sources['TransformDraw51.inc']=(d/'TransformDraw51.inc').read_text('utf8')
    s=sources['TransformPanel47.inc']
    s=once(s,'struct Result {','struct Result {\n    std::chrono::steady_clock::time_point drawRequested=std::chrono::steady_clock::now();')
    s=once(s,'#include "PanelSnapshot50.inc"','#include "PanelSnapshot50.inc"\n#include "TransformDraw51.inc"')
    s=once(s,':"Panel50_Transform")',':"Panel51_Transform")')
    s=once(s,'    snapshot50::Bind(vm);','    snapshot50::Bind(vm);\n    vm->RegisterFunction("Transform","PSQPanel51",transform51::Transform);')
    sources['TransformPanel47.inc']=s
