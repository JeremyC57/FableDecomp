# linkmode.py KIT...: for every changed test of k/KIT.patch: does the test link alone (model) or need the row object, at HEAD and in the kit
import os,sys,re,subprocess
from pathlib import Path
W=os.environ['W'];L=os.environ['L'];os.chdir(W);sys.path[:0]=[W+'/tools/decomp_pipeline'];ks=sys.argv[1:];sys.argv=['x'];import verify_and_land as V
T=Path(L+'/lm');T.mkdir(exist_ok=True)
def alone(txt,n,inc):
    os.environ['FABLE_HDR_OVERLAY']=inc; e=V.env(); p=T/(n+'.cpp');o=T/(n+'.obj');x=T/(n+'.exe');p.write_text(txt)
    for q in(o,x): q.unlink(missing_ok=True)
    V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(p)],e)
    if not o.exists(): return 'nocompile'
    V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(o)],V.toolset_env(e)); return 'model' if x.exists() else 'links-row'
for k in ks:
    st=L+'/sroot/codex_review/kits/'+k+'/stage'
    for f in re.findall(r'(?m)^diff --git a/(rebuild/tests/\S+)',open(L+'/k/'+k+'.patch',errors='replace').read()):
        a=re.search(r'_([0-9a-f]{8})_test',f)[1]; h=subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True).stdout; n=open(st+'/'+f).read()
        r=lambda t:'includes-row' if re.search(r'#include "[^"]*(src/compiled|%s)'%a,t) else None
        print(k,a,r(h) or alone(h,'h'+a,W+'/rebuild/include'),'->',r(n) or alone(n,'n'+a,st+'/rebuild/include' if os.path.isdir(st+'/rebuild/include') else W+'/rebuild/include'),flush=True)
