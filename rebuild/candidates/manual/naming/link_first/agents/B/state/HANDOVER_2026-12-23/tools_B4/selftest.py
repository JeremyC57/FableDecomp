"""selftest.py TREE ADDR.. : does the row's test link without the row's object (= a model)?"""
import sys,os,re,subprocess
from pathlib import Path
R=os.path.abspath(sys.argv[1]); av=sys.argv[2:]; K=Path('LANEROOT/p9_b4/k10'); os.environ['FABLE_ROOT']=R; os.chdir(R); sys.argv=['x']; sys.path[:0]=[R+'/tools/decomp_pipeline']; import verify_and_land as V,glob
V.run_tool=lambda exe,args,e: subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args),capture_output=True,text=True,errors='replace',env=e,timeout=170,stdin=subprocess.DEVNULL)
w=K/'st'; w.mkdir(exist_ok=True)
for a in av:
    t=K/'tst'/(a+'.cpp'); own=t.exists(); t=t if own else Path(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]); o=w/(a+'.obj'); x=w/(a+'.exe'); o.unlink(missing_ok=True); x.unlink(missing_ok=True); e=V.env()
    V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(t)],e); r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(o)],V.toolset_env(e)); print(a,'new test' if own else 'landed test','MODEL' if x.exists() else 'links with the row',flush=True)
