"""strongx.py KDIR : functions with external linkage and no COMDAT that a trial object defines besides the row's own function (scaffolding must stand in an anonymous namespace)"""
import sys
sys.path.insert(0,'LANEROOT/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
B='LANEROOT/p9_b4/%s/'%sys.argv[1]; own={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(B+'own.tsv')}
r=coff(B+'n/%s.obj'%next(iter(own))); print(type(r[0]),(r[0][0] if isinstance(r[0],list) else next(iter(r[0].items())))if len(sys.argv)>2 else '')
def st(p,a):
    secs,sy=coff(p)[:2]; out=set()
    for x in sy.values():
        if x['cls']==2 and x['sec']>0:
            s=secs[x['sec']-1] if isinstance(secs,list) else secs[x['sec']]
            fl=next((v for k,v in s.items() if k in('flags','ch','chars','characteristics')),None)
            assert fl is not None,s.keys()
            if not fl&0x1000 and fl&0x20: out.add(x['name'])
    return out
for a in own:
    import os
    if not os.path.exists(B+'n/%s.obj'%a): print('no obj',a); continue
    n=st(B+'n/%s.obj'%a,a)-{own[a]}; h=st(B+'h/%s.obj'%a,a)
    if n: print(a,'NEW' if n-h else 'at HEAD',sorted(n-h)[:4] or sorted(n)[:3])
