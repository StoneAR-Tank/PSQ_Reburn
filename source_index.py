"""Review local edits and refresh just the source index with explicit --write."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess
from library import load,need,check_key,sources

def main():
    root=Path(__file__).resolve().parent
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--write',action='store_true')
    args=cli.parse_args()
    path=root/'SOURCE-SHA256.json'
    old=load(path)
    if (root/'.git').exists():
        tracked=subprocess.check_output(['git','-C',root,'ls-files','-z']).decode().strip('\0').split('\0')
        names=set(tracked)-{path.name}
    else:
        names=set(old)
    hashes={}
    for k in sorted(names):
        check_key(k)
        p=root/k
        need(p.resolve()==p and p.is_file() and not p.is_symlink(),'missing or redirected source',k)
        data=p.read_bytes()
        need(b'\0' not in data and p.suffix.lower() not in {'.pex','.dll','.esm','.esp','.exe','.nif','.dds','.swf','.mov','.zip','.7z'},'unexpected source type',k)
        hashes[k]=hashlib.sha256(data).hexdigest()
    for k in sorted(set(old)|names):
        if old.get(k)!=hashes.get(k):
            print('changed' if k in old and k in hashes else ('added' if k in hashes else 'removed'),k)
    if old==hashes:
        sources(root)
        print('OK',len(hashes)+1)
        return
    if not args.write:
        print('Preview only')
        return
    before=path.read_bytes()
    temp=path.with_suffix('.new')
    with temp.open('xb') as f:f.write((json.dumps(hashes,ensure_ascii=False,indent=1)+'\n').encode('utf8'))
    os.replace(temp,path)
    try:sources(root)
    except Exception:
        path.write_bytes(before)
        raise
    print('Updated source index',len(hashes)+1)

if __name__=='__main__':main()
