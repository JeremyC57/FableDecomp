import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
# mini.py FILE [overlay|-] [flags...]: compile a small experiment and list each function: size, calls
def go(p,ov=None,fl=()):
    if ov: os.environ['FABLE_HDR_OVERLAY']=ov
    else: os.environ.pop('FABLE_HDR_OVERLAY',None)
    V.use_toolset(''); o=p[:-4]+'.obj'
    cp=V.cl(['/nologo','/c','/O2','/Oy','/W3']+list(fl)+['/Fo'+o,p],V.env())
    if cp.returncode: print(cp.stdout[-800:]); return
    for m,x in funcs(o).items(): print('  ',x.n,m[:80],[y[2][:46] for y in x.rel])
if __name__=='__main__': go(os.path.abspath(sys.argv[1]),None if len(sys.argv)<3 or sys.argv[2]=='-' else sys.argv[2],sys.argv[3:])
