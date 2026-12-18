"""Build a separate, optional DSR 1.4.1 compatibility layer from licensed local PSC.
Never reads a distributed PEX, replaces a third-party directory or downloads a mod.
"""
from pathlib import Path
import hashlib, json, os, re, subprocess, sys
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'papyrus-check'))
from contracts import inspect,verify_frontend,resume_contract,debug_lines
from legacy_backend import parse,assemble
if not __debug__:raise RuntimeError("Checks must be enabled")
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def sub(s,pattern,repl,n=1):
    result,count=re.subn(pattern,repl,s,flags=re.I|re.M)
    if count!=n:raise ValueError((pattern,count,n))
    return result
def insert(s,fn,code,n=1,guard='PlayerRef'):
    header=r'^([ \t]*(?:(?:bool|string|int|float|armor|form) +)?(?:function|event) +'+fn+r'\([^\n]*\)\s*?)$'
    def add(m):
        outer='    If PSQDSR052.Active('+guard+')\n'
        return m[1].rstrip()+'\n'+outer+''.join('        '+line+'\n' for line in (code+'\nReturn').splitlines())+'    EndIf'
    return sub(s,header,add,n)
def replace(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)
def state(s):
    s=insert(s,'OnGameReload','CheckVersion()\nSetAggressionFactions()\nRegisterHotKeys()\nPSQLoad052()')
    s=insert(s,'OnKeyDown','''If keyCode == dsTransformKeyMap
    If !PSQDSR052.SharedKey(keyCode)
        PSQRequest052()
    EndIf
ElseIf keyCode == dsFlyKeyMap && (DsSettings.dsFlyingEnabled || (PSQDSR052.Source(5) == 1 && PSQDSR052.WorldForm(PlayerRef) == 1)) && PSQDSR052.Valid(PlayerRef,0,0)
    If WingStateController && (PSQDSR052.OwnFlight() || DsSettings.dsFlyingEnabled) && WingStateController.GetState() == WingStateController.STATE_WINGS_EQUIPPED
        WingStateController.ToggleFlying()
    EndIf
EndIf''')
    s=insert(s,'ToggleDaedraForm','PSQRequest052()',3)
    s=insert(s,'OnBeginState','; Explicit PSQ commit applies traits exactly once.',2)
    s=insert(s,'ResetDefaults','If PSQDSR052.Valid(PlayerRef,0,0) && PSQDSR052.WorldForm(PlayerRef) == 0\n    SetDefaults()\n    PSQLoad052()\nEndIf')
    s=insert(s,'ResetForm','PSQLoad052()',3)
    s=insert(s,'ResetTraits','PSQLoad052()',3)
    s=insert(s,'SaveFormPreset','PSQFace052(GetIndex(),GetIndex(),True,UI.IsMenuOpen("RaceSex Menu"),0,0)',3)
    for part in ['Horn','Tail','Claw']:
        prop='dsHornsStyle' if part=='Horn' else 'ds'+part+'Style'
        s=insert(s,'RM_Update'+part+'Style',prop+' = a_style',3)
    for name in ('EquipClaws','RemoveClaws','EquipHorns','RemoveHorns','EquipWings','RemoveWings','EquipTail','RemoveTail','ApplyObodyPreset','StoreObodyPreset','StorePreset','ApplyPreset','ApplyHairStyle'):
        s=insert(s,name,'; The PSQ transaction owns appearance and gear.')
    return s+'\n'+(here/'State.pscinc').read_text('utf8')
def wing(s):
    s=insert(s,'OnBeginState','; PSQWing052 owns the effect receipt.',2)
    s=insert(s,'ToggleWings','; Appearance changes are deferred to the next PSQ transformation.',3)
    for name in ('EquipWings','RemoveWings','ClearAndUpdateWingStyle','ApplyJumpHeight','RemoveJumpHeight','SetMountedState','SetUnmountedState'):
        s=insert(s,name,'; Do not modify another wing or the global jump setting.')
    s=insert(s,'MCM_UpdateWingStyle','If a_style >= 0 && a_style < WingsFormList.GetSize()\n    dsWingSelectedStyle = WingsFormList.GetAt(a_style)\nEndIf',3)
    s=insert(s,'MCM_UpdateJumpHeight','dsJumpHeightPercent = a_height',3)
    return s+'\n'+(here/'Wing.pscinc').read_text('utf8')
def editor(s):
    s=replace(s,'parent.OnMenuClose(menuName)','''parent.OnMenuClose(menuName)
    If menuName == RACESEX_MENU && PSQDSR052.Active(_playerActor)
        PSQClose052()
        Return
    EndIf''')
    s=replace(s,'parent.OnSliderChanged(callback, value)','''parent.OnSliderChanged(callback, value)
    If PSQDSR052.Active(_playerActor)
        PSQEdit052(callback, value as Int)
        Return
    EndIf''')
    s=replace(s,'StateController.GetIndex(), 0, 0)','PSQEditor052(), 0, 0)')
    s=insert(s,'fixDaedraFormAfterRaceChange','If !UI.IsMenuOpen(RACESEX_MENU)\n    StateController.PSQLoad052()\nEndIf',guard='akActor')
    return s+'\n'+(here/'Editor.pscinc').read_text('utf8')
def editorSpell(s):
    return insert(s,'OnEffectStart','If a_target == StateController.PlayerRef && PSQDSR052.Grounded() && PSQDSR052.Valid(a_target,0,0)\n    Game.ShowLimitedRaceMenu()\nEndIf',guard='StateController.PlayerRef')
transforms={'StateController':state,'WingStateController':wing,'RaceMenu':editor,'RaceMenu_MagicEffect':editorSpell}
def controller_image(asm):
    """Apply the 1.4.1 declaration ABI during PSC compilation, before emission.
    The numeric permutations index the sorted names *in these sources*. They
    contain no bytecode. Input and output executables are never modified.
    """
    contract=json.loads((here/'abi141.json').read_bytes())[asm.stem]
    direct=verify_frontend(asm)
    root=parse(asm.read_text('utf-8'),source_lines=True)
    obj=root['object'][0]
    for group,indices in contract['layout'].items():
        rows=sorted(obj[group],key=lambda x:(x['header'] or [''])[0].casefold())
        assert sorted(indices)==list(range(len(rows))),group
        obj[group]=[rows[i] for i in indices]
    # In the original compiler Hidden is a property flag. Caprica also sets it
    # on the compiler-generated variable. Leave property visibility untouched.
    variables={r['header'][0].lower():r for r in obj['variable']}
    callbacks=0
    for prop in obj['property']:
        if 'autoVar' in prop:
            var=variables[prop['autoVar'][0].lower()]
            assert var['userFlags']==prop['userFlags'] and var['userFlags'] in (['0'],['1'])
            var['userFlags']=['0']
        symbol=prop['header'][0]
        if asm.stem=='DaedraSeducersRaceMenu' and symbol.endswith('_CALLBACK'):
            # The shipped RaceMenu getter returns the symbol's spelling.
            # Preserve that public callback key even for case-sensitive UIs.
            op,=prop['function'][0]['code']
            assert op[0].upper()=='RETURN' and op[1]=='"'+symbol.lower()+'"'
            op[1]='"'+symbol+'"'
            callbacks+=1
    assert callbacks==(4 if asm.stem=='DaedraSeducersRaceMenu' else 0)
    root['flag']=[['conditional','1'],['hidden','0']]
    result=assemble(root)
    assert inspect(result)['schema']==contract['schema'],asm
    assert inspect(result)['functions']==inspect(direct)['functions'],asm
    assert resume_contract(result)==resume_contract(direct),asm
    assert debug_lines(result)==debug_lines(direct),asm
    return result

def compile_layer(output,core,sdk,compiler):
    base=output/'original'
    build=output/'source'
    headers=output/'headers'
    for p in [base,build,headers]:p.mkdir(exist_ok=True,parents=True)
    # Type declaration solely for the original, unmodified fallback call.
    (headers/'OBodyNative.psc').write_text('Scriptname OBodyNative Hidden\nFunction ApplyPresetByName(Actor target, String preset) Global Native\n','ascii')
    expected=json.loads((here/'inputs.json').read_text('utf8'))
    for name,h in expected.items():
        path=core/'source/scripts'/name
        assert sha(path)==h,('Expected the outer DSR 1.4.1 00 Core sources',name)
        suffix=path.stem[len('DaedraSeducers'):]
        original=path.read_text('utf-8-sig')
        (base/name).write_text(original,'utf8')
        (build/name).write_text(transforms.get(suffix,lambda s:s)(original),'utf8')
    (build/'PSQDSR052.psc').write_bytes((here/'PSQDSR052.psc').read_bytes())
    names=['DaedraSeducers'+n+'.psc' for n in transforms]
    (output/'scripts').mkdir(exist_ok=True)
    for d,extra in [(base,[]),(build,['PSQDSR052.psc'])]:
        dest=output/('reference' if d==base else 'ir')
        dest.mkdir(exist_ok=True)
        subprocess.run([compiler,'--dump-asm','--game=skyrim','--flags='+str(sdk/'flags.flg'),
           '--import='+str(headers)+';'+str(sdk/'legacy'),'--output='+str(dest),*names,*extra],cwd=d,check=True)
    # Same backend as the PSQ trunk. Compile the IR directly. The extra
    # compiler output is for comparison only. No account or build paths.
    for name in names+['PSQDSR052.psc']:
        source=Path(name)
        asm=output/'ir'/source.with_suffix('.pas')
        new=controller_image(asm) if name in names else verify_frontend(asm)
        file=source.with_suffix('.pex')
        a=inspect((output/'ir'/file).read_bytes())
        b=inspect(new)
        if name in names:
            assert a['schema']==inspect((output/'reference'/file).read_bytes())['schema'],name
        else:assert a['schema']==b['schema'],name
        assert a['functions']==b['functions'],name
        (output/'scripts'/file).write_bytes(new)
    stats={}
    for n in names:
        f=Path(n).with_suffix('.pex').name
        def info(folder,frames):
            return inspect((output/folder/f).read_bytes(),frames=frames)
        a={};b={}
        src=inspect(controller_image(output/'reference'/Path(n).with_suffix('.pas')),frames=a)
        target=info('scripts',b)
        assert src['schema']==target['schema'],f
        assert a.keys()<=b.keys() and all(a[k][:3]==b[k][:3] for k in a),f
        changed=[k for k,v in src['functions'].items() if target['functions'][k]!=v]
        stats[f]=dict(schema=src['schema'],originalMethods=len(a),guarded=changed,new=sorted(set(b)-set(a)))
    (output/'contracts.json').write_text(json.dumps(stats,indent=2),'utf8')
    print('DSR source ABI',len(stats),'controllers',sum(v['originalMethods'] for v in stats.values()),'original methods; 0 new fields')
    return output/'scripts'
if __name__=='__main__':
    compile_layer(Path(sys.argv[1]).resolve(),Path(os.environ['PSQ_DSR141']),Path(os.environ['PSQ_PAPYRUS_SDK']),os.environ['CAPRICA'])
