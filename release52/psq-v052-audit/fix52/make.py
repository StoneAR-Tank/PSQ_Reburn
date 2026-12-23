from pathlib import Path
import re,sys,subprocess,importlib.util,hashlib,struct,json
R=Path(__file__).resolve().parent
A=R.parent
W=A.parent
PK=R/'package'
spec=importlib.util.spec_from_file_location('tools44',W/'psq-v044-furniture-handoff/build.py')
b=importlib.util.module_from_spec(spec)
spec.loader.exec_module(b)
b.ROOT=R
b.BASE=A/'11_OStim/scripts'
b.original_path=lambda cls:A/'11_OStim/scripts'/f'{cls}.pex'
b.MAPPING={'PSQOStimBridge':'bridge','playersuccubusquestscript':'quest','psqplayeraliasscript':'alias'}
b.BASE_CALLS.update({'Alias':'RegisterForModEvent UnregisterForModEvent','ReferenceAlias':'','Spell':'','StringUtil':'Find'})
b.BASE_CALLS['Actor']+=' HasSpell RemoveSpell'
b.BASE_CALLS['Utility']+=' WaitMenuMode'
SRC=R/'compile'
OUT=R/'compiled'
for d in (SRC,OUT):d.mkdir(exist_ok=True)
def methods(path):
    return b.functions(b.pex.read(path)[-1])
def stub(c, names):
    lines=[]
    for name in names.split():
        f=methods(b.original_path(c))['',name.lower()]
        sig=b.pex.signature(f,name).removesuffix(' Native')
        assert f['flags']&1
        if c=='PSQOStimBridge':
            ret={'bool':'False','int':'0','string':'""','none':''}[f['return_type'].lower()]
            lines.append(sig+' Global\n'+('    return '+ret+'\n' if ret else '')+'EndFunction')
        else:
            lines.append(sig+' Global Native')
    return '\n'.join(lines)+'\n'
def check(src,out,names):
    orig=b.pex.read(src)
    current=b.pex.read(out)
    for table in ('variable_table_span','property_table_span'):
        assert orig[0][slice(*orig[-1][table])]==current[0][slice(*current[-1][table])]
    old=b.functions(orig[-1])
    new=b.functions(current[-1])
    assert set(new)==set(old)|{('',n) for n in names}
    for k,fn in old.items():
        if k[0] or k[1] not in names:
            assert fn['byte_sha256']==new[k]['byte_sha256']
        else:
            def sig(f):return (f['flags'],f['return_type'].lower(),[p['type'].lower() for p in f['params']])
            assert sig(fn)==sig(new[k]),k
    for n in names:
        fn=new['',n]
        b.pex.pex.render_function(fn,0)
        for ins in fn['instructions']:
            if ins['opcode'] not in (23,25):continue
            args=[x['value'] for x in ins['args']]
            if ins['opcode']==25:
                assert not args[0].lower().startswith(('sexlab','ssl','osa'))
            if ins['opcode']==23 and args[1].lower()=='self' and args[0].lower() not in ('registerformodevent','unregisterformodevent'):
                assert len(new['',args[0].lower()]['params'])==len(args)-3,args
    return len(old)
def build():
    b.BASE=R/'headers52'
    b.BASE.mkdir(exist_ok=True)
    for stubclass in ['PSQSceneQueue','PSQSceneRoles042']:
        original=next(PK.rglob(stubclass+'.pex'))
        (b.BASE/original.name).write_bytes(original.read_bytes())
    names=b.prepare_sources(SRC)
    for c,methods_ in [('PSQOStimNPCDrain','OrderPower ClearOrder'),('PSQNPCReceipts','Enable')]:
        (SRC/f'{c}.psc').write_text(f'Scriptname {c} Hidden\n'+stub(c,methods_),encoding='utf8')
    bridge=SRC/'PSQOStimBridge.psc'
    bridge.write_text(bridge.read_text(encoding='utf8')+'\n'+stub('PSQOStimBridge','CanPrepare044 InFurniture044 AllEligible047 AllReady044 ApplyRoleGear045 PreferredSlot045 Opening045 AcceptLaunch044 SyncRoleGear045'),encoding='utf8')
    changes={}
    for cls,selected in names.items():
        p=OUT/f'{cls}.pex'
        p.unlink(missing_ok=True)
        proc=subprocess.run([str(b.COMPILER),'--game','skyrim','-o',str(OUT),'-f',str(b.HEADERS/'tesv_papyrus_flags.flg'),f'{cls}.psc'],cwd=SRC,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=35)
        print(proc.stdout.decode('utf8','replace'))
        proc.check_returncode()
        assert p.is_file()
        paths=[b.original_path(cls)]
        if cls=='playersuccubusquestscript':
            paths+=sorted((A/'20_Options/OStim').rglob(p.name))
            assert len(paths)==5
        for original in paths:
            rel=original.relative_to(A)
            output=PK/rel
            b.pex.merge(original,p,output,selected,set())
            check(original,output,selected)
            changes[rel.as_posix()]=sorted(selected)
    (R/'changes.json').write_text(json.dumps(changes,indent=2))
if __name__=='__main__':build()
