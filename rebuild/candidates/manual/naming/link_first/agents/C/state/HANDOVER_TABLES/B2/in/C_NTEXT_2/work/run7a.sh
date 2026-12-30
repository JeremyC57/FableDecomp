# run7.sh ROW..: builds the test of tests/ROW.cpp, links the row's own object (or OBJD) and runs it
source SCRATCH/lanes/CD2/ht.sh; cd $L/nt2; python3 - "$@" <<'P'
import sys,os,re,subprocess
from pathlib import Path
B='SCRATCH/lanes/CD2/nt2/'; W='SCRATCH/lanes/CD2/tree'
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
T=Path(B+'rt'); env=V.env(); OD=os.environ.get('OBJD',B+'obj/n'); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for r in sys.argv[1:]:
    b=PS[PS.index("Address = '%s'"%r):]; pat=re.search(r"PassPattern = '([^']*)'",b)[1]
    t=open(os.environ.get('TD',B+'tests')+f'/{r}.cpp').read(); (T/(r+'.test.cpp')).write_text(t); o=T/(r+'.t.obj'); x=T/(r+'.exe'); o.unlink(missing_ok=True); x.unlink(missing_ok=True)
    c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(T/(r+'.test.cpp'))],env)
    if not o.exists(): print(r,'TCC_FAIL','\n   '.join(re.findall(r'[^\n]*error C\d+[^\n]*',c.stdout+c.stderr)[:6])); continue
    k='SELF'; l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',str(o)],V.toolset_env(env)) if os.environ.get('SELFTOO') else None
    if not x.exists(): k='OBJ'; l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',f'{OD}/{r}.obj',str(o)],V.toolset_env(env))
    if not x.exists(): print(r,'LINK_FAIL',l.stdout[-900:]); continue
    q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=env,timeout=60); print(r,k if os.environ.get('SELFTOO') else '','PASS' if q.returncode==0 and pat in q.stdout else 'FAIL rc=%d %s'%(q.returncode,q.stdout[-900:]),flush=True)
P
