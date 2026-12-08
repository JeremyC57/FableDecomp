# mkshadow.py <shadow> <worktree> rel=src ...: symlink farm of the worktree; each rel path becomes a real copy of src (parents real dirs).
import os,sys,shutil
sh,wt=sys.argv[1],sys.argv[2]; reps=dict(a.split('=',1) for a in sys.argv[3:])
if os.path.exists(sh): shutil.rmtree(sh)
need=set()
for r in reps:
    p=os.path.dirname(r)
    while p: need.add(p); p=os.path.dirname(p)
def farm(rel):
    d=os.path.join(sh,rel); os.makedirs(d,exist_ok=True)
    for e in os.listdir(os.path.join(wt,rel)):
        r=os.path.join(rel,e) if rel else e
        if r in need: farm(r)
        elif r in reps: shutil.copy(reps[r],os.path.join(sh,r))
        else: os.symlink(os.path.join(wt,r),os.path.join(sh,r))
    for r,s in reps.items():
        if os.path.dirname(r)==rel and not os.path.exists(os.path.join(sh,r)): shutil.copy(s,os.path.join(sh,r))
farm('')
