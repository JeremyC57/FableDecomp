# runtest.py TEST.cpp ROWOBJ PATTERN : compile+link+run a behaviour test against a row object (verify_and_land.behaviour_of)
import sys,os; sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); import verify_and_land as V
from pathlib import Path
t,obj,patt=sys.argv[1:4]; w=Path(os.path.dirname(os.path.abspath(obj)))
print(V.behaviour_of(V.vc71(open(t).read()),'t',patt,w,V.env(),sobj=obj))
