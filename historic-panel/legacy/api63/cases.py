import random
from pathlib import Path

# Independent transcription of the previous Papyrus policy. Use indices so
# ordering differences (including multi-slot accessories) also fail the test.
def legacy(parts, enabled, originals, protected, records, head, hide, diag):
    selected, strip = [], []
    mask = auto = 0
    for i, item in enumerate(parts):
        if enabled[i] and item and item not in protected and item not in [parts[k] for k in selected]:
            selected.append(i)
            mask |= records[item][0]
    for i,item in enumerate(originals):
        if not item or originals.index(item)!=i or item in [parts[k] for k in selected] or item in protected:
            continue
        m, kind = records[item]
        if not hide or diag or m&6287:
            must = head and bool(m&6147)
            needs = must or bool(m & (mask&2142189872))
            if not needs and enabled[1] and m&2142222640:
                needs = kind in (0,1)
            if needs:
                if not must and m&mask: auto+=1
                elif not hide or m&6287: strip.append(i)
    return [len(selected),len(strip),auto,*selected,*strip]

r=random.Random(20261113)
lines=[]
for i in range(4096):
    n=r.randrange(1,33)
    records=[(0,2)]+[(r.choice([0,1<<r.randrange(32),r.getrandbits(32)]),r.randrange(3)) for _ in range(n)]
    parts=[r.randrange(n+1) for _ in range(6)]
    enabled=[r.randrange(2) for _ in range(6)]
    originals=[r.randrange(n+1) for _ in range(r.randrange(35))]
    protected=[r.randrange(n+1) for _ in range(r.randrange(5))]
    flags=[r.randrange(2) for _ in range(3)]
    want=legacy(parts,enabled,originals,protected,records,*flags)
    values=[n,len(originals),len(protected),*flags]
    for row in records[1:]+list(zip(parts,enabled)): values.extend(row)
    lines.append(" ".join(map(str,[*values,*originals,*protected,len(want),*want])))
Path(__file__).with_name("cases.txt").write_text("\n".join([str(len(lines)),*lines]),"ascii")
