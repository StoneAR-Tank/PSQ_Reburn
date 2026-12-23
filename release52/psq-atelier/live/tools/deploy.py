"""Plan, deploy or verify the locally compiled output. Run from psq-atelier."""
from transaction import *
from validate import packet,code_fingerprint,validation
import argparse
def build_manifest(folder):
    original_state()
    inspect(False)
    validation()
    packets={v:packet(v) for v in NAMES}
    new={}
    for v,files in packets.items():
        check(set(files)=={DLL,*ADDED},'runtime allowlist')
        new[v]={k.as_posix():sha(src) for k,src in files.items()}
        print(v,len(files),'runtime files',sum(f.stat().st_size for f in files.values()),'bytes')
    flags=[base for base in EXPECTED.values() if not (MODS/base/SEAL).is_dir()]
    return dict(new=new,original=OLD,target=str(MO.resolve()),new_dirs=flags,
                sources=code_fingerprint(),unchanged=unchanged(),backup=folder.name),packets
def main():
    p=argparse.ArgumentParser()
    p.add_argument('action',choices=('install','plan','verify'))
    p.add_argument('name',nargs='?')
    a=p.parse_args()
    check(MO==TARGET,'Unexpected MO2 instance')
    if a.action=='verify':
        folder=HISTORY/a.name if a.name else max(q for q in HISTORY.iterdir() if (q/'verified.json').is_file())
        data=load(folder)
        runtime_state(data)
        inspect(True)
        check(unchanged()==data['unchanged'],'profile or unrelated asset changed')
        print('Live files and old overlays verified. Other PSQ file hashes and all profile lists unchanged.')
        print('Backup',folder)
        return
    if a.action=='install':closed()
    folder=dated()
    manifest,packets=build_manifest(folder)
    print('Checked original DLLs, profile order, private resource paths and',len(manifest['unchanged']),'preservation hashes')
    if a.action=='plan':return
    install(folder,manifest,packets)
    print('Installed and verified. Backup',folder)
if __name__=='__main__':main()
