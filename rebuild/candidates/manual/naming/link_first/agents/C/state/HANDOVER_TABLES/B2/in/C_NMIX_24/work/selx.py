import sys,os,re
L='SCRATCH/lanes/CD2/'; sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']; os.chdir(L+'tree')
import decl_check as DC
B=L+'x24/'; N=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); h=lambda x:re.sub(r'\?A0x[0-9a-f]+','?A0x',x)
O={}
for l in open(L+'in/C_NMIX_24/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]==q[3]: O[q[0]]=q[1]
def sel(o,n):
    s,y=DC.read(o)
    for q in s:
        if str(q.get('leader') and h(q['leader']))==h(n): return q.get('sel')
    return 'none' if any(h(str(j['name']))==h(n) and j.get('sec',0)>0 for j in (y if isinstance(y,list) else y.values()) if j) else '?'
for r in N:
    a=sel(B+f'obj/h/{r}.obj',O.get(r,N[r])); b=sel(B+f'obj/n/{r}.obj',N[r])
    if a!=b: print(r,a,'->',b,N[r][:110])
