"""dblnames.py OUT : all addresses that landed objects bind by more than one name (tables reloc_bindings + self_symbols for symbol -> address, symidx.pkl for symbol -> rows)"""
import os,re,sys,pickle,collections,subprocess
I,D,n=pickle.load(open(os.environ['L']+'/symidx.pkl','rb')); A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
P=set(A(l.strip()) for l in open(os.environ['L']+'/pdbn.txt',errors='replace'))
SELF={}; T=collections.defaultdict(set); W=collections.defaultdict(set); X=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] and re.fullmatch('[0-9a-f]{8}',q[0]): SELF[q[0]]=q[1]
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and re.fullmatch('[0-9a-f]{8}',q[1]): T[q[1]].add(q[0]); W[q[0]].add(q[1]); X[q[0],q[1]].add(q[2])
HOME=collections.defaultdict(set)
for a,s in SELF.items(): HOME[A(s)].add(a)
skip=re.compile(r'^(\?\?_C|__real|_\$E|\$|__ehhandler|__except|\?\?_R|\.|__unwind|___security)')
land={p[-12:-4]:p for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if p.endswith('.cpp')}
def q(s):   # qualified name and the rest
    m=re.match(r'(\?\?(?:_?[0-9A-Z])(?:\?\$\w+@.*?@@)?|\?(?:\?\$)?\w+)@?(.*?)@@(.*)$',s)
    return (m[1],m[2],m[3]) if m else (s,'','')
ACC=re.compile(r'^([A-Z0-9])')
def kind(s,g):
    if re.search(r'_?[0-9a-fA-F]{8}|Unproven|AutoTiny|RetailTree|RetailList|_Retail|[Vv]irtual\d+|Slot\d+|_dtor@@YI|_ctor@@YI',s): return 'stand-in'
    a,b=q(s),q(g)
    if a[:2]==b[:2]:
        if a[2][1:]==b[2][1:]: return 'other access letter'
        return 'other type or parameter list'
    if a[0]==b[0]: return 'other class or namespace'
    if g.startswith('??') and s.startswith('??') and a[1]==b[1]: return 'other type or parameter list'
    return 'wrong name'
def base(s): return A(s)
_c={}
C=collections.defaultdict(list)
def hold(a): return CL.get(a,'free')
CL={}
import glob
P2=os.environ['L']+'/holders.pkl'
if os.path.exists(P2): CL=pickle.load(open(P2,'rb'))
R=[]
for t in sorted(set(T)|set(SELF)):
    S=collections.defaultdict(set)
    for s in T[t]|({SELF[t]} if t in SELF else set()):
        if skip.match(s): continue
        b=A(s); homes=HOME.get(b,set())
        if homes and t not in homes and SELF.get(t) and A(SELF[t])!=b and len(homes)>=1 and s in D and any(h in homes for h in D[s]): 
            if b in P or len(homes)>1: S.setdefault('!twin',set()); continue    # a second home of a pick-any body
        r=set(I.get(s,[]))|({x for x in D.get(s,[])} if len(W[s])<=1 and not homes-{t} else set())
        if len(W[s])>1: r=set(X[s,t])      # one symbol, several addresses: only the example rows of the table are sure
        r={x for x in r if x in land}
        if s==SELF.get(t): r.add(t)
        S[b]|=r
    S.pop('!twin',None); S={k:v for k,v in S.items() if v}
    if len(S)<2: continue
    own=A(SELF[t]) if t in SELF else None
    if own in S and own in P: g,src=own,'PDB'
    else:
        p=[k for k in S if k in P]
        if len(p)==1: g,src=p[0],'PDB'
        elif len(p)>1: g,src=max(p,key=lambda k:len(S[k])),'PDB, %d candidates'%len(p)
        elif own in S:
            m=max(S,key=lambda k:(len(S[k]),k==own)); real=lambda k: '@std@@' in k or 'STL' in k
            if kind(own,m)=='stand-in' and kind(m,m)!='stand-in': g,src=m,'landed home is a stand-in'
            elif len(S[m])>3*len(S[own]) and not real(own) and real(m): g,src=m,'most used, landed home looks wrong'
            else: g,src=own,'landed home'
        else: g,src=max(S,key=lambda k:len(S[k])),'most used, no proof'
    R.append((t,'function' if int(t,16)<0x122b000 else 'variable',g,src,[(k,kind(k,g),sorted(v)) for k,v in sorted(S.items()) if k!=g]))
if '-rows' in sys.argv: print(' '.join(sorted({x for r in R for o in r[4] for x in o[2]}))); sys.exit()
tot=collections.Counter(); rows=collections.defaultdict(set); K=collections.Counter()
with open(sys.argv[1],'w') as f:
    f.write('address\twhat\tright_name\tbasis\tother_name\tkind\trows_total\trows\tholders\n')
    for t,w,g,src,o in R:
        K[w]+=1; K[w+' basis '+src.split(',')[0]]+=1
        for s,k,v in o:
            h=collections.Counter(hold(a) for a in v); tot[w,k]+=1; rows[w,k]|=set(v)
            f.write('\t'.join((t,w,g,src,s,k,str(len(v)),' '.join(v[:60])+(' ...' if len(v)>60 else ''),' '.join('%s:%d'%x for x in sorted(h.items()))))+'\n')
for k in sorted(K): print(k,K[k])
for k in sorted(tot): print(k,'names',tot[k],'rows',len(rows[k]),collections.Counter(hold(a) for a in rows[k]))
allr=set().union(*rows.values()); print('rows in all',len(allr),collections.Counter(hold(a) for a in allr))
