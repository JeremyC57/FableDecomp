"""others2.py KEEPFOLDER|ADDR=NAME.. [-- rows] : every landed row whose object binds another spelling of the address (spellings from reloc_bindings + self_symbols, rows from symidx.pkl); rows of KEEPFOLDER/rows.txt left out"""
import sys,os,re,pickle,collections
I,D,n=pickle.load(open(os.environ['L']+'/symidx.pkl','rb')); A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
N={}; rows=set()
for x in sys.argv[1:]:
    if '=' in x: a,b=x.split('=',1); N[a]=b
    else:
        E=os.environ['KEEP']+'/'+x; rows|=set(open(E+'/rows.txt').read().split())
        for l in open(E+'/HAND.tsv').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>3: N.setdefault(q[3],q[2])
S=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1] in N: S[q[1]].add(q[0])
for t in sorted(N):
    for s in sorted(S[t]):
        if A(s)==A(N[t]) or s.startswith('??_C'): continue
        r=sorted(set(I.get(s,[]))-rows); d=sorted(set(D.get(s,[]))-rows-{t})
        if r or d: print(t,'|',s[:100],'|',len(r),' '.join(r[:40]),('| defined in '+' '.join(d[:6])) if d else '')
