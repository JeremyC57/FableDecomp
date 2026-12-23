"""clerr.py SRC ADDR [flags]: (env3, cwd wt3) compile as one.py does, print the compiler's error lines"""
import os,re,sys,tempfile
R=os.environ['FABLE_ROOT']; sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all']; sys.dont_write_bytecode=True
from pathlib import Path
import verify_and_land as V,pk_all
s,a=sys.argv[1:3]; t=open(s,encoding='utf-8').read(); m=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M); n=pk_all.tables()[2][a]
w=Path(tempfile.mkdtemp(dir='SCRATCH'))
V0=V.cl
def cl(*x,**k):
    c=V0(*x,**k); print("\n".join(l[:260] for l in ((c.stdout or "")+(c.stderr or "")).split("\n") if "error" in l or c.returncode)[:1500]); return c
V.cl=cl
r=V.parity_of(V.vc71(t),a,m.group(1),pk_all.rd(int(a,16),n),w,V.env(),extra=sys.argv[3:]); print(r[0])
