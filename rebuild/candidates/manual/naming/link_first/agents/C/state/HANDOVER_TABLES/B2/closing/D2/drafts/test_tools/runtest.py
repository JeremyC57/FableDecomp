"""runtest.py OBJDIR ROW..: compile in/C_CTCTAB_6/tests/ROW.cpp as verify_and_land.behaviour_of does, link alone (must fail: the test needs the row), then with OBJDIR/ROW.obj, run"""
import sys,os,re,subprocess
O,a=sys.argv[1],sys.argv[2:]; sys.argv=sys.argv[:1]; W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=L+'/d6/t/rebuild/include'; import verify_and_land as V
from pathlib import Path
T=Path(L+'/d6/rt'); T.mkdir(exist_ok=True); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); e=V.env()
for r in a:
    b=PS[PS.index("Address = '%s'"%r):]; b=b[:b.index('    }')]; pat=re.search(r"PassPattern = '([^']*)'",b)[1]
    p=Path(os.environ.get('TD',L+'/d6/tests'))/(r+'.cpp'); (T/(r+'.test.cpp')).write_text(p.read_text()); (T/(r+'.cpp')).write_text(V.vc71(open(os.environ.get('TSRC',L+'/d6/src/')+r+'.cpp',encoding='utf-8').read()))
    o=T/(r+'.t.obj'); x=T/(r+'.exe'); o.unlink(missing_ok=True); x.unlink(missing_ok=True)
    c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(T/(r+'.test.cpp'))],e)
    if not o.exists(): print(r,'TCC_FAIL','\n   '.join(re.findall(r'[^\n]*(?:error|warning) C\d+[^\n]*',c.stdout+c.stderr)[:12])); continue
    ln=lambda *q:V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',*map(str,q)],V.toolset_env(e))
    ln(o); alone=x.exists(); how='ALONE'
    if not alone:
        how='WITH-ROW'; l=ln(Path(O)/(r+'.obj'),o)
        if not x.exists(): print(r,'LINK_FAIL','\n   '.join(re.findall(r'(?:LNK\d+)[^\n]*',l.stdout)[:14])[:3000]); continue
    q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=60); print(r,'PASS' if q.returncode==0 and pat in q.stdout else 'FAIL rc=%d'%q.returncode,how,'' if q.returncode==0 and pat in q.stdout else q.stdout[-900:]+' want '+pat,flush=True)
