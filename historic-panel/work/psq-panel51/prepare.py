from pathlib import Path
import sys
from menu_timing import once, modify_movie, modify_dispatch, modify_settings

d = Path(__file__).resolve().parent
native = d/'native'
base50 = d.parent/'psq-perf50/native'
base48 = d.parent/'psq-panel48/native'
sys.path.insert(0, str(d/'roster'))
from patch import apply as repair_roster


def store(name, text):
    (native/name).write_text(text, 'utf8')


def prepare(layout, transform):
    sources = {}
    # Each override starts from the distributed API 50 or API 48 version of its file.
    for name, folder in (
        ('PSQAppearance.cpp',base50), ('PSQAppearance.rc',base50),
        ('TransformPanel47.inc',base50), ('PanelSnapshot50.inc',base50),
        ('PanelMovie46.inc',base48), ('TransformView47.inc',base48), ('Panel46.h',base48),
    ):
        sources[name] = (folder/name).read_text('utf8')
    if layout:
        sys.path.insert(0, str(d/'layout'))
        from viewport import apply_movie
        for p in (d/'layout/native').iterdir():
            if p.suffix not in ('.h', '.inc'):
                continue
            assert p.name in ('PanelMovie46.inc','TransformView47.inc','Panel46.h'), p
            sources[p.name] = p.read_text('utf8')
        sources['PanelMovie46.inc'] = apply_movie(sources['PanelMovie46.inc'])
    if transform:
        transform(sources)
    sources['PanelSnapshot50.inc'] = repair_roster(sources['PanelSnapshot50.inc'])
    sources['TransformPanel47.inc'] = modify_dispatch(sources['TransformPanel47.inc'])
    sources['PanelMovie46.inc'] = modify_movie(sources['PanelMovie46.inc'])
    sources['TransformView47.inc'] = modify_settings(sources['TransformView47.inc'])
    cpp = once(sources['PSQAppearance.cpp'], 'kAppearanceAPI = 50', 'kAppearanceAPI = 51')
    sources['PSQAppearance.cpp'] = once(cpp, 'PSQ API 50 event-driven gameplay loaded',
                                        'PSQ API 51 fullscreen panel loaded')
    rc = sources['PSQAppearance.rc']
    assert rc.count('1, 0, 0, 50') == 2 and rc.count('1.0.0.50') == 2
    sources['PSQAppearance.rc'] = rc.replace('1, 0, 0, 50','1, 0, 0, 51').replace('1.0.0.50','1.0.0.51')
    native.mkdir(exist_ok=True)
    for name, content in sources.items():
        store(name, content)


if __name__ == '__main__':
    if '--initial' in sys.argv:
        prepare(False, None)
    else:
        sys.path.insert(0, str(d/'transform'))
        from integrate51 import integrate
        prepare(True, integrate)
