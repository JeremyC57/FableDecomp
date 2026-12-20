#!/bin/bash
# cc.sh SRC : compile SRC in the experiment tree (vc71 path, BASE flags) and print the compiler errors
SRC=$(realpath $1); source "${B_ENV:?set B_ENV to the producer env file}"; export FABLE_ROOT=$S/p9_b2/x; cd $FABLE_ROOT
python3 -I -B -c "
import sys;sys.path.insert(0,'tools/decomp_pipeline');import verify_and_land as V
from pathlib import Path
t=V.vc71(open('$SRC').read()); w=Path('$S/p9_b2/try/cc'); w.mkdir(exist_ok=True); sp=w/'a.cpp'; sp.write_text(t)
cp=V.cl(['/nologo','/c']+V.BASE_FLAGS+V.row_defines(V.BASE_FLAGS)+['/Fo'+str(w/'a.obj'),str(sp)],V.env())
o=cp.stdout if isinstance(cp.stdout,str) else cp.stdout.decode(errors='replace'); print('\n'.join(l for l in o.splitlines() if 'error' in l)[:3000])"
