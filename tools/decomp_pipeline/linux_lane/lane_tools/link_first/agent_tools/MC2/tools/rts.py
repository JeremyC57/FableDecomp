import sys,os
from pathlib import Path
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline'); import verify_and_land as V
e=V.env(); a=sys.argv[1]; W=Path(os.environ['FABLE_P5_WORK'])
t=W/'tests'/(a+'_test.cpp'); w=W/'tw'/a; w.mkdir(parents=True,exist_ok=True)
print(a,V.behaviour_of(V.vc71(t.read_text()),a,a+'_TEST PASS',w,e,sobj=W/'q'/a/(a+'.obj')))
