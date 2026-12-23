"""t1.py KDIR ADDR.. : run KDIR/tests/ADDR_test.cpp against the trial object try/g3_ADDR/ADDR.obj in wt3 (as kit_tests.py does)"""
import os,sys,re
from pathlib import Path
W=os.environ['W']; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; k=sys.argv[1]; A=sys.argv[2:]; sys.argv=['x']; import verify_and_land as V
P=Path('/opt/fable_lane/p9_b6'); PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for a in A:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('\n    }')]; pp=re.search(r"PassPattern = '([^']*)'",b)[1]; w=P/'try/t1'/a; w.mkdir(parents=True,exist_ok=True)
    print(a,V.behaviour_of((P/k/'tests'/(a+'_test.cpp')).read_text(),a,pp,w,V.env(),P/f'try/g3_{a}/{a}.obj'))
