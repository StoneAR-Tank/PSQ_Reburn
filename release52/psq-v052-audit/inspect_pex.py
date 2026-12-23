import audit as a,sys
for name in ['PSQOStimBridge','playersuccubusquestscript','PSQOStimNPCDrain','psqplayeraliasscript','PSQNPCReceipts']:
 o=a.obj(a.HERE/f'11_OStim/scripts/{name}.pex')
 with open(name+'.asm','w',encoding='utf8') as out:
  for f in a.functions(o):
   if name.lower().startswith(('psqo','psqn')) or any(x in f['name'].lower() for x in ('ostim','fish','lure','npcdrain','role0','receive','loadgame')) or any('fish' in str(i['args']).lower() for i in f['instructions']):
    print(f['name'],end=' ')
    print('\n'.join(a.pex.render_function(f,0)),file=out)
 print()
print(a.OSTIM, list(a.OSTIM.glob('*.esp')))
