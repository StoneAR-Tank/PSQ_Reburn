from pathlib import Path
p=Path('ritual_render.hpp')
s=p.read_text().replace('struct GPU {','#include "ink_channel.hpp"\nstruct GPU {\n    InkChannel ink;').replace('ritual,flags,morph;','ritual,flags,morph,inkFrame;').replace('s.ritual={','s.inkFrame=ink.sample(clock);\n        s.ritual={')
p.write_text(s)
p=Path('studio.hlsl')
s=p.read_text().replace('    float4 morph;', '    float4 inkFrame; // shared RGB and cloth projection envelope\n    float4 morph;')
s=s.replace('    float4 inkFrame; // shared RGB and cloth projection envelope\n','').replace('sole Z\n','sole Z\n    float4 inkFrame; // shared RGB and cloth projection envelope\n')
a=s.index('        float h=stage.w-.6;',s.index('o.clipPos=project(o.pos);'))
b=s.index('        float lift=',a)
s=s[:a]+'        float gate=inkFrame.w;\n'+s[b:]
a=s.index('        float triad=')
b=s.index('    }',a)
s=s[:a]+'''        return float4(inkFrame.rgb,visible*saturate(mask*1.76));
'''+s[b:]
assert 'float4 inkFrame;' in s
p.write_text(s)
