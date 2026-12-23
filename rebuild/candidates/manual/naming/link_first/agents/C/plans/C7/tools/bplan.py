"""bplan.py: B's planned renames (agents/B/plans/lines) that touch my homes: SELF[home]=(new,file), USE[(row,home or old)]"""
import sys,glob; sys.path.insert(0,'.')
from base import *
SELF={}; USE=collections.defaultdict(list); SRC={}; OLD=collections.defaultdict(list)
for f in sorted(glob.glob(W+'/rebuild/candidates/manual/naming/link_first/agents/B/plans/lines/*.tsv')):
    b=os.path.basename(f)[:-4]
    for r in tsv(f):
        k=r.get('kind')
        if k=='self': SELF[r['address']]=(r['new'],b,r['old'])
        elif k=='source': SRC[r['row']]=b
        else: USE[(r['row'],r['address'])].append((r['old'],r['new'],b))
if __name__=='__main__':
    D={r['addr']:r for r in tsv(ME+'/data/decide.tsv')}
    print(len(SELF),len(USE),len(SRC))
    for a,r in D.items():
        if a in SELF: print('SELF',a,SELF[a][1],'agree' if SELF[a][0]==r['P'] else 'DIFF\n   B '+SELF[a][0][:200]+'\n   P '+r['P'][:200]+' | '+r['basis'][:80],claim(a))
    n=collections.Counter()
    for (u,h),L in USE.items():
        if h in D:
            for o,w,b in L:
                n['agree' if w==D[h]['P'] else 'DIFF']+=1
                if w!=D[h]['P']: print('USE',u,h,b,w[:120],'| P',D[h]['P'][:120])
    print(n)
