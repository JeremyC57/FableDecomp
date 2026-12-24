"""tst.py CMPDIR ROW...: behaviour test of each row in the trial tree (as kit_tests.py, with the compiler's and the linker's messages)"""
import sys,os,re
from pathlib import Path
O=Path(sys.argv[1]); R=sys.argv[2:]; sys.path[:0]=['tools/decomp_pipeline']; sys.argv=['x']; import verify_and_land as V
M=[]
def _rt(exe,args,e):
    import subprocess
    r=subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args),capture_output=True,text=True,errors='replace',env=e,timeout=170,stdin=subprocess.DEVNULL); M.append(r.stdout+r.stderr); return r
V.run_tool=_rt
if hasattr(V,'cl'): _cl=V.cl; V.cl=lambda *a,**k:(lambda r:(M.append(r.stdout+r.stderr),r)[1])(_cl(*a,**k))
e=V.env(); PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); w=Path(os.environ['L']+'/tst'); w.mkdir(exist_ok=True)
for a in R:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    s=Path('rebuild/src/compiled')/g('Source'); (w/(a+'.cpp')).write_text(V.vc71(s.read_text(encoding='utf-8')),encoding='utf-8')
    o=w/(a+'.row.obj'); import subprocess; o.unlink(missing_ok=True)
    subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',str(s),str(o)]+[x for x in g('CompilerFlags').split() if x not in('/O2','/Oy','/W3')],capture_output=True,stdin=subprocess.DEVNULL)
    M.clear(); res=V.behaviour_of(open(next(x for x in ('rebuild/tests/'+g('TestSource'),os.environ['S']+'/wt_cb2/rebuild/tests/'+g('TestSource')) if os.path.exists(x))).read(),a,g('PassPattern'),w,e,o); print(a,res,g('TestSource'),flush=True)
    if res!='PASS': print('\n'.join(sorted(set('   '+l[:int(os.environ.get("CUT","330"))] for m in M for l in m.split('\n') if re.search(r'error|warning C4|fatal',l))))[:int(os.environ.get("CUT","330"))*30])
