"""cc1.py SRC_or_ADDR OUT [flags of row] : one compile with the row's flags"""
import sys,os; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import subprocess
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; f=A[0] if A[0].endswith('.cpp') else W+P[A[0]]; c=C()[A[2]]; env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=c.get('Compiler') or '')
r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',os.path.abspath(f),os.path.abspath(A[1])]+(c.get('CompilerFlags') or '').split(),env=env,capture_output=True,text=True,stdin=subprocess.DEVNULL)
if r.returncode: print(A[0],(r.stdout+r.stderr)[-900:])
