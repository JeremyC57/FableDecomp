"""lnk.py TREE ADDR.. : compile k10/tst/<a>.cpp and link it with k10/f/<a>/<a>.obj; prints the errors"""
import sys,os,re,tempfile
from pathlib import Path
R=os.path.abspath(sys.argv[1]); av=sys.argv[2:]; K=Path('LANEROOT/p9_b4/k10'); os.environ['FABLE_ROOT']=R; os.chdir(R); sys.argv=['x']; sys.path[:0]=[R+'/tools/decomp_pipeline']; import verify_and_land as V
import subprocess
V.run_tool=lambda exe,args,e: subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args),capture_output=True,text=True,errors='replace',env=e,timeout=170,stdin=subprocess.DEVNULL)
for a in av:
    w=K/'f'/a; t=w/(a+'.t.obj'); x=w/(a+'.exe'); e=V.env()
    r=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%t,str(w/(a+'.test.cpp'))],e); print(a,'\n'.join(l for l in str(r.stdout).split('\n') if 'error' in l)[:1500])
    r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(w/(a+'.obj')),str(t)],V.toolset_env(e)); print('\n'.join(l[:260] for l in (r.stdout+r.stderr).split('\n') if 'error' in l))
