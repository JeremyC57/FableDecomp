#!/usr/bin/env python3
# mksbx.py <sbx dir> relpath=newfile ...: symlink sandbox of wt_DEF32 (FABLE_ROOT for grading rows that include other run rows);
# every directory on a replaced path is real, its other children symlinked; the replaced files are copies.
import os,sys,shutil
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; sb=os.path.abspath(sys.argv[1]); shutil.rmtree(sb,ignore_errors=True); os.makedirs(sb)
def expand(d):  # make sb/d real with symlinked children
    src=os.path.join(W,d); dst=os.path.join(sb,d)
    if os.path.islink(dst): os.unlink(dst)
    os.makedirs(dst,exist_ok=True)
    for n in os.listdir(src):
        if n==".git": continue
        p=os.path.join(dst,n)
        if not os.path.lexists(p): os.symlink(os.path.join(src,n),p)
expand("")
for x in sys.argv[2:]:
    rel,new=x.split("=",1); parts=rel.split("/")
    for i in range(1,len(parts)): expand("/".join(parts[:i]))
    p=os.path.join(sb,rel); os.unlink(p); shutil.copy(new,p)
print("sandbox",sb)
