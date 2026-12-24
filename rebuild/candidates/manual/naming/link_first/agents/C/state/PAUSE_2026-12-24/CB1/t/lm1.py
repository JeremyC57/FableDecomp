# lm1.py ADDR...: does the HEAD test of a row link alone
import os,sys,subprocess
from pathlib import Path
A=sys.argv[1:]; W=os.environ['W'];L=os.environ['L'];os.chdir(W);sys.path[:0]=[W+'/tools/decomp_pipeline'];sys.argv=['x'];import verify_and_land as V
T=Path(L+'/lm');T.mkdir(exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=W+'/rebuild/include'; e=V.env()
for a in A:
    f=subprocess.check_output(['git','ls-files','rebuild/tests/*_%s_test.cpp'%a],text=True).strip()
    p=T/(a+'.cpp');o=T/(a+'.obj');x=T/(a+'.exe');p.write_text(open(f).read())
    for q in(o,x): q.unlink(missing_ok=True)
    r=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(p)],e)
    if not o.exists(): print(a,'nocompile',str(r)[:300]); continue
    r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(o)],V.toolset_env(e)); print(a,'model' if x.exists() else 'links-row '+str(r)[:600])
