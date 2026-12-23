#!/usr/bin/env python3
"""relmap.py ADDR HEAD.obj NEW.obj : leaf relocations whose symbol differs; prints addr target old new (target from retail bytes)"""
import sys,os,struct
W=os.environ['W']; sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator',W+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all']
from objeq_rename import coff
import pk_all
def leaf(p,a,pat):
    secs,syms=coff(p); best=None
    for s in syms.values():
        if s['cls'] in(2,3) and s['sec']>0 and not s['name'].startswith('.') and secs[s['sec']-1]['name'].startswith('.text') and s['value']==0:
            sec=secs[s['sec']-1]; raw=bytes(sec['raw']); 
            m={o+k for o,_,_ in sec['rel'] for k in range(4)}; r=bytes(pk_all.rd(a,len(raw)))
            if all(i in m or raw[i]==r[i] for i in range(len(raw))):
                if best is None or len(raw)>len(bytes(secs[best['sec']-1]['raw'])): best=s
    return secs[best['sec']-1],syms,best['name']
a=int(sys.argv[1],16); s1,y1,n1=leaf(sys.argv[2],a,0); s2,y2,n2=leaf(sys.argv[3],a,0)
if n1!=n2: print(sys.argv[1],'SELF',n1,n2,sep='\t')
R2={o:(y2[i]['name'],t) for o,i,t in s2['rel']}; seen=set()
for o,i,t in s1['rel']:
    x=y1[i]['name']; n=R2.get(o,('<none>',0))[0]
    if x!=n and (x,n) not in seen:
        v=struct.unpack('<i',bytes(pk_all.rd(a+o,4)))[0]; tg=(a+o+4+v)&0xffffffff if t==20 else v&0xffffffff
        if x.startswith('$') and n.startswith('$') or x.startswith('??_C') : continue
        seen.add((x,n)); print(sys.argv[1],'%08x'%tg,x,n,sep='\t')
