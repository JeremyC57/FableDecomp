import os,sys,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; import verify_and_land as V
R=Path(S+'/lanes/CB2/r/C_PGUI_1/em'); os.environ['FABLE_HDR_OVERLAY']=str(R.parent/'inc'); e=V.env()
for n in ('right','never','twice','table','always'): print('0043cb60',n,V.behaviour_of((R/('cb_%s.cpp'%n)).read_text(),'cb_'+n,'0043cb60_TEST PASS',R,e))
