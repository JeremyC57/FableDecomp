# ctl.py [ROW..] : every row's own object with its new test (must pass), then with one error at a time in the row (the test must FAIL, not merely fail to link)
import os,sys,re,subprocess
assert os.environ.get("FABLE_ROOT"),"run e.sh first"
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_NULLCHAR_1'); w=R/'em'; w.mkdir(exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env()
E={}
for l in (R/'ctl.txt').read_text().split('\n'):
    if l.strip(): a,x,y=l.split(' | '); E.setdefault(a,[]).append((x.replace('\\n','\n'),y.replace('\\n','\n')))
def run(exe):
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); return r.returncode,(r.stdout.strip().split('\n') or [''])[-1][:80]
    except subprocess.TimeoutExpired: return 'timeout',''
GR={q[0]:q[3].split() for q in (l.rstrip('\n').split('\t') for l in (open(S+'/lanes/CB2/extra/C_NULLCHAR_1/CATALOG_EDITS.tsv') if os.path.exists(S+'/lanes/CB2/extra/C_NULLCHAR_1/CATALOG_EDITS.tsv') else ())) if len(q)>3 and q[1]=='CompilerFlags'}
inc=['-I'+str(R/'inc'),'-I'+W+'/rebuild/include']
n=c=0
for a in a_[1:] or sorted(p.stem for p in (R/'et').glob('*.cpp')):
    U=(R/'e'/(a+'.cpp')).read_text(encoding='latin-1'); T=(R/'et'/(a+'.cpp')).read_text(); own=re.search(r'#include "\.\./src/compiled/\S+"',T)
    for x,y in [('','')]+E.get(a,[]):
        if x and U.count(x)!=1: print('COUNT',a,repr(x),U.count(x)); continue
        cpp=w/(a+'.u.cpp'); obj=w/(a+'.u.obj'); tc=w/(a+'.t.cpp'); to=w/(a+'.t.obj'); exe=w/(a+'.exe'); [p.unlink(missing_ok=True) for p in (obj,to,exe)]
        src=U.replace(x,y) if x else U; cpp.write_text(src,encoding='latin-1')
        r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(cpp),str(obj)]+GR.get(a,[])+inc,capture_output=True,text=True)
        if not obj.exists(): print('COMPILE',a,x[:50],(r.stdout+r.stderr)[-300:]); continue
        tc.write_text(T.replace(own.group(0),'#include "%s"'%cpp.name) if own else T)
        q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+str(R/'inc'),'/I'+W+'/rebuild/include',f'/Fo{to}',str(tc)],V.toolset_env(e))
        if not to.exists(): print('TEST COMPILE',a,q.stdout[-600:]); break
        l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}']+([] if own else [str(obj)])+[str(to)],V.toolset_env(e))
        z=run(exe) if exe.exists() else ('LINK',l.stdout[-500:]); good=z[0]==0
        if x: n+=1; c+=not good and z[0]!='LINK'
        print(('MISSED ' if good else 'caught ') if x else ('good ' if good else 'BAD TEST '),a,repr(x[:60]),z,flush=True)
        if not x and not good: break
print('CONTROLS',n,'caught',c)
