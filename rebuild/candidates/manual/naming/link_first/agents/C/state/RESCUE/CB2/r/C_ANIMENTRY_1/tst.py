# tst.py [ROW..] : e/ROW.cpp with its test (et/ROW.cpp, else HEAD's) and the kit's headers: compile, link, run
import sys,os,subprocess
R=sys.argv[1:]; sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
A=tri.A; tl=tri.tl; V=tl.V; GR={'005e1020','005e2100'}; w=Path(A+'tw'); w.mkdir(exist_ok=True)
TL=subprocess.run(['git','ls-files','rebuild/tests'],capture_output=True,text=True).stdout.split()
def src(a):
    t=open(A+'e/%s.cpp'%a,encoding='latin-1').read(); import re
    m=re.search(r'#include "\.\./src/compiled/\S+_([0-9a-f]{8})\.cpp"\n?',t)
    return t.replace(m[0],open(A+'e/%s.cpp'%m[1],encoding='latin-1').read()) if m else t
def one(a):
    e=V.env(); c=w/(a+'.u.cpp'); o=w/(a+'.u.obj'); t=w/(a+'.t.cpp'); to=w/(a+'.t.obj'); x=w/(a+'.exe'); [q.unlink(missing_ok=True) for q in (o,to,x)]
    c.write_text(src(a),encoding='latin-1')
    p=[f for f in TL if f.endswith('_%s_test.cpp'%a)]
    T=open(A+'et/%s.cpp'%a,encoding='latin-1').read() if os.path.exists(A+'et/%s.cpp'%a) else tl.head(p[0])
    t.write_text(T,encoding='latin-1'); I=['-I'+A+'inc','-I'+tl.W+'/rebuild/include']
    r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(c),str(o)]+tl.flags(a)+(['/Gr'] if a in GR else [])+I,capture_output=True,text=True)
    if not o.exists(): return a,'COMPILE '+(r.stdout+r.stderr)[-300:]
    q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+A+'inc','/I'+tl.W+'/rebuild/include',f'/Fo{to}',str(t)],V.toolset_env(e))
    if not to.exists(): return a,'TEST COMPILE '+q.stdout[-500:]
    al='alone'; l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',str(to)],V.toolset_env(e))
    if not x.exists(): al='with the row'; l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',str(o),str(to)],V.toolset_env(e))
    if not x.exists(): return a,'LINK '+l.stdout[-700:]
    try: r=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=25); return a,al+' rc %d %s'%(r.returncode,(r.stdout.strip().split('\n') or [''])[-1][:120])
    except subprocess.TimeoutExpired: return a,'TIMEOUT'
with ThreadPoolExecutor(2) as ex:
    for a,r in ex.map(one,R or open(A+'in_all.txt').read().split()): print(a,r,flush=True)
