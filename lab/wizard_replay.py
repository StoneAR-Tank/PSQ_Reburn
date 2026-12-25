"""Check all pairwise page changes with potentially sticky installer flags.

These are adverse wizard simulations, not claims about any particular manager.
Always compare each destination's *winning source and priority*, not just the
number of files or their hashes. A wrong provider can share unrelated bytes.
"""
from collections import Counter
from itertools import product
from pathlib import Path
from xml.etree import ElementTree as ET
import selection as engine

def replay_wizards(files,spec):
    engine.doc=ET.fromstring(files['fomod/ModuleConfig.xml'].read_bytes())
    engine.fom=spec
    engine.assets.cache_clear()
    counts=Counter()
    cases=list(product(engine.langs,engine.frames,range(2)))
    assert len(cases)==30
    for extended in [False,True]:
        engine.active={'dx succubus armor.esp'} if extended else set()
        expected={}
        for case in cases:
            lang,fw,appearance=case
            opt=engine.configs(3 if extended else 0,2,extended)
            opt[1,0]=[appearance]
            flags={}
            rows,_=engine.resolve(Path('.'),lang,fw,opt,observe_flags=flags)
            assert flags['PSQBodyProvider']==('O' if appearance else 'BC')
            assert ('scripts/psqostimbridge.pex' in rows)==(fw=='ostim')
            assert ('scripts/psqoskinrelay.pex' in rows)==bool(appearance)
            expected[case]=(rows,flags,opt)
            counts['clean']+=1
        for old,case in product(cases,repeat=2):
            if old==case:continue
            lang,fw,appearance=case
            rows,_,opt=expected[case]
            before=expected[old][1]
            after,_=engine.resolve(Path('.'),lang,fw,opt,prior_flags=before)
            if after!=rows:
                conflict=next(k for k in sorted(rows.keys()|after.keys()) if rows.get(k)!=after.get(k))
                raise AssertionError(('wizard backtrack',extended,old,case,conflict,rows.get(conflict),after.get(conflict)))
            axes=[key for key,a,b in zip(('language','framework','provider'),old,case) if a!=b]
            counts[axes[0] if len(axes)==1 else 'combined']+=1
    assert counts=={'clean':60,'language':240,'framework':120,'provider':60,'combined':1320},counts
    print('Wizard: 60 baselines + 1740 backtracks with prior flags verified',flush=True)
    return dict(counts)
