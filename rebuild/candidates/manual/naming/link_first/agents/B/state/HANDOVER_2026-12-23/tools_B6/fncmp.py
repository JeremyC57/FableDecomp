"""fncmp.py DIR ADDR.. : functions of DIR/<a>.h.obj against DIR/<a>.n.obj by name: gone / new / changed (bytes or relocation names); undefined externals gone / new"""
import sys,re
R='LANEROOT/p9_b6/wt3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; sys.path[:0]=[R,R+'/kit']
from objeq_rename import coff
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def fn(o):
    secs,syms=coff(o); F={}; U=set()
    for i,s in syms.items():
        if s['cls']!=2: continue
        if s['sec']>0:
            c=secs[s['sec']-1]; F[NA(s['name'])]=(c['raw'],tuple((x[0],NA(syms[x[1]]['name'])) for x in c['rel']))
        elif s['sec']==0: U.add(NA(s['name']))
    return F,U
if __name__=='__main__':
    D=sys.argv[1]
    for a in sys.argv[2:]:
        h,hu=fn(f'{D}/{a}.h.obj'); n,nu=fn(f'{D}/{a}.n.obj')
        print(a,'gone',[x[:60] for x in sorted(set(h)-set(n))],'new',[x[:60] for x in sorted(set(n)-set(h))],'changed',[x[:60] for x in sorted(h) if x in n and h[x]!=n[x]],'undef gone',[x[:60] for x in sorted(hu-nu)],'undef new',[x[:60] for x in sorted(nu-hu)])
