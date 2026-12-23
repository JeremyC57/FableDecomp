# clmsg.py SRC FLAGS... : compile in hw, print messages
import sys,os,shutil
from pathlib import Path
H='LANEROOT/p9_b7/hw'; os.chdir(H); sys.path[:0]=[H+'/tools/decomp_pipeline']; a=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a
os.makedirs('SCRATCH/cl',exist_ok=True); t='SCRATCH/cl/t.cpp'; shutil.copy(a[1],t)
r=V.cl(['/nologo','/c']+(a[2:] or ['/O2','/Oy','/W3'])+['/I'+H+'/rebuild/include','/FoSCRATCH/cl/t.obj',t],V.env()); print((r.stdout or '')[-1800:],(r.stderr or '')[-300:])
