"""Build the optional, local-use PSQ DSR 1.4.1 BHUNP 2K texture correction.
Use only when the supplied outer DSR installer selected its 3BA 2K texture
directory for BHUNP. Needs Python 3.11+ and a trusted 7-Zip command-line tool.
This script never installs files, changes the source package or edits a profile.
"""
import argparse,hashlib,io,json,os,subprocess,sys,tempfile,zipfile
from pathlib import Path
ARCHIVE="cebac23e068edee650f37cc1e4282f9ed9345df5173bf632b682ad2573bcdddd"
BH="e402062cdc05e66dbcfecbb650d821ea26d163c4558cbdf783ecd6acece06f3d"
BA="edf39204c04a66a39dacfe1dc33248c59036fd8154c448f4f06677c4b72909ff"
DIFF="47ee7e67e760e9d4d35cabed2d59882fb7564e7946b5dccb2a34a6f7f47e4665"
DEST="textures/actors/character/daedra-seducer/character assets/"
def check(v,reason):
    if not v:raise ValueError(reason)
def sha(b):return hashlib.sha256(b).hexdigest()
def digest(d):return sha(json.dumps(d,sort_keys=True).encode())
def assets(root):
    expected={}
    for name,n,idx in [('BHUNP',29,BH),('3BA',34,BA)]:
        sub=root/('02 Body '+name+' 2k Textures')
        f={p.relative_to(sub).as_posix():p for p in sub.rglob('*') if p.is_file()}
        check(len(f)==n and all(not p.is_symlink() and p.suffix.casefold()=='.dds' for p in f.values()),name+' count')
        records={k:sha(p.read_bytes())for k,p in f.items()}
        check(digest(records)==idx,name+' texture set does not match the supplied 1.4.1 release')
        expected[name]=records
    target,installed=expected['BHUNP'],expected['3BA']
    patch={k:v for k,v in target.items() if installed.get(k)!=v}
    check(len(patch)==13 and digest(patch)==DIFF,'texture delta')
    out=io.BytesIO()
    with zipfile.ZipFile(out,'w',compression=zipfile.ZIP_DEFLATED) as z:
        for k in sorted(patch):
            blob=(root/'02 Body BHUNP 2k Textures'/k).read_bytes()
            check(blob.startswith(b'DDS ') and sha(blob)==patch[k],'DDS mismatch')
            header=zipfile.ZipInfo(DEST+k,(2026,12,18,0,0,0))
            z.writestr(header,blob,compress_type=zipfile.ZIP_DEFLATED,compresslevel=5)
    with zipfile.ZipFile(out)as z:
        check(z.testzip()is None and z.namelist()==[DEST+k for k in sorted(patch)],'archive verification')
        reconstructed=dict(installed)
        for k in patch:reconstructed[k]=sha(z.read(DEST+k))
        check(all(reconstructed[k]==v for k,v in target.items()),'29 texture verification')
    return out.getvalue()
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('archive',type=Path)
    p.add_argument('--sevenzip',type=Path)
    p.add_argument('--check',action='store_true',help='Verify in memory without creating a patch')
    args=p.parse_args()
    with args.archive.open('rb') as f:check(hashlib.file_digest(f,'sha256').hexdigest()==ARCHIVE,'Original 1.4.1 archive hash mismatch')
    dest=Path.cwd()/'PSQ-DSR-v0.52-BHUNP-2K-local.zip'
    check(args.check or not dest.exists(),'Destination already exists. Keep it or use another working directory.')
    exe=args.sevenzip
    if exe is None:
        base=Path(os.environ.get('ProgramFiles',''))
        if base.is_absolute():
            exe=next((base/x for x in ('7-Zip/7z.exe','NVIDIA Corporation/NVIDIA app/7z.exe') if (base/x).is_file()),None)
    check(exe is not None and exe.is_file() and exe.name.casefold() in ('7z.exe','7za.exe','7zz.exe'),'Use --sevenzip with a trusted 7z.exe')
    with tempfile.TemporaryDirectory(prefix='PSQ52-')as scratch:
        source='Daedra Seducers Redux'
        subprocess.run([str(exe.resolve()),'x','-bso0','-o'+scratch,str(args.archive.resolve()),
                        source+r'\02 Body BHUNP 2k Textures\*',source+r'\02 Body 3BA 2k Textures\*'],check=True)
        data=assets(Path(scratch)/source)
    if not args.check:
        with dest.open('xb')as f:f.write(data)
        check(sha(dest.read_bytes())==sha(data),'Written archive mismatch')
        print(dest.name)
    print('PASS 10 corrected, 3 added, 29/29 matched. SHA256',sha(data))
if __name__=='__main__':
    try:main()
    except (OSError,ValueError,subprocess.CalledProcessError)as error:
        sys.exit('Stopped: '+str(error))
