"""Append the fast panel read to the actual API 50 menu. Preserve every old function and frame."""
from pathlib import Path
import hashlib
import json
import shutil
import subprocess
import sys

d=Path(__file__).resolve().parent
w=d.parents[1]
sys.path.insert(0,str(w/'psq-native-44-gameplay'))
from lower import v,parse,decode,functions,reachable
from pex_functions import transplant

source=d/'source'
headers=d/'headers'
headers.mkdir(exist_ok=True)
previous={r['target']:r['after'] for r in json.loads((w/'psq-perf50/install-plan.json').read_text('utf8'))}
def current(name):
    path='scripts/'+name+'.pex'
    data=(v.live/path).read_bytes()
    assert hashlib.sha256(data).hexdigest()==previous[path],path
    return parse(data)

def declaration(pex,name):
    name,ret,_flags,args,*rest=decode(pex,functions(pex)['',name.lower()])
    default={'none':'','bool':'Return False','string':'Return ""'}[ret]
    return ((ret+' ' if ret!='none' else '')+'Function '+name+'('+', '.join(
        t+' '+n for n,t in args)+')\n'+default+'\nEndFunction\n')

def prop(pex,name):
    props={n.lower():t for n,t,*rest in v.schema(pex)[0][2]}
    return props[name.lower()]+' Property '+name+' Auto\n'

menu=current('playersuccubusmenu')
quest=current('playersuccubusquestscript')
(headers/'PlayerSuccubusQuestScript.psc').write_text('Scriptname PlayerSuccubusQuestScript extends Quest\n'+
    ''.join(prop(quest,n) for n in ('HenshinWings','AWUWingID','HenshinEyes','SuccubusEyeMaterialSelection'))+
    ''.join(declaration(quest,n) for n in ('HasBCNGSkinAPI','GetAWUWingName')),'utf8')
name='Panel51_Transform'
(source/'PlayerSuccubusMenu.psc').write_text('Scriptname PlayerSuccubusMenu extends Quest\n'+
    prop(menu,'PSQ')+declaration(menu,'Panel50_Transform')+(source/'Panel51Transform.psc.part').read_text('utf8'),'utf8')
recipe=w/'psq-ube-helena-followup-20261108/compile.py'
env={'__file__':str(recipe)}
exec(recipe.read_text('utf8').split("(W/'reference').mkdir")[0],env)
for framework,api in [('legacy','vanilla163/Scripts/Source'),('pplus','pplus219-reference')]:
    out=d/framework
    out.mkdir(exist_ok=True)
    imports=[source,headers,w/'psq-perf50/panel/headers',w/'psq-awu-20261108/imports',
             w/'psq-framework-switch-20261022/osl-audit/stage/scripts/source',*env['common'],
             env['FW']/'sexlab-audit'/api,*env['tail']]
    tool=env['CH']/'work'
    command=[str(tool/'papyrus-tools/Caprica/Caprica.exe'),'--game=skyrim',
             '--flags='+str(tool/'ahegao-fix/flags.flg'),'--import='+';'.join(map(str,imports)),
             '--output='+str(out),str(source/'PSQPanel51.psc'),str(source/'PlayerSuccubusMenu.psc')]
    process=subprocess.run(command,cwd=source,capture_output=True)
    msg=process.stdout+process.stderr
    (out/'compile.log').write_bytes(msg)
    if process.returncode:
        raise RuntimeError(msg.decode('utf8','replace'))
for stem in ('PSQPanel51','PlayerSuccubusMenu'):
    assert v.normalized((d/'legacy'/(stem+'.pex')).read_bytes())==v.normalized((d/'pplus'/(stem+'.pex')).read_bytes())
out=d/'payload/scripts'
out.mkdir(exist_ok=True,parents=True)
donor=(d/'legacy/PlayerSuccubusMenu.pex').read_bytes()
data=transplant(menu['data'],donor,{name})
new=parse(data)
oldfn=functions(menu)
newfn=functions(new)
assert set(newfn)-set(oldfn)=={('',name.lower())}
assert v.schema(menu)[0]==v.schema(new)[0] and v.schema(menu)[1].items()<=v.schema(new)[1].items()
for key,f in oldfn.items():
    g=newfn[key]
    assert menu['data'][f['start']:f['end']]==data[g['start']:g['end']],key
ops=decode(new,newfn['',name.lower()])[-1]
reachable(ops)
calls=[a[1][1].lower() if o=='static' else a[0][1].lower() for o,a,_ in ops if o in ('static','method')]
assert calls.count('hasbcngskinapi')==1 and calls.count('panel50_transform')==1
assert 'getindependentpartlabel' not in calls and 'getskinids' not in calls
helper=parse((d/'legacy/PSQPanel51.pex').read_bytes())
_,ret,flags,args,*_=decode(helper,functions(helper)['','transform'])
assert ret=='bool' and flags&3==3 and [t for n,t in args]==['int','quest','string','bool','bool','string','string']
(out/'playersuccubusmenu.pex').write_bytes(data)
shutil.copy2(d/'legacy/PSQPanel51.pex',out/'PSQPanel51.pex')
print('PASS legacy/P+2.19, all',len(oldfn),'old menu bodies identical, unchanged saved layout, one new menu entry and seven-operand native.')
