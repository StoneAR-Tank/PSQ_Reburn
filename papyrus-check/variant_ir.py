"""Construct source variants without copying all instructions for each language.
The input tree and shared rows are immutable. Fork functions before editing them.
"""
from copy import deepcopy
from json import dumps
from legacy_backend import unquote

def map_functions(tree, transform):
    obj, = tree['object']
    def state(block):
        if 'function' not in block:return block
        prefix=(block['header'] or [''])[0]+'/'
        return block | {'function':[transform((prefix+fn['header'][0]).lower(),fn) for fn in block['function']]}
    return tree | {'object':[obj | {'state':list(map(state,obj['state']))}]}

def fork(tree, mutable):
    return map_functions(tree,lambda k,f:deepcopy(f) if k.rsplit('/',1)[-1] in mutable else f)

def language(extra,index):
    return {name:terms[index] for name,terms in extra.items()}

def localized(tree,catalog,extra=None):
    if not catalog and not extra:return tree
    def translate(key,fn):
        terms=catalog.get(key,{})
        if not terms and not extra:return fn
        code=fn.get('code',[])
        edited=None
        for i,row in enumerate(code):
            for j,token in enumerate(row):
                if not token.startswith('"'):continue
                text=unquote(token)
                value=extra[text] if extra and text in extra else terms.get(text)
                if value is None:continue
                if edited is None:edited=code.copy()
                if edited[i] is row:edited[i]=row.copy()
                edited[i][j]=dumps(value,ensure_ascii=False)
        return fn if edited is None else fn | {'code':edited}
    return map_functions(tree,translate)
