"""dbgtest.py ADDR INCDIR ROW.obj TEST.cpp WORKDIR: compile, link and run one test beside a row object, print everything"""
import sys,os,subprocess; sys.dont_write_bytecode=True; from pathlib import Path
W=os.environ['FABLE_ROOT']; sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
a,inc,obj,test,w=sys.argv[1:]; w=Path(w).resolve(); w.mkdir(parents=True,exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=inc; e=V.env()
tp=w/(a+'.test.cpp'); tp.write_text(open(test).read()); o=w/(a+'.t.obj'); x=w/(a+'.exe')
r=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(tp)],e); print('\n'.join(l for l in (r.stdout or '').split('\n') if 'error' in l)[:2000])
r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,obj,str(o)],V.toolset_env(e)); print((r.stdout or '')[:4000])
if x.exists():
    r=subprocess.run(([V.WINE] if V.WINE else [])+[str(x)],capture_output=True,text=True,errors='replace',env=e); print('rc',r.returncode,r.stdout,r.stderr[-300:])
