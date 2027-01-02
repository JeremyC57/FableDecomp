"""runtest.py OBJ TESTCPP PASS WORKDIR : compiles the test and links it with the object, as behaviour_of's second way; prints PASS / FAIL / LINK_FAIL and the output"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
e=V.env(); V.use_toolset(''); w=os.path.abspath(A[3]); os.makedirs(w,exist_ok=True); open(w+'/t.cpp','w',encoding='utf-8').write(V.vc71(open(A[1],encoding='utf-8').read()))
R=os.environ.get('REUSE')=='1' and os.path.exists(w+'/t.obj')   # the same test again with another object (varm.py)
for x in('/t.obj','/t.exe')[R:]: os.path.exists(w+x) and os.remove(w+x)
c=subprocess.CompletedProcess([],0,'','') if R else V.cl(['/nologo','/c','/Od','/W3','/Fo'+w+'/t.obj',w+'/t.cpp'],e); k=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:'+w+'/t.exe',os.path.abspath(A[0]),w+'/t.obj'],V.toolset_env(e))
if c.returncode or k.returncode or not os.path.exists(w+'/t.exe'): print('LINK_FAIL',(c.stdout or '')[-2500:],(k.stdout or '')[-1500:]); sys.exit(1)
try: r=subprocess.run(([V.WINE] if V.WINE else [])+[w+'/t.exe'],cwd=w,capture_output=True,text=True,errors='replace',env=e,timeout=float(os.environ.get('RUN_MAX','60'))); ok=r.returncode==0 and A[2] in r.stdout; print('PASS' if ok else 'FAIL',r.returncode,r.stdout.strip()[:int(os.environ.get("OUT","1500"))])
except subprocess.TimeoutExpired as x: print('FAIL endless',(x.stdout or b'')[:3000].decode('latin1'))
