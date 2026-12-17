from pathlib import Path
x=Path('releaseB04/b05/models.py').read_text()
x=x.replace("if name=='g017_nodes':","""if name=='g017_nodes':
  s=s.replace('<<" withMesh="','<<" forcedRefresh="<<m.rootUpdates<<" deferred="<<m.skipped06<<" withMesh="')
  s=s.replace('bool activeScale=true;', 'unsigned skipped06{};bool deferredRoot06{},activeScale=true;').replace('m.rootUpdates==m.pose[0].samples','m.rootUpdates+m.skipped06==m.pose[0].samples')
  s=s.replace("'''+prod+","'''+prod.replace('deferredRoot06=true;return;', '++skipped06;deferredRoot06=true;return;')+")
""")
exec('from pathlib import Path\n'+x[x.index('for name in'):].replace('releaseB04/b05','releaseB04/b06'))
