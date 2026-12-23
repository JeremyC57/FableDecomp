#!/bin/bash
# rt.sh ADDR...: compile a row and run its test as the landing does
cd $W; exec timeout 1200 nice -n 10 python3 - "$@" <<'P'
import sys,os,re,subprocess
from pathlib import Path
rows=sys.argv[1:]; sys.path[:0]=[os.environ['W']+'/tools/decomp_pipeline']; sys.argv=['x']; import verify_and_land as V
def _rt(exe,args,e):
    cmd=([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    for t in (60,170):
        try:
            r=subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=t,stdin=subprocess.DEVNULL)
            if r.returncode: print(((r.stdout or '')+(r.stderr or ''))[-1500:])
            return r
        except subprocess.TimeoutExpired: pass
    return subprocess.CompletedProcess(cmd,124,'','timeout')
V.run_tool=_rt; e=V.env(); T=Path(os.environ['L']+'/rt'); T.mkdir(exist_ok=True)
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for a in rows:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    o=T/(a+'.obj'); fl=[x for x in g('CompilerFlags').split() if x not in('/O2','/Oy','/W3')]
    r=subprocess.run(['timeout','200','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py','rebuild/src/compiled/'+g('Source'),str(o)]+fl,capture_output=True,text=True)
    if r.returncode: print(a,'ROW',r.stdout[-1500:]); continue
    print(a,V.behaviour_of(open('rebuild/tests/'+g('TestSource')).read(),a,g('PassPattern'),T,e,o),flush=True)
P
