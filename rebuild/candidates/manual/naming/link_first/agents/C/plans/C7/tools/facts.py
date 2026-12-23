"""facts.py: from the compiled landed objects: per row {symbol: {retail targets}} of its own function (bytes equal to retail) -> data/facts.pkl
pairs[row]=(own symbol, {symbol:[targets]}), state: ok / differs / noobj"""
import sys,pickle; sys.path.insert(0,'.')
from base import *; import coffu
X_=coffu.Exe()
def own(o,a):
    """(own symbol, {sym:{targets}}) of the function in object o that equals retail at a; the longest one wins, a named self is preferred"""
    va=int(a,16); best=None; want=selfs.get(a,{}).get('symbol')
    for n,f in coffu.funcs(o).items():
        if not f[0]: continue
        e,tg=coffu.vs_retail(f,va,X_)
        if not e and (best is None or (n==want,len(f[0]))>(best[0]==want,best[2])): best=(n,tg,len(f[0]))
    return best
if __name__=='__main__':
    P={}
    for p in sorted(os.listdir(ME+'/obj')):
        if p.endswith('.obj') and len(p)==12: P[p[:8]]=own(ME+'/obj/'+p,p[:8])
    pickle.dump(P,open(ME+'/data/facts.pkl','wb')); print(len(P),'no own function:',[a for a,v in P.items() if not v])
