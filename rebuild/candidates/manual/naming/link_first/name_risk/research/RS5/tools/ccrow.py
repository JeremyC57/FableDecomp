"""ccrow.py: compile a changed copy of a row's source (in RS5/work/cc) with the row's own flags, and compare the object with the snapshot object
under the renames that follow from position. No tree is written."""
import os,sys,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
os.environ.update(FABLE_ROOT=S+'/wt_gen',FABLE_VC71=S+'/wine/vc71rtm',FABLE_WINE='wine',FABLE_OBJDUMP='objdump',WINEPREFIX=S+'/wine/prefix2',WINEARCH='win32',WINEDEBUG='-all',
  WINEDLLOVERRIDES='mscoree,mshtml=',DISPLAY='',LANDVERIFY_WORK=S+'/research/RS5/work/lv',VC71_QFE=S+'/wine/vc71',PYTHONDONTWRITEBYTECODE='1',
  FABLE_THIRDPARTY=S+'/thirdparty',FABLE_SDK=S+'/sdk',FABLE_VS2003_INCLUDE=S+'/sdk/vs2003/include',FABLE_DXSDK_SUM2004=S+'/sdk/dxsdk_sum2004',FABLE_WINDDK_INC=S+'/wine/winddk/3790.1830/inc/wnet')
os.makedirs(os.environ['LANDVERIFY_WORK'],exist_ok=True)
sys.dont_write_bytecode=True
from copies import *
sys.path.insert(0,W+'/tools/decomp_pipeline')
import verify_and_land as V
TMO=int(os.environ.get('TMO','8'))
def killmine():
    # only a cl.exe whose command line names this folder
    for p in os.listdir('/proc'):
        if p.isdigit():
            try: c=open('/proc/%s/cmdline'%p,'rb').read()
            except OSError: continue
            if b'cl.exe' in c and b'RS5' in c and b'work' in c and b'cl.exe\0/nologo' in c: os.kill(int(p),15)
def compile(a,text,tag='new',inc=None):
    d=ME+'/work/cc/'+tag; os.makedirs(d,exist_ok=True)
    kind,want,fl=rows[a][0],rows[a][1],rows[a][2].split()
    c='%s/%s.cpp'%(d,a); o='%s/%s.obj'%(d,a)
    if os.path.exists(o): os.unlink(o)
    open(c,'w',encoding='utf-8').write(V.vc71(text))
    V.use_toolset(want); e=V.toolset_env(V.env()); exe=str(V.CL_EXE)
    I=['/I'+V.wpath(x) for x in (inc or [])]
    try: r=subprocess.run(['nice','-n','10',V.WINE,exe,'/nologo','/c']+I+fl+['/Fo'+V.wpath(o),V.wpath(c)],capture_output=True,text=True,errors='replace',env=e,cwd=W,timeout=TMO)
    except subprocess.TimeoutExpired:
        killmine(); V.use_toolset(''); return None,['timeout']
    V.use_toolset('')
    if not os.path.exists(o): return None,[l for l in (r.stdout+r.stderr).split('\n') if 'error' in l][:4]
    return L.Obj(open(o,'rb').read()),[]
def shape(o):
    """[(name,kind,section flags,data with relocations blanked,[(offset,type,name)])] for each section with an external/static symbol"""
    out=[]
    for k in range(1,len(o.secs)+1):
        nm=o.secs[k-1][0].rstrip(b'\0').decode()
        if nm.startswith('.debug') or nm=='.drectve': continue
        d=bytearray(o.data(k)); R=[]
        for ra,si,rt in sorted(o.relocs(k)):
            R.append((ra,rt,o.syms[si][0]))
        syms=sorted((s[2],s[0]) for s in o.syms.values() if s[1]==k and s[3] in(2,3) and s[0]!=nm)
        out.append((nm,o.secs[k-1][9],bytes(d),R,syms))
    return out
def compare(old,new):
    """(equal?, {old name: new name}, first difference). Names pair by position; one old name must always get one new name and the reverse."""
    A,B=shape(old),shape(new)
    if len(A)!=len(B): return False,{},'%d sections, %d now'%(len(A),len(B))
    m={};rv={}
    def pair(x,y):
        if A0.sub('?A0x',x)==A0.sub('?A0x',y) : pass
        if x.startswith('$') or x.startswith('.'): return True
        if m.setdefault(x,y)!=y or rv.setdefault(y,x)!=x: return False
        return True
    # COMDAT order can change with the names: first try in order, else match by content
    def key(s): return (s[0],s[1],s[2],tuple((r[0],r[1]) for r in s[3]),tuple(v for v,_ in s[4]))
    if [key(s) for s in A]!=[key(s) for s in B]:
        A.sort(key=key);B.sort(key=key)
        for x,y in zip(A,B):
            if key(x)!=key(y): return False,m,'code differs: %s | %s'%([n for _,n in x[4]][:1],[n for _,n in y[4]][:1])
    for x,y in zip(A,B):
        for (v,n),(w,k) in zip(x[4],y[4]):
            if not pair(n,k): return False,m,'two names: %s -> %s / %s'%(n,m.get(n),k)
        for (ra,rt,n),(rb,ru,k) in zip(x[3],y[3]):
            if not pair(n,k): return False,m,'two names: %s -> %s / %s'%(n,m.get(n),k)
    return True,{k:v for k,v in m.items() if bl(k)!=bl(v)},''
if __name__=='__main__':
    for a in sys.argv[1:]:
        o,e=compile(a,open(src[a],encoding='utf-8').read(),'head')
        print(a,'compiled' if o else e, compare(obj(a),o) if o else '')
