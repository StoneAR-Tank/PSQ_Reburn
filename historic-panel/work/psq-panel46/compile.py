from pathlib import Path
import subprocess,sys,shutil
w=Path('work').resolve();d=Path(__file__).resolve().parent;src=d/'source'
t=w/'psq-ube-helena-followup-20261108/compile.py'; env={'__file__':str(t)}
exec(t.read_text('utf8').split("(W/'reference').mkdir")[0],env)
for flavor,api in [('legacy','vanilla163/Scripts/Source'),('pplus','pplus219-reference')]:
 out=d/flavor;out.mkdir(exist_ok=True)
 imports=[src,d/'headers',w/'psq-native-33-external/imports',w/'psq-framework-switch-20261022/osl-audit/stage/scripts/source',w/'psq-native-26-pump/source',w/'psq-native-25-eye-fix/source',w/'psq-wait-vfx-20261109/carry/imports',w/'psq-strongbody-rework-20261109/stage-source',*env['common'],env['FW']/'sexlab-audit'/api,*env['tail']]
 tool=env['CH']/'work'
 r=subprocess.run([str(tool/'papyrus-tools/Caprica/Caprica.exe'),'--game=skyrim','--flags='+str(tool/'ahegao-fix/flags.flg'),'--import='+';'.join(map(str,imports)),'--output='+str(out),*map(str,src.glob('*.psc'))],cwd=src,capture_output=True)
 (out/'compile.log').write_bytes(r.stdout+r.stderr)
 print(flavor,r.returncode);assert not r.returncode,(r.stderr+r.stdout)[-3000:]




