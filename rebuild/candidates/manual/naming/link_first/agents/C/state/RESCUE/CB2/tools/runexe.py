# runexe.py EXE.. : a test program by hand, whole output (the runner and environment of verify_and_land.py)
import os,sys,subprocess
S=os.environ['S']; os.chdir(S+'/wt_cb2_h'); sys.path[:0]=['tools/decomp_pipeline']; A=sys.argv[1:]; sys.argv=['x']; import verify_and_land as V
for x in A: r=subprocess.run([V.WINE,x],capture_output=True,text=True,errors='replace',env=V.env(),timeout=30); print(x.split('/')[-1],r.returncode); print(r.stdout[-1500:])
