"""nb.py ADDR [n] : landed neighbours of ADDR (names), to see its module"""
import sys,bisect
SS=sorted((l.split('\t')[0],l.split('\t')[1]) for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l and len(l.split('\t')[0])==8)
M={l.split('\t')[0]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace')}
k=sorted(set(M)|{a for a,_ in SS}); S=dict(SS); n=int(sys.argv[2]) if len(sys.argv)>2 else 5
i=bisect.bisect_left(k,sys.argv[1])
for a in k[max(0,i-n):i+n+1]: print(a,'*' if a==sys.argv[1] else ' ',S.get(a,'-')[:110],'|',':'.join(M.get(a,['',''])[::-1])[:70])
