# clc.py <src.cpp> <out.obj> [extra flags...]: one /O2 /Oy /W3 row compile the vland way (FABLE_ROOT, FABLE_HDR_OVERLAY from env); prints cl output on failure.
import sys,os
sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline')
import verify_and_land as V
src,obj=sys.argv[1:3]; extra=sys.argv[3:]
r=V.cl(["/nologo","/c"]+V.BASE_FLAGS+extra+V.ROW_DEFINES+[f"/Fo{obj}",src],V.env())
if r.returncode: print(r.stdout[-2000:]); sys.exit(1)
