"""src57.py: the test of 0057a5a5 on its own source, and on three copies of the source with one planted error each"""
import sys,os,subprocess
from pathlib import Path
S='SCRATCH'; L=S+'/lanes/CB3/'; H=S+'/wt_cb3_t'; os.environ.update(FABLE_HDR_OVERLAY=L+'nx1/mv/inc',S=S,W=H,FABLE_ROOT=H,FABLE_REPO=H); os.chdir(H); sys.path[:0]=[H+'/tools/decomp_pipeline']; sys.argv=['x']; sys.dont_write_bytecode=True
import verify_and_land as V, re; e=V.env(); T=Path(L+'nx1/x/s57'); T.mkdir(parents=True,exist_ok=True); I=L+'in/C_NTEXT_1/'
src=open(I+'src/0057a5a5.cpp').read(); test=open(I+'tests/0057a5a5.cpp').read()
for k,(a,b) in enumerate((('',''),('DeathRecoveryMarkerName = DEFAULT_DEATH_RECOVERY_MARKER_NAME;',''),('DeathRecoveryMarkerName = DEFAULT_DEATH_RECOVERY_MARKER_NAME;','DeathRecoveryMarkerName = DeathRecoveryMarkerName;'),('DeathRecoveryMarkerName = DEFAULT_DEATH_RECOVERY_MARKER_NAME;','DeathRecoveryMarkerName = DEFAULT_DEATH_RECOVERY_MARKER_NAME; FailQuestOnDeath = true;'))):
    (T/'row.cpp').write_text(src.replace(a,b) if a else src); (T/'t.cpp').write_text(re.sub(r'#include "\.\./src[^"]*"','#include "row.cpp"',test)); o=T/'t.obj'; x=T/'t.exe'; o.unlink(missing_ok=True); x.unlink(missing_ok=True)
    c=V.cl(['/nologo','/c','/Od','/W3','/I'+str(L+'nx1/mv/inc'),f'/Fo{o}',str(T/'t.cpp')],e)
    if not o.exists(): print('no object',c.stdout[-600:]); break
    lk=subprocess.run([V.WINE,str(V.VC/'bin'/'link.exe')]+V.tool_args(['/nologo',f'/out:{x}',str(o)]),capture_output=True,text=True,errors='replace',env=V.toolset_env(e),stdin=subprocess.DEVNULL)
    if not x.exists(): print('no exe',lk.stdout[-600:]); break
    q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=20,stdin=subprocess.DEVNULL); print('0057a5a5 source as it is' if not k else '0057a5a5 planted error %d'%k,q.stdout.strip())
