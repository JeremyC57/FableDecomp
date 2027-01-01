"""defsearch.py : every object of the full set (4390cc42b0) and of this kit that defines one of the new self names, with the size of its copy"""
import os,struct,collections
from multiprocessing import Pool
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_LEFT2/'; N=[l.split('\t')[1] for l in open(KD+'SELF_SYMBOLS.tsv').read().split('\n')[1:] if '\t' in l]; B=[n.encode() for n in N]
src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
def one(p):
    b=open(p,'rb').read(); h=[n for n,x in zip(N,B) if x in b]
    if not h: return []
    F=funcs(p); return [(n,len(F[n][1]),p[-12:-4]) for n in h if n in F]
if __name__=='__main__':
    L=[os.path.join(d,f) for d,_,fs in os.walk(S+'/lanes/LK2/lp5/obj') for f in fs if f.endswith('.obj')]; kit=set(open(KD+'rows.txt').read().split()); c=collections.defaultdict(set)
    with Pool(2) as P:
        for r in P.imap_unordered(one,L,200):
            for n,k,a in r: c[(n,k)].add(a)
    print(len(L),'objects read')
    for (n,k),v in sorted(c.items()): print(n[:110],k,'bytes: outside the kit',*sorted(v-kit),'| in the kit',*sorted(v&kit))
