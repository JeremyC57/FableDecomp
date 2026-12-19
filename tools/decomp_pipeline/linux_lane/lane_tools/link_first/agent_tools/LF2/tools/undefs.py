# undefs.py OLD.obj NEW.obj : external (undefined) and defined-external symbol diff
import sys,os
sys.path.insert(0,os.environ['S']+'/wt_mc1/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
def ext(o):
    syms=pk_all.coff(o)[0]; u=set(); d=set()
    for s in syms.values():
        if s['cls']==2:
            (u if s['sec']==0 else d).add(s['name'])
    return u,d
(ua,da),(ub,db)=ext(sys.argv[1]),ext(sys.argv[2])
for x in sorted(ua-ub): print('-U',x)
for x in sorted(ub-ua): print('+U',x)
for x in sorted(da-db): print('-D',x)
for x in sorted(db-da): print('+D',x)
