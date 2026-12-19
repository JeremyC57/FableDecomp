import sys,os; sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); import verify_and_land as V
from pathlib import Path
t=open(sys.argv[1]).read(); w=Path(os.path.dirname(os.path.abspath(sys.argv[1])))/'w'; sp=w/'dbg.cpp'; sp.write_text(V.vc71(t))
cp=V.cl(['/nologo','/c']+V.BASE_FLAGS+V.row_defines(V.BASE_FLAGS)+[f'/Fo{w}/dbg.obj',str(sp)],V.env())
print(getattr(cp,'stdout',cp))
