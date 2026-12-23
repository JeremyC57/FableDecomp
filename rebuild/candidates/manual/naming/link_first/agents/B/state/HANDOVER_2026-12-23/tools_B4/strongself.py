"""strongself.py KDIR.. : names that a kit object defines strongly now and did not at HEAD, and that a landed row outside the kit defines too (read from the shared orphan cache,
nothing is written there). Gate step 6b stops on such a pair when the outside copy is pick-any and the home strong (B_LAST_1: ~DatagrammPacket)."""
import sys,os,glob,collections; sys.path.insert(0,'LANEROOT/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import harmless_copy as H
O='LANEROOT/orphan_cache/'; new=collections.defaultdict(set)
for k in sys.argv[1:]:
    B='LANEROOT/p9_b4/%s/'%k; rows=set(open(B+'rows.txt').read().split()); N=set(); miss=0
    for a in rows:
        d='n/%s.obj'%a if os.path.exists(B+'n/%s.obj'%a) else 'out/_work/obj/%s.new.obj'%a; h='h/%s.obj'%a if os.path.exists(B+'h/%s.obj'%a) else 'out/_work/obj/%s.head.obj'%a
        if not (os.path.exists(B+d) and os.path.exists(B+h)): miss+=1; continue
        sel=lambda o:{x[0]:o.sel.get(x[2],0) for x in o.sym.values() if x[2]>0 and x[4]==2 and x[0][:1]=='?'}
        hh,n=sel(H.Obj(B+h)),sel(H.Obj(B+d)); N|={s for s,v in n.items() if v==1 and hh.get(s)!=1}
    new[k]=(rows,N); print('strongself',k,len(N),'strong names new,',miss,'rows without objects')
best={}
for e in os.scandir(O):
    a=e.name.split('.')[0]; t=e.stat().st_mtime
    if a not in best or t>best[a][0]: best[a]=(t,e.path)
for a,(t,p) in sorted(best.items()):
    d=open(p,errors='replace').read().split('\n')
    for k,(rows,N) in new.items():
        if a in rows: continue
        for l in d:
            q=l.split('\t')
            if any(x in N for x in q) and any(x in ('D','d','defines','def','1') for x in q): print('LOOK',k,a,l[:170])
