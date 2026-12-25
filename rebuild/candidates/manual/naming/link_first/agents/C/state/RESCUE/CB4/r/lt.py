"""lt.py KIT ROW...: one behaviour test of a kit draft against its trial object (qk/KIT/c/ROW.n.obj), with the linker's messages (run from wt_coord after `source e.sh`)"""
import sys,os,glob,subprocess
from pathlib import Path
W=os.getcwd(); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; w=Path(L+'r/lt'); w.mkdir(exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=L+f'qk/{K}/c'; e=V.env()
for a in sys.argv[2:]:
    t=open(glob.glob(L+f'in/{K}/tests/*/*/*_{a}_test.cpp')[0]).read(); tp=w/f'{a}.cpp'; tp.write_text(t); o=w/f'{a}.t.obj'; x=w/f'{a}.exe'; x.unlink(missing_ok=True); o.unlink(missing_ok=True)
    r=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(tp)],e)
    if not o.exists(): print(a,'CC',(r.stdout+r.stderr)[-900:]); continue
    n=L+f'qk/{K}/c/{a}.n.obj'; r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',n,str(o)],V.toolset_env(e))
    if not x.exists(): print(a,'LINK',(r.stdout+r.stderr)[-1800:]); continue
    r=subprocess.run(([V.WINE] if V.WINE else [])+[str(x)],capture_output=True,text=True,errors='replace',env=e); print(a,r.returncode,r.stdout.strip())
