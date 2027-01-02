"""join.py STAGE ROW OBJ.. : the test of ROW linked with several objects in one program"""
import sys,os; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import shutil,subprocess
from pathlib import Path
T0=os.path.abspath(A[0]); a=A[1]; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
wk=Path(T0+'/jw%d'%os.getpid()); wk.mkdir(); V.use_toolset(C()[a].get('Compiler','')); cap=[]; rt=V.run_tool
def keep(x,ar,en): r=rt(x,ar,en); cap.append((x,ar,en)) if 'link' in str(x).lower() else None; return r
V.run_tool=keep; mo=wk/'m.obj'; shutil.copy(T0+'/on/%s.obj'%a,mo); (wk/(a+'.cpp')).write_text(V.vc71(open(W+'rebuild/src/compiled/'+C()[a]['Source'],encoding='utf-8',errors='replace').read()),encoding='utf-8')
print('unit',V.behaviour_of(open(T0+'/rebuild/tests/'+C()[a]['TestSource']).read(),a,C()[a]['PassPattern'],wk,V.env(),mo))
x0,L,en=cap[-1]; exe=Path([x[5:] for x in L if x.startswith('/out:')][0]); exe.unlink(missing_ok=True); m=[x for x in L if x.endswith('m.obj')]; assert len(m)==1,L
N2=[]
for i,o in enumerate(A[2:]): shutil.copy(o,wk/('o%d.obj'%i)); N2.append(m[0].replace('m.obj','o%d.obj'%i))
L2=[y for x in L for y in (N2 if x==m[0] else [x])]; r=rt(x0,L2,en)
if not exe.exists(): print('NO LINK',str(r)[:1500])
else: q=subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)],capture_output=True,text=True,errors='replace',stdin=subprocess.DEVNULL,env=V.env(),timeout=25); print('separate objects: exit',q.returncode&0xffffffff,repr(q.stdout[:200]))
shutil.rmtree(wk)
