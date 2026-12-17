"""Check the compiler's decision trees before labels are resolved to offsets."""
from collections import Counter
counts=Counter()

def verify(tree, nodes, groups, exits):
    labels = {}
    rows = []
    for row in tree:
        if row[0].endswith(':'):
            labels[row[0][:-1]]=len(rows)
        else:
            rows.append(row)
    def trace(start, cursor, expected):
        pc=labels[start]
        predicate=None
        for _ in range(128):
            if pc==labels[expected]:
                return
            op,*args=rows[pc]
            if op in ('COMPARELT','COMPAREEQ'):
                assert args[:2]==['::psq44test','::psq44cursor']
                value=int(args[2])
                predicate=cursor<value if op=='COMPARELT' else cursor==value
            elif op=='JUMPT':
                assert predicate is not None and args[0]=='::psq44test'
                if predicate:
                    pc=labels[args[1]]
                    continue
            elif op=='JUMP':
                pc=labels[args[0]]
                continue
            else:
                raise AssertionError((start,cursor,expected,pc,op))
            pc+=1
        raise AssertionError(('dispatch loop',start,cursor))
    for original in nodes:
        trace('fallback',-1-original,'old'+str(original))
        counts['fallback']+=1
    for bad in (-2-max(nodes),-2147483647):
        trace('fallback',bad,'bad')
        counts['invalid']+=1
    for group in groups:
        targets=exits(group)
        key='g'+str(min(group))
        # Native result, negative check and jump to fallback precede the tree.
        assert rows[labels[key]+2]==['JUMPT','::psq44test','fallback']
        labels['returned']=labels[key]+3
        for target in targets:
            trace('returned',target,'p'+str(target))
            counts['resume']+=1
    counts['helpers']+=1
