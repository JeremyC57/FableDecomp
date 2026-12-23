"""pusers.py: for each home whose own name changes, the landed rows that call it in retail and are not in the entry list: they use the landed name and must follow. -> tmp/pusers.tsv (home, P, N, row)
A call site belongs to the nearest landed row at or below it when no run of int3 lies between."""
import sys,bisect; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
def callers_of(homes):
    ent=CP.catalog(W); X=Exe(); r=C.defaultdict(set); HS={int(h,16) for h in homes}; A=sorted(int(a,16) for a in ent)
    b=X.b; lo,hi=0x1000,0xC3C000
    for op in(b'\xe8',b'\xe9'):
        i=b.find(op,lo)
        while 0<=i<hi:
            t=(i+0x400005+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
            if t in HS:
                s=i+0x400000; k=A[bisect.bisect_right(A,s)-1]
                r['%08x'%t].add('%08x'%k if s-k<0x6000 and b'\xcc\xcc' not in b[k-0x400000:i] else '?%08x'%s)
            i=b.find(op,i+1)
    return r
if __name__=='__main__':
    R=tsv(T+'/tmp/decide.tsv'); H={}
    for r in R:
        if r['dir']!='use': H[r['home']]=r
    E=entries(); IN=C.defaultdict(set); al=C.defaultdict(set)
    for e in E: IN[e['home']]|=set(e['callers'])
    c=callers_of({e['home'] for e in E}); n=0; out=[]; miss=0; tot=0
    for h in IN: tot+=len(IN[h]); miss+=len(IN[h]-c.get(h,set()))
    print('entry callers found by the scan',tot-miss,'of',tot)
    for h in H:
        u=c.get(h,set())-IN[h]-{h}
        for a in sorted(u): out.append((h,H[h]['P'],H[h]['N'],a))
        n+=bool(u)
    open(T+'/tmp/pusers.tsv','w').write('home\tP\tN\trow\n'+''.join('\t'.join(r)+'\n' for r in out))
    print('homes whose own name changes',len(H),'with followers',n,'followers',len(out),'unlanded sites',sum(r[3][0]=='?' for r in out))
