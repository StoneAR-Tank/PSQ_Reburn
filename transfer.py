"""Produce or verify checked, private development archives without copying local build products."""
import hashlib, json, os, shutil, sys, zipfile, argparse
from pathlib import Path
from library import sources, load, check_key, need

ROOT=Path(__file__).resolve().parent
INDEX='TRANSFER.json'
SOURCE='PSQ-Reburn-v0.53-Source.zip'
PRIVATE='PSQ-v053-G018-Atelier-Private.zip'
def digest(path):
    with path.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()

def verify(path,extract=None):
    with zipfile.ZipFile(path) as archive:
        keys=archive.namelist()
        need(len(keys)==len(set(k.casefold() for k in keys)),'duplicate or ambiguous paths')
        for k in keys:check_key(k)
        private=INDEX in keys
        name=INDEX if private else 'src/SOURCE-SHA256.json'
        need(name in keys,'missing transfer manifest',path)
        data=archive.read(name)
        ids=json.loads(data)
        if not private:ids={'src/'+k:h for k,h in ids.items()}
        expected=set(ids)|{name}
        need(set(keys)==expected and len(keys)==len(ids)+1,'manifest mismatch',path)
        if extract:
            extract=extract.resolve()
            need(not extract.is_relative_to(ROOT),'keep extracts outside the source tree')
            extract.mkdir(parents=True,exist_ok=False)
        for k in keys:
            sha=hashlib.sha256()
            if extract:
                target=extract/k
                target.parent.mkdir(exist_ok=True,parents=True)
                need(target.resolve()==target and target.is_relative_to(extract),'invalid target',target)
            with archive.open(k) as fp:
                out=target.open('xb') if extract else None
                try:
                    while block:=fp.read(1048576):
                        sha.update(block)
                        if out:out.write(block)
                finally:
                    if out:out.close()
            if k!=name:need(sha.hexdigest()==ids[k],'hash mismatch',k)
    print('PASS',path.name,len(keys),'files',digest(path),flush=True)

def info(k):
    entry=zipfile.ZipInfo(k,(2026,12,18,0,0,0))
    entry.create_system=0
    entry.external_attr=0x20
    entry.compress_type=zipfile.ZIP_STORED if k.endswith(('.zip','.7z','.png','.jpg','.mp4')) else zipfile.ZIP_DEFLATED
    return entry

def build(dest):
    dest=dest.resolve()
    need(not dest.is_relative_to(ROOT),'use a separate directory')
    dest.mkdir(parents=True,exist_ok=True)
    need(not (dest/SOURCE).exists() and not (dest/PRIVATE).exists(),'archive already exists')
    source=sources(ROOT)
    base=ROOT.parent
    items={}
    mapping={}
    def take(key,p,h):
        check_key(key)
        need(p.is_file() and not p.is_symlink() and p.resolve()==p,'missing or linked input',key)
        need(key not in items and digest(p)==h,'duplicate or changed item',key)
        items[key]=p;mapping[key]=h
    for k,h in source.items():
        p=ROOT/k
        need(p.suffix.lower() not in ('.dll','.lib','.exe','.pdb','.pex','.esp','.esm','.nif','.zip','.7z','.dds','.swf','.obj','.log') and b'\0' not in p.read_bytes(),'source type',k)
        take('src/'+k,p,h)
    index=ROOT/'SOURCE-SHA256.json'
    take('src/'+index.name,index,digest(index))
    for name in [SOURCE,PRIVATE]:
        if name==PRIVATE:
            for subtree,env,spec in [('assets','PSQ_ASSETS','assets.json'),('deps','PSQ_DEPS','dependencies.json'),('InkV5','PSQ_INKV5','atelier/inputs.json')]:
                root=Path(os.getenv(env,base/subtree)).resolve(strict=True)
                need(not dest.is_relative_to(root),'keep delivery outside private inputs',root)
                for k,h in load(ROOT/spec).items():take(subtree+'/'+k,root/k,h)
            for k in ['G018-HANDOFF.md','review/G018.md','InkV5/repack.py']:
                p=(root/'repack.py') if k.startswith('InkV5/') else base/k
                take(k,p,digest(p))
        need(len(items)==len(set(k.casefold() for k in items)),'ambiguous paths')
        with zipfile.ZipFile(dest/name,'x',allowZip64=True) as archive:
            for key,path in sorted(items.items()):
                with path.open('rb') as stream, archive.open(info(key),'w') as out:
                    shutil.copyfileobj(stream,out,1048576)
            if name==PRIVATE:
                archive.writestr(info(INDEX),(json.dumps(mapping,indent=1,ensure_ascii=False,sort_keys=True)+'\n').encode())
        verify(dest/name)

if __name__=='__main__':
    need(__debug__,'assertions required')
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('mode',choices=['pack','check'])
    cli.add_argument('path',type=Path)
    cli.add_argument('--extract',type=Path,help='check mode only, new directory')
    args=cli.parse_args()
    if args.mode=='pack':
        need(args.extract is None,'--extract is for check only')
        build(args.path)
    else:verify(args.path,args.extract)
