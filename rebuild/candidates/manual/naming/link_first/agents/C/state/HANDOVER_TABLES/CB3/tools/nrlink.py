# nrlink.py ROW OBJ TEST: links a behaviour test with a row object and prints the linker's messages
import sys,os,re,subprocess; from pathlib import Path
sys.path[:0]=['tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
o=V.run_tool
def rt(*x,**k):
    r=o(*x,**k); [print(l[:300]) for l in (r.stdout+r.stderr).splitlines() if re.search('error|unresolved',l)]; return r
V.run_tool=rt; a,ob,t=sys.argv[1:4]; T=Path(os.environ['L'])/'nv'/('w_'+a); T.mkdir(exist_ok=True); import shutil; shutil.copy(ob,T/(a+'.obj')); e=V.env()
print(a,V.behaviour_of(open(t).read(),a,(sys.argv[4:]or[a+'_TEST PASS'])[0],T,e,T/(a+'.obj')))
