from inputs import *
import subprocess as sp
EXE=ROOT/'bin/PSQ-Yarin-BONOBODY.exe'
def preview(folder,view,layout,frames,w=1152,h=576,**kw):
    args=['--sample',ROOT/folder,w,h,view,layout,0]+list(frames)
    env=os.environ.copy()
    for k,v in kw.items():env['MORPH_'+k.upper()]=str(v)
    v=sp.run([str(EXE),*map(str,args)],cwd=ROOT,env=env,creationflags=sp.CREATE_NO_WINDOW)
    if v.returncode:
        print((ROOT/'ritual_error.txt').read_text(errors='replace'))
        v.check_returncode()
if __name__=='__main__':
    for folder,cam,pose in [('side',2,5.38),('front',1,5.38),('angle',6,5.38),('standing',6,0),('side0',2,0),('side1',2,5.92),('side2',2,5.19),('side3',2,3.66)]:
        preview('concept/'+folder,cam,4,[2.4],pose=pose)
    preview('concept/trans',6,1,[0,1.65,2.3,3.6,5.91,6.2,8.25,9.1,10.93],w=1254,h=627)
