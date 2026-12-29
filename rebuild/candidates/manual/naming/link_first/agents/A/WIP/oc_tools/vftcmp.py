import sys,os,re,struct
from multiprocessing import Pool
D=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/'
src=open(D+'vtgate2.py').read()
sys.argv=['x','none']; sys.path.insert(0,D)
head=src[:src.index("\nbound={}; own={}")]
P=[a for a in open(os.environ['W']+'/rebuild/candidates/manual/naming/link_first/agents/C/for_a/VFT_SLOT0/vtgate2_slot0.patch').read().split('\n')]
old=[l[1:] for l in P if l.startswith('-') and not l.startswith('---')][0]; new=[l[1:] for l in P if l.startswith('+') and not l.startswith('+++')][0]
assert head.count(old)==1
G={'__file__':D+'vtgate2.py','__name__':'v'}; exec(compile(head,'v','exec'),G)
H={'__file__':D+'vtgate2.py','__name__':'v'}; exec(compile(head.replace(old,new),'v2','exec'),H)
E=G['E']; T=sorted(set(re.findall(rb'\.\?A[VU][ -~]+?\0',E)))
def one(td):
    a=G['_retail_vft'](td); b=H['_retail_vft'](td)
    sec=lambda v:[n.decode() for n,x,z,rs,rp in G['SEC'] if x<=v<x+z][:1]
    return td[:-1].decode(),a,b,[sec(v) for v in a]
if __name__=='__main__':
    from collections import Counter
    with Pool(4) as p: R=p.map(one,T,chunksize=20)
    print('type names',len(R),'with table',sum(bool(r[1]) for r in R),'more than one (old)',sum(len(r[1])>1 for r in R),'(new)',sum(len(r[2])>1 for r in R),'lost all',sum(bool(r[1]) and not r[2] for r in R))
    print(Counter(str(x) for r in R for x in r[3]))
    for r in R:
        if r[1]!=r[2] or len(r[1])>1: print(r[0],['%x'%x for x in r[1]],['%x'%x for x in r[2]],r[3])
