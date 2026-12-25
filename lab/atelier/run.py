"""Standalone regression of the shipping Atelier headers, including offscreen D3D."""
from pathlib import Path
import hashlib, os, shutil, subprocess as sp, sys

def run(root,work,deps):
    src=Path(__file__).resolve().parent
    n=work/'main/native'
    work.mkdir(parents=True,exist_ok=False)
    shutil.copytree(root/'main/native',n)
    shutil.copytree(deps/'vendor',work/'vendor')
    real=os.environ.get('PSQ_TEST_ATELIER_FIXTURES')
    for path in src.iterdir():
        if path.suffix in ('.inc','.cpp'):shutil.copyfile(path,work/path.name)
    if real:
        for name,digest in {
            'skin.dat':'97239ba5f48c081661a4e9e1c393edca27025cb8f275c468a6457d29633f62ff',
            'garments.dat':'6cffba46b27adeddc8e4ecf8005dc6c2e30f9844422c2c3bb86a4f06e38fb100'
        }.items():
            path=Path(real).resolve(strict=True)/name
            data=path.read_bytes()
            assert hashlib.sha256(data).hexdigest()==digest,name
            (work/name).write_bytes(data)
        print('Using exact local garment fixtures (never distributed)',flush=True)
    else:
        print('Optional personal garment and seam fixtures not supplied',flush=True)
    pulse=(n/'InkPulse.inc').read_text('utf8')
    path_rules=(n/'GameplayFlow.inc').read_text('utf8')
    controller=path_rules[path_rules.index('std::string InkFileV5('):path_rules.index('std::string TattooCatalogPath(')]
    controller+=pulse[pulse.index('namespace inkPulse::flow {'):]
    (work/'liveflow.inc').write_bytes(controller.encode('utf8'))
    # Compile the live shell predicate against small face and overlay doubles.
    layers=(n/'atelier/FaceLayers.inc').read_text('utf8')
    (work/'shell_test.inc').write_text(layers[layers.index('    static void checkShell'):layers.index('    static void inspect')],'utf8')
    common=deps/'common/source/third_party/CommonLibSSE-NG/include'
    flags='/nologo /std:c++latest /EHsc /permissive- /utf-8 /W3 /Zc:preprocessor /bigobj'.split()
    flags+=['/I'+str(n),'/I'+str(common)]
    if real:flags+=['/DPSQ_REAL_OUTFITS']
    for name in ('gate','gate_ostim','face','flow','hints','panel','stage','fabric','driver','driver_rex'):
        for config in ('opt','asan'):
            print('Checking Atelier',name,config,flush=True)
            exe=name+'-'+config+'.exe'
            layer=['/O2'] if config=='opt' else ['/Zi','/MD','/fsanitize=address','/O1']
            if name=='gate_ostim':layer.append('/DPSQ_TARGET_OSTIM=1')
            sp.run(['cl',*flags,*layer,('gate' if name=='gate_ostim' else name)+'.cpp',*(['vendor/pugixml.cpp'] if name=='stage' else []),'/Fe'+exe],cwd=work,check=True)
            if name=='hints':
                language=work/'Data/SKSE/Plugins/PSQ/Language.txt'
                language.parent.mkdir(exist_ok=True,parents=True)
                for i,code in enumerate(['cn','en','ja','tw','ko']):
                    language.write_text(code,'ascii')
                    sp.run([work/exe,str(i)],cwd=work,check=True)
            else:sp.run([work/exe],cwd=work,check=True)
            print('PASS Atelier',name,config,flush=True)

if __name__=='__main__':
    assert __debug__
    run(Path(__file__).resolve().parents[2],Path(sys.argv[1]).resolve(),Path(os.environ['PSQ_DEPS']).resolve())
