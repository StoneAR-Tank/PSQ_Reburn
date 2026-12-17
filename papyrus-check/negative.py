"""Negative controls on disposable compiler IR. No PEX is edited or published."""
from contracts import inspect, resume_contract
from legacy_backend import assemble, functions
from vm_layout import audit

def reject_drift(key, root):
    class Sample:
        def read_bytes(self):
            return assemble(root)
    sample=Sample()
    files={key:sample}
    expected=audit(files)
    target=next(k for k in expected['routes'] if '/psq44_' in k)
    name=target[len(key):]
    fn=dict(functions(root))[name]
    seq=fn['code']
    site=next(i for i,r in enumerate(seq) if r[0]=='CALLSTATIC' and r[1].lower()=='psqgameplay44')
    original=sample.read_bytes()
    frames=resume_contract(original)
    try:
        seq.insert(site,['NOP'])
        observed=audit(files)
        assert observed['continuations'][target]!=expected['continuations'][target]
        assert observed['routes'][target]!=expected['routes'][target]
    finally:
        seq.pop(site)
    old=seq[site]
    try:
        seq[site]=old[:-1]+[str(int(old[-1]) ^ 1)]
        try:
            audit(files)
        except AssertionError as e:
            assert e.args==(target,),e
        else:
            raise AssertionError('wrong signature passed')
    finally:
        seq[site]=old
    loc=fn['local']
    fn['local']=[loc[1],loc[0],*loc[2:]]
    try:
        assert resume_contract(sample.read_bytes())[name][1]!=frames[name][1]
    finally:
        fn['local']=loc
    assert sample.read_bytes()==original
    return ['continuation-shift','native-signature','local-order']
