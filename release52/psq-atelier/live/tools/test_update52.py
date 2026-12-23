"""Exercise pair failure/rollback using disposable files in the build workspace."""
from tempfile import TemporaryDirectory
from unittest.mock import patch
import update52 as u
from pathlib import Path
def run():
    with TemporaryDirectory(dir=u.WORK) as temp:
        local=Path(temp)
        def target(name,rel):
            p=local/'live'/name/rel
            assert p.resolve().is_relative_to(local.resolve())
            return p
        def save(label):
            folder=local/label
            folder.mkdir()
            paths={k:folder/k for k in u.NAMES}
            for k,p in paths.items():p.write_bytes((label+k).encode())
            return paths,{k:u.sha(p)for k,p in paths.items()}
        old,a=save('one')
        new,b=save('two')
        def verify(expected):
            for v in u.NAMES:
                assert u.version(target(u.EXPECTED[v],u.DLL))==expected[v]
        def fail():raise RuntimeError('injected verification rejection')
        with patch.object(u,'target',target):
            for v in u.NAMES:u.writefile(old[v],target(u.EXPECTED[v],u.DLL),None,a[v])
            verify(a)
            u.write_pair(a,b,new,old,lambda:verify(b))
            verify(b)
            u.write_pair(b,a,old,new,lambda:verify(a))
            verify(a)
            for wrong,check in [({**b,'sexlab':'0'*64},lambda:verify(b)),(b,fail)]:
                try:u.write_pair(a,wrong,new,old,check)
                except RuntimeError:pass
                else:raise AssertionError('failed to reject')
                verify(a)
            assert not list(local.rglob('*.pending'))
        print('Pair install, rollback, inconsistent second input and failed post-check passed in temporary directory')
if __name__=='__main__':run()
