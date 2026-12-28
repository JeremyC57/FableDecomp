import os,sys,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; import verify_and_land as V
R=Path(S+'/lanes/CB2/r/C_CPPFORM_1'); w=R/'em'; e=V.env()
import re
new={a:re.search(r'^// Leaf: (\S+)',(R/'e'/(a+'.cpp')).read_text(),re.M)[1] for a in (R/'in.txt').read_text().split()}
ps=open('rebuild/build_candidates.ps1',encoding='latin-1').read()
for a,n in new.items():
    i=ps.index("Address = '%s'"%a); t=re.search(r"TestSource = '([^']*)'",ps[i:])[1]; o=w/(a+'.old.obj'); o.unlink(missing_ok=True)
    q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+W+'/rebuild/include',f'/Fo{o}',W+'/rebuild/tests/'+t],V.toolset_env(e))
    if not o.exists(): print(a,'no object',q.stdout[-200:]); continue
    u=subprocess.run(['python3',S+'/lanes/CB2/r/C_PGUI_1/unres.py',str(o)],capture_output=True,text=True).stdout.split('held:')[0]; print(a,'LINKS THE ROW' if n in u else 'own model')
