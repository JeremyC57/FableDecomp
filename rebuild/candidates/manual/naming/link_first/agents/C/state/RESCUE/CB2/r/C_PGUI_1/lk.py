# lk.py ROW.. : link a test by hand with its row's object and print the linker's words
import os,sys,re
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_PGUI_1'); w=R/'lk'; w.mkdir(exist_ok=True); e=V.env()
for a in sys.argv[1:]:
    c=w/(a+'_t.cpp'); c.write_text(V.vc71((R/'et'/(a+'.cpp')).read_text())); o=w/(a+'_t.obj')
    r=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/O2','/EHsc','/W3',f'/Fo{o}',str(c)],V.toolset_env(e)); print(a,'cl',r.returncode,r.stdout[-300:])
    r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{w/(a+".exe")}',str(R/'e'/(a+'.obj')),str(o)],V.toolset_env(e)); print(a,'link',r.returncode,(r.stdout+r.stderr)[-1500:])
