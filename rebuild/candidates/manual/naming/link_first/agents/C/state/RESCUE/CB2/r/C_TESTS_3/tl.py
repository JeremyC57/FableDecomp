# tl.py ROW TEST.cpp [OLD NEW] : HEAD's row (with one replacement) with this test: compile, link, run
import os,sys,re,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
X=Path(S+'/lanes/CB2/r/C_TESTS_3'); w=X/'em'; w.mkdir(exist_ok=True); e=V.env()
FL=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
def head(p): return subprocess.run(['git','show','HEAD:'+p],capture_output=True,check=True).stdout.decode('latin-1')
def flags(a):
    ps=open('rebuild/build_candidates.ps1',encoding='latin-1').read(); i=ps.index("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",ps[i:ps.index('\n    }',i)]); return [x for x in (m[1].split() if m else []) if x not in ('/O2','/Oy','/W3')]
def go(a,T,old='',new='',tag='x',src=None):
    if src is None: p=[f for f in FL if f.endswith('_%s.cpp'%a)][0]; src=head(p)
    for _ in range(3):   # a row that only includes another row's file: that text in its place
        m=re.search(r'#include "\.\./src/compiled/(\S+)"\n?',src)
        if not m: break
        src=src.replace(m[0],head('rebuild/src/compiled/'+m[1]))
    if old:
        if src.count(old)<1: return 'COUNT 0'
        src=src.replace(old,new,1)
    c=w/f'{a}.{tag}.u.cpp'; o=w/f'{a}.{tag}.u.obj'; t=w/f'{a}.{tag}.t.cpp'; to=w/f'{a}.{tag}.t.obj'; exe=w/f'{a}.{tag}.exe'; [q.unlink(missing_ok=True) for q in (o,to,exe)]
    c.write_text(src,encoding='latin-1')
    r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(c),str(o)]+flags(a)+['-I'+W+'/rebuild/include'],capture_output=True,text=True)
    if not o.exists(): return 'COMPILE '+(r.stdout+r.stderr)[-600:]
    t.write_text(Path(T).read_text(encoding='latin-1'),encoding='latin-1')
    q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+W+'/rebuild/include',f'/Fo{to}',str(t)],V.toolset_env(e))
    if not to.exists(): return 'TEST COMPILE '+q.stdout[-700:]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(o),str(to)],V.toolset_env(e))
    if not exe.exists(): return 'LINK '+l.stdout[-900:]
    warn=' '.join(x for x in l.stdout.split('\n') if 'warning' in x)[:300]
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=25); return (r.returncode,(r.stdout.strip().split('\n') or [''])[-1][:100],r.stderr.strip()[-120:] if r.returncode else '',warn)
    except subprocess.TimeoutExpired: return 'TIMEOUT'
def go_text(a,T,src,tag): return go(a,T,tag=tag,src=src)
if __name__=='__main__': print(a_[1],go(a_[1],a_[2],*(x.replace('\\n','\n') for x in a_[3:5])),flush=True)
