# ccraw.py SRC OBJ FLAGS.. : cl with exactly these flags (no base /O2), for experiments only
import sys,os
from pathlib import Path
sys.dont_write_bytecode=True
sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); import verify_and_land as V
V.use_toolset(''); r=V.cl(['/nologo','/c']+sys.argv[3:]+[f'/Fo{sys.argv[2]}',sys.argv[1]],V.env()); print('rc',r.returncode,(r.stdout or '')[-300:].replace('\n',' '))
