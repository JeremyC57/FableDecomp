"""one.py TEST.cpp : compile a test as the verifier does, with the stage's text; run it, output to stdout; link map beside it"""
import sys,os; sys.path.insert(0,os.environ['S']+'/keep/ED6/U3/tests'); from lib7 import *; from pathlib import Path
RUN=os.environ['S']+'/lanes/ED2/n1/w/U3T/'; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; os.environ['FABLE_HDR_OVERLAY']=RUN+'st/rebuild/include'; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
a=sys.argv[1]; b=Path(RUN+'one.obj'); e=V.env(); p=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%b,a],e); print((p.stdout or '')[-800:]) if p.returncode else 0
x=Path(RUN+'one.exe'); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/map:one.map','/out:%s'%x,str(b)],V.toolset_env(e)); print(l.stdout[-800:]); r=V.subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e); print(r.returncode,r.stdout[:3000],r.stderr[-1800:])
