# nrtest.py ROW OBJ TEST FLAGS...: grade the new row's section against Fable.exe and run its behaviour test alone and linked with the row object (kit_tests.py's call)
import sys,os; from pathlib import Path
sys.path[:0]=['tools/decomp_pipeline','tools/decomp_pipeline/linux_lane/lane_tools']
import verify_and_land as V
a,o,t=sys.argv[1:4]; T=Path(os.environ['L'])/'nv'/('w_'+a); T.mkdir(exist_ok=True); import shutil; shutil.copy(o,T/(a+'.obj')); 
print(a,V.behaviour_of(open(t).read(),a,a+'_TEST PASS',T,V.env(),T/(a+'.obj')))
