#!/bin/bash
# cc.sh SRC : compile SRC in the experiment tree (vc71 path, BASE flags) and print the compiler errors
SRC=$(realpath $1); source /opt/fable_lane/p9_b6.env; export FABLE_ROOT=${CCROOT:-$S/p9_b6/x}; cd $FABLE_ROOT
timeout -k 5 90 python3 -I -B -c "
import sys;sys.path.insert(0,'tools/decomp_pipeline');import verify_and_land as V
from pathlib import Path
import re; XF=re.search(r'^//[ \t]*Flags:[ \t]*(.*)', open('$SRC').read(), re.M); XF=XF.group(1).split() if XF else []; t=V.vc71(open('$SRC').read()); w=Path('$S/p9_b6/try/cc'); w.mkdir(exist_ok=True); sp=w/'a.cpp'; sp.write_text(t)
cp=V.cl(['/nologo','/c']+V.BASE_FLAGS+XF+V.row_defines(V.BASE_FLAGS+XF)+['/Fo'+str(w/'a.obj'),str(sp)],V.env())
o=cp.stdout if isinstance(cp.stdout,str) else cp.stdout.decode(errors='replace'); print('\n'.join(l for l in o.splitlines() if 'error' in l)[:3000])"
