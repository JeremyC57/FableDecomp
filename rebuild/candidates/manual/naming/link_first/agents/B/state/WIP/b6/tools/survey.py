import os,collections,sys,glob
D=os.environ['S']+'/p9_b6/'
lane=[l.split('\t') for l in open(D+'LANE.tsv').read().splitlines()[1:]]
N={}
for l in open(D+'ns0/NAMES.tsv').read().splitlines()[1:]:
    q=l.split('\t'); N[q[0]]=q
b=collections.defaultdict(list)
for l in open(D+'bind.tsv').read().splitlines():
    q=l.split('\t'); b[q[1]].append((q[0],q[2].split(',')))
callers=collections.defaultdict(set)
for q in lane: callers[q[0]].add(q[4])
A=open(os.environ['S']+'/p7_inflight/A_INFLIGHT.txt').read()
def nl(a):
    f=glob.glob(os.environ['W']+f'/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')
    return len(open(f[0],errors='replace').read().splitlines()) if f else -1
for a in sorted(callers):
    n=N.get(a); self=n[1]; print('##',a,self[:110],n[3])
    for sp,rows in b[a]:
        if sp==self:
            r=[x for x in rows if x in callers[a]]
            print('   same',len(rows),'copies:',' '.join(f'{x}({nl(x)})' for x in r))
        else: print('   BAD ',sp[:95],' '.join(f'{x}({nl(x)})'+('' if x in callers[a] else '-') +('!A' if x in A else '') for x in rows))
