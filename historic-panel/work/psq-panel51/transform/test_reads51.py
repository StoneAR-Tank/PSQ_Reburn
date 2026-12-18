"""Exercise the actual bytecode paths for optional providers, cancellation and legacy fallback."""
from pathlib import Path
import subprocess
import sys
import tempfile

d=Path(__file__).resolve().parent
w=d.parents[1]
sys.path.insert(0,str(w/'psq-slif-ng-20261022/flow-audit'))
from compiled_vm import FixtureVM
sys.path.insert(0,str(w/'psq-native-44-gameplay'))
from lower import parse,decode,functions

donor=d/'legacy/PlayerSuccubusMenu.pex'
installed=d/'payload/scripts/playersuccubusmenu.pex'
def body(path):
    p=parse(path.read_bytes())
    return [(o,a) for o,a,_ in decode(p,functions(p)['','panel51_transform'])[-1]]
assert body(donor)==body(installed)
program=Path.home()/'TOOLS_ROOT/2026-09-29/ch/work/papyrus-tools/Champollion/Champollion.exe'
with tempfile.TemporaryDirectory(dir=d) as name:
    subprocess.run([str(program),'-a',name,'-p',name,str(donor)],capture_output=True,check=True)
    def run(wings=False,eyes=False,wing=0,eye=0,id='',skin='',ready=False,hide=1,
            allow=(True,True,True),publish=True):
        labels=[]
        calls=[]
        checks=iter(allow)
        def native(vm,source,fn,args):
            fn=fn.lower();calls.append(fn)
            if fn=='valid':return next(checks)
            if fn=='getstringvalue':return id
            if fn=='getintvalue':return hide
            if fn=='getskinname':assert ready and id;return skin
            if fn=='stringlistcount':return 2
            if fn=='stringlistget':assert args[-1]==1;return "定制眼睛"
            if fn=='transform':labels.append(args);return publish
            return NotImplemented
        def method(vm,who,fn,args):
            fn=fn.lower();calls.append(fn)
            return {'propget:henshinwings':wings,'propget:awuwingid':wing,
                    'propget:henshineyes':eyes,'propget:succubuseyematerialselection':eye,
                    'hasbcngskinapi':ready,'getawuwingname':'外部翅膀','panel50_transform':None}[fn]
        vm=FixtureVM(name,{'::psq_var':'quest'},native,method)
        vm.run('playersuccubusmenu','Panel51_Transform',(17,))
        return labels,calls

    out,calls=run()
    assert out==[[17,'quest','保留当前皮肤',False,True,'','']]
    assert all(x not in calls for x in ('getskinname','stringlistcount','getawuwingname','panel50_transform'))
    out,calls=run(True,True,7,2,'skin','某款皮肤',True,0)
    assert out==[[17,'quest','某款皮肤',True,False,'外部翅膀','定制眼睛']]
    assert calls.count('hasbcngskinapi')==1 and calls.count('getskinname')==1
    out,calls=run(False,True,0,0,'skin')
    assert out[0][2]=='已选皮肤暂不可用' and 'getskinname' not in calls and 'stringlistcount' not in calls
    out,calls=run(eyes=True,eye=99,ready=True,id='missing',skin='')
    assert out[0][2]=='已选皮肤暂不可用' and out[0][6]=='' and 'stringlistget' not in calls
    assert run(allow=(False,))==([],['valid'])
    assert not run(allow=(True,False))[0]
    assert 'panel50_transform' in run(publish=False)[1]
    assert 'panel50_transform' not in run(allow=(True,True,False),publish=False)[1]
print('PASS actual grafted PEX: optional skin/eye/wings, count bounds, no catalog on disabled settings, stale ticket before publish, rejected/stale fallback.')
