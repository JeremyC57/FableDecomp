"""anystrong.py KDIR.. : after selpick.py (outside objects in KDIR/wo): names that the kit's objects had strong at HEAD and emit pick-any now, and that an outside landed object still defines
strongly: gate step 6b stops on them ("selection 1 -> 2 (pickany) v .. (strong)"), whatever the bytes. The outside row has to become pick-any too, or its kit has to land first."""
import sys,os,glob; sys.path.insert(0,'LANEROOT/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import harmless_copy as H
for k in sys.argv[1:]:
    B='LANEROOT/p9_b4/%s/'%k; rows=open(B+'rows.txt').read().split(); N=set(); c=0
    for a in rows:
        if not all(os.path.exists(B+d+'/%s.obj'%a) for d in 'hn'): continue
        sel=lambda o:{x[0]:o.sel.get(x[2],0) for x in o.sym.values() if x[2]>0 and x[4]==2}
        h,n=sel(H.Obj(B+'h/%s.obj'%a)),sel(H.Obj(B+'n/%s.obj'%a)); N|={s for s,v in n.items() if v==2 and h.get(s,2)!=2}
    fs=glob.glob(B+'wo/**/*.obj',recursive=True)
    for f in fs:
        o=H.Obj(f)
        for x in o.sym.values():
            if x[0] in N and x[2]>0 and x[4]==2 and o.sel.get(x[2],0)!=2 and not any(r in f for r in rows): print('STOP',k,os.path.relpath(f,B),'strong',x[0][:150]); c+=1
    print('anystrong',k,len(N),'names',len(fs),'outside objects',c,'STOP')
