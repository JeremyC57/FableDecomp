# tests_hw.py KDIR ADDR... : every row's test (p/<a>_test.cpp or the landed one) against KDIR/no/<a>.obj, in hw
import sys,os,re
from pathlib import Path
H='/opt/fable_lane/p9_b7/hw'; K=sys.argv[1]; os.chdir(H); sys.path[:0]=[H+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); w=Path(K+'/tw'); w.mkdir(exist_ok=True); PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for a in sys.argv[2:]:
    g=lambda n: a+'_TEST PASS' if n=='PassPattern' else ''
    t=K+'/p/%s_test.cpp'%a; t=t if os.path.exists(t) else 'rebuild/tests/'+g('TestSource')
    print(a,V.behaviour_of(open(t,encoding='utf-8',errors='replace').read(),a,g('PassPattern'),w,e,Path(K+'/no/%s.obj'%a)),flush=True)
