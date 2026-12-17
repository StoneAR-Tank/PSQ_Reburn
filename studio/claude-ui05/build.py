"""Build all 20 panel movies from the current Panel.as, then a preview movie with the emulator hook.

usage: python build.py [label]   -> movies/ (shippable) and preview-<label>.swf (emulator only)
"""
import sys, hashlib, json
from build_movies import build, W, DEV
from movies import compile_
from build_profiled import install_actions

label = sys.argv[1] if len(sys.argv) > 1 else 'after'
build()
probe = compile_((W / 'Probe.as').read_text('utf8'))
base = W / 'movies/20_Options/90-Panel/Group003/interface/PSQGrowthOverview.swf'
(W / f'preview-{label}.swf').write_bytes(install_actions(base.read_bytes(), probe))
src = (DEV / 'Panel.as').read_bytes()
info = {'label': label, 'panelAsSha256': hashlib.sha256(src).hexdigest(),
        'movies': {str(p.relative_to(W / 'movies')): hashlib.sha256(p.read_bytes()).hexdigest()
                   for p in sorted((W / 'movies').rglob('PSQGrowthOverview.swf'))}}
(W / f'build-{label}.json').write_text(json.dumps(info, indent=2), 'utf8')
print('preview', label, len(info['movies']))
