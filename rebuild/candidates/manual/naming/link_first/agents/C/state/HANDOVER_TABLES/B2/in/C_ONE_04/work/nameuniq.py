"""nameuniq.py : every name that ADDR.tsv gives an address: does another address of the head have it as its own name (self_symbols) and keep it? One line each; 0 lines = one name, one address."""
import re,os,collections
S=os.environ['S']+'/'; W=os.environ.get('W',S+'wt_coord')+'/'; nn=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
H=collections.defaultdict(set)
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: H[nn(q[1])].add(q[0])
R={}; st={}
for l in open('ADDR.tsv',encoding='latin1').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>9: R.setdefault(q[0],set()).add(nn(q[2])); st[q[0]]=(q[1],q[8][:12],q[9])
n=0; by=collections.defaultdict(set)
for a,v in R.items():
    for s in v:
        if s[:5]!='(new)': by[s].add(a)
for s,v in sorted(by.items()):
    o={a for a in H.get(s,())if a not in v and not (a in R and s not in R[a])}
    if o or len(v)>1: n+=1; print(s[:150],' '.join('%s:%s'%(a,'/'.join(st[a])) for a in sorted(v)),'| also at head',' '.join(sorted(o)) or '-')
print('names',len(by),'with a second address',n)
