import sys,os
from pathlib import Path
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline'); import verify_and_land as V
e=V.env()
for a in sys.argv[1:]:
    t=Path(os.environ['FABLE_P5_WORK'])/'tests'/(a+'_test.cpp'); w=Path(os.environ['FABLE_P5_WORK'])/'tw'/a; w.mkdir(parents=True,exist_ok=True)
    r=V.behaviour_of(V.vc71(t.read_text()),a,a+'_TEST PASS',w,e)
    print(a,r)
