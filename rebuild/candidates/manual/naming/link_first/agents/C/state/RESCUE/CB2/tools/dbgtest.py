"""dbgtest.py KIT ROW TEST.cpp : links TEST.cpp with r/KIT/em/ROW.u.obj and prints all output (after ctl.py; e.sh first)"""
import os,sys,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; k,a,f=sys.argv[1:4]; sys.argv=['x']; import verify_and_land as V
R=Path(S+'/lanes/CB2/r/'+k); os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env(); to=R/'v/dbg.t.obj'; exe=R/'v/dbg.exe'; [p.unlink(missing_ok=True) for p in (to,exe)]
q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+str(R/'inc'),'/I'+W+'/rebuild/include',f'/Fo{to}',f],V.toolset_env(e)); print(q.stdout[-600:])
l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(R/'em'/(a+'.u.obj')),str(to)],V.toolset_env(e)); print(l.stdout[-400:])
r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); print(r.returncode,r.stdout[-3000:])
