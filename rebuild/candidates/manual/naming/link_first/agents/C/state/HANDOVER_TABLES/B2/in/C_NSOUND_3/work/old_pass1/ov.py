"""ov.py SRCDIR TREE: SRCDIR/ROW.cpp laid over TREE/rebuild/src (a link farm onto lanes/CD2/tree); never writes through a link"""
import sys,os,glob,shutil
L='SCRATCH/lanes/CD2/'; W=L+'tree/rebuild/src'; T=sys.argv[2].rstrip('/')+'/rebuild/src'; A=L+'n3/'; assert os.path.realpath(sys.argv[2]).startswith(os.path.realpath(A)+'/')
def farm(d,w):
    if os.path.islink(d): os.unlink(d); os.mkdir(d); [os.symlink(w+'/'+x,d+'/'+x) for x in os.listdir(w)]
for f in glob.glob(sys.argv[1]+'/*.cpp'):
    r=os.path.basename(f)[:8]; a,b='/compiled/'+r[:2],'/'+r[2:4]
    farm(T,W); farm(T+'/compiled',W+'/compiled'); farm(T+a,W+a); farm(T+a+b,W+a+b)
    d=glob.glob(T+a+b+'/*_%s.cpp'%r); assert len(d)==1,(r,d); os.unlink(d[0]); shutil.copy(f,d[0])
