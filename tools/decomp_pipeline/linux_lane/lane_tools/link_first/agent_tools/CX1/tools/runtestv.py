import sys,os,subprocess; sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); import verify_and_land as V
from pathlib import Path
t,obj=sys.argv[1:3]; w=Path(os.path.dirname(os.path.abspath(obj))); e=V.env()
tp=w/'t.test.cpp'; tp.write_text(V.vc71(open(t).read())); tobj=w/'t.t.obj'; exe=w/'t.exe'
tc=V.cl(["/nologo","/c","/Od","/W3",f"/Fo{tobj}",str(tp)],e); print((tc.stdout or '')[-3000:])
lk=V.run_tool(V.VC/"bin"/"link.exe",["/nologo",f"/out:{exe}",str(obj),str(tobj)],V.toolset_env(e)); print((lk.stdout or '')[-3000:], (lk.stderr or '')[-1000:])
