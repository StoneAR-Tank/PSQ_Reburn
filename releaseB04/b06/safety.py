from pathlib import Path
d=Path('releaseB04/b06')
f=d/'scripts.py'
s=f.read_text()
s=s.replace("    if equip:\n     # Only", """    e(call('pSQRaceCompatibility','IsUBEActor','b06Test',R('::PlayerRef_var')))
    gate.jump('resume',b'\\x15'+R('b06Test'))
    if equip:
     # Only""")
s=s.replace("     e(op('cast',R('::temp6')", """     e(call('StorageUtil','GetIntValue','b06Flag',R('b06Form'),L('PSQ_HasPenis'),N(0)))
     e(op('eq',R('b06Test'),R('b06Flag'),N(1)))
     gate.jump('done',b'\\x16'+R('b06Test'))
     e(op('cast',R('::temp6')""")
s=s.replace("            op('jmpf' if t else 'jmpt',R('b06Test'),N(5)),", """            op('jmpf' if t else 'jmpt',R('b06Test'),N(8)),
            call('StorageUtil','GetIntValue','b06Flag',R('b06Form'),L('PSQ_HasPenis'),N(0)),
            op('eq',R('b06Test'),R('b06Flag'),N(1)),
            branch(5),""")
f.write_text(s)
f=d/'test.py';s=f.read_text()
s=s.replace("   if fn=='choices':","   if fn=='isubeactor':setv(a[2],values.get('ube',False));continue\n   if fn=='choices':")
s=s.replace("store={'PSQ_TRXFutaItem':'item'} if owned else {}","store={'PSQ_TRXFutaItem':'item','PSQ_HasPenis':int(owned)}")
s=s.replace(" for change in (True,False):",""" assert run(q['','gettrxfutalabel'],0,{18},store,Transformed=t,ube=True)[0]==18
 assert run(q['','equiptrxfuta'],0,{214},store,Transformed=t,Target='player',ube=True)==(214,0)
 cases+=2
 for change in (True,False):""")
f.write_text(s)
f=Path('lab/b03/receipt_test.cpp')
s=f.read_text().replace('        expect(test_vm.selections==prior+int(first!=1&&next==0));','''        expect(test_vm.selections==prior+int(first!=1&&next==0));
        flow50::FinishSkin06(495,164);flow50::FinishSkin06(496,163);
        expect(SKSE::task.pending.empty());
        flow50::FinishSkin06(496,164);flow50::FinishSkin06(496,164);
        SKSE::task.pump();
        expect(test_vm.calls.size()==unsigned(first!=1&&next==0));
        if(!test_vm.calls.empty())test_vm.give(1);''')
f.write_text(s)
