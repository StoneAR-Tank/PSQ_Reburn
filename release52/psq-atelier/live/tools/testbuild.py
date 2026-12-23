from build import *
def run(name,args=(),check=True,flags=(),libs=()):
    init()
    include=stage('ostim')/'main/native'
    if name=='driver_rex':flags=(*flags,'/I'+str(TOOL/'sdk/source/third_party/CommonLibSSE-NG/include'))
    out=WORK/(name+'.exe')
    sp.run(['cl','/nologo','/O2','/EHsc','/permissive-','/Zc:preprocessor','/utf-8','/std:c++latest','/W4','/MD',
        '/I'+str(include),'/I'+str(PROJECT),*flags,str(LIVE/'tests'/(name+'.cpp')),*libs,'/Fe:'+str(out)],cwd=WORK,check=True)
    return sp.run([out,*args],cwd=WORK,check=check)
if __name__=='__main__':run(sys.argv[1],sys.argv[2:])
