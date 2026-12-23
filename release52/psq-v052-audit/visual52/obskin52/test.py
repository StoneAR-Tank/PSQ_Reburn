from relay import *
import operator
src=Path('../../fix52/check_pex.py').read_text()
exec(src[src.index('def run'):src.index('def reset')])
fns=fs(target/(relay+'.pex'))
state={};calls=[];db={};versions={'OBody':0x05030020,'OSkin':0x01030000}
body='Base';skin='Auto';hand=False;fail=False
def mock(m,t,*a):
 global body,skin,hand
 if t==relay.lower():return run(m,*a)
 if m=='getpluginversion':return versions[a[0]]
 if m=='getmodbyname':return 4
 if m=='getplayer':return 14
 if m=='isdead':return False
 if m in ('is3dloaded','isskinnable'):return True
 if m=='getallpossiblepresets':return ['Base','A','B']
 if m=='getpresetassignedtoactor':return body
 if m=='assignpresettoactor':
  assert a[2:]==(True,False)
  if fail:return False
  body=a[1];return True
 if m in ('resetactorobodymorphs','reapplyactorobodymorphs'):return
 if m=='getskinsfor':return ['S1','S2']
 if m=='getskin':return skin
 if m=='isskinpickedbyhand':return hand
 if m=='setskin':
  if fail:return False
  skin=a[1];hand=True;return True
 if m=='followrules':skin='Auto';hand=False;return
 if t=='storageutil':
  if m=='adjustintvalue':db[a[:2]]=db.get(a[:2],0)+a[2];return db[a[:2]]
  if m.startswith('get'):return db.get(a[:2],a[2])
  if m.startswith('unset'):db.pop(a[:2],None);return True
  if m.startswith('set'):db[a[:2]]=a[2];return a[2]
 raise ValueError((m,t,a))
def play(k,*a):return run(k,14,*a)
for provider in versions:
 old=versions[provider];versions[provider]=-1
 assert not run('isready') and not play('GetPresetIds') and play('RequestSkin','S1')<0
 versions[provider]=old
assert run('ApplyTemporaryPreset',15,'A')<0
for origbody in ('Base','','A'):
 body=origbody
 for v in ['A','B','A']:
  t=play('ApplyTemporaryPreset',v)
  assert t>0 and play('GetRequestStatus',t)==1 and body==v
 fail=True
 assert play('ApplyTemporaryPreset','B')<0 and body=='A'
 fail=False
 c=play('ClearTemporaryPreset')
 assert play('GetRequestStatus',c)==2 and body==origbody and play('GetRequestStatus',t)<0
assert play('ApplyTemporaryPreset','Missing')<0
assert play('ApplyTemporaryPreset','A')>0
body='manual';assert play('ClearTemporaryPreset')>0 and body=='manual'
for original,mode in [('Auto',0),('Manual',2),('',2)]:
 skin=original;hand=mode==2
 assert play('GetSkinSelectionMode')==mode
 assert play('RequestSkin','missing')<0
 for name in ('S1','S2'):
  assert play('RequestSkin',name)==1 and play('GetSkinApplicationState',name)==1
 assert play('RestoreSkinSelection','S2',original,mode)==1 and skin==original and hand==(mode==2)
assert play('RequestSkin','S1')==1
skin='manual'
assert play('RestoreSkinSelection','S1','prior',2)==2 and skin=='manual'
fail=True
assert play('RequestSkin','S1')<0 and skin=='manual'
print('PASS PEX simulation',len(calls),'calls')
