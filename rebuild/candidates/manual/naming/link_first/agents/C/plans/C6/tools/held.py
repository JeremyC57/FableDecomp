"""held.py: account that holds an address now (newest claim wins), from the claims file of origin/FullDecomp + the worktree's"""
import sys,os
S=os.environ['S'];sys.path.insert(0,S);sys.dont_write_bytecode=True
import claims_of
P=[S+'/research/C6/tmp/claims_origin.tsv',S+'/wt_research/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv']
N=claims_of.newest(P)
def held(x):
    q=N.get(claims_of.norm(x))
    return q[1] if q and q[4].strip()=='claimed' else ''
if __name__=='__main__':
    import collections; L=open(S+'/research/C6/tmp/all.txt').read().split(); print(collections.Counter(held(a) for a in L))
    print([ (k,v[1]) for k,v in N.items() if '/' in k and v[4].strip()=='claimed'][:40])
