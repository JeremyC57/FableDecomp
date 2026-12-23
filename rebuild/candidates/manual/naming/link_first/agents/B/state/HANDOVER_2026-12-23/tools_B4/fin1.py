"""fin10.py : k10/src graded with catalog flags, then the row's test (landed, or k10/tst/<a>.cpp) against that object"""
import os,re,sys,subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S'];R=os.environ['FABLE_ROOT'];K=Path(S+'/p9_b4/k10');LT='tools/decomp_pipeline/linux_lane/lane_tools'; os.chdir(R); av=sys.argv[1:]; sys.path[:0]=[R+'/tools/decomp_pipeline']; sys.argv=['x']; import verify_and_land as V
V.run_tool=lambda exe,args,e: subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args),capture_output=True,text=True,errors='replace',env=e,timeout=170,stdin=subprocess.DEVNULL)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",m[1])); C[kv.get('Address')]=kv
for l in open(K/'flags.tsv'):
    q=l.rstrip('\n').split('\t'); C[q[0]]['CompilerFlags']=q[1]
def one(a):
    w=K/'f'/a; w.mkdir(parents=True,exist_ok=True); fl=[f for f in C[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
    d=w/(a+'.cpp'); d.write_text((K/'src'/(a+'.cpp')).read_text())
    r=subprocess.run([S+'/p9_b4/tools/probe.sh','nice','-n','10','python3','-B',LT+'/pk_all/one.py',str(d),a,str(w)]+fl,capture_output=True,text=True,timeout=3000); o=r.stdout+r.stderr; (w/'out').write_text(o)
    m=re.search(r'^grade (\S+)',o,re.M); nq=[l.split()[-1][:80] for l in o.split('\n') if re.match(r'\s+NEQ',l)]
    t=K/'tst'/(a+'.cpp'); t=t if t.exists() else Path('rebuild/tests/'+C[a]['TestSource']); ob=w/(a+'.obj')
    b=V.behaviour_of(t.read_text(),a,C[a]['PassPattern'],w,V.env(),ob); return a,(m[1] if m else 'NONE'),b,len(nq)
with ThreadPoolExecutor(1) as x:
    for r in x.map(one,av): print(*r,flush=True)
