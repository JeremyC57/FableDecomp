# cmpc.py A.obj SYM_A B.obj SYM_B : compare two COMDATs (bytes with relocation fields masked, plus relocation target names)
import sys,os
LT='tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
def get(p,n):
    secs,syms=coff(p)
    d=[s for s in syms.values() if s['name']==n and s['sec']>0]
    if len(d)!=1: return None
    s=secs[d[0]['sec']-1]; return s['raw'],[(o,syms[i]['name']) for o,i,t in s['rel']]
def syms(p):
    secs,s=coff(p); return sorted(v['name'] for v in s.values() if v['sec']>0)
if len(sys.argv)==2:
    print('\n'.join(syms(sys.argv[1]))); sys.exit()
a=get(sys.argv[1],sys.argv[2]); b=get(sys.argv[3],sys.argv[4])
if not a or not b: print('MISSING',bool(a),bool(b)); sys.exit(1)
m=set()
for o,_ in a[1]+b[1]: m.update(range(o,o+4))
eq=len(a[0])==len(b[0]) and all(i in m or a[0][i]==b[0][i] for i in range(len(a[0])))
print('BYTES', 'EQ' if eq else 'NEQ', len(a[0]), len(b[0]))
for (oa,na),(ob,nb) in zip(a[1],b[1]):
    if na!=nb or oa!=ob: print('  reloc %x %s -> %x %s'%(oa,na,ob,nb))
if len(a[1])!=len(b[1]): print('  reloc count',len(a[1]),len(b[1]))
