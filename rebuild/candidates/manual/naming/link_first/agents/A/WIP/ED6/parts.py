"""parts.py STAGE KIT: components of rows (joined by addresses of the table and by edited headers) with the grades."""
import sys,os,re,csv,glob,collections
S=os.environ['S'];W=os.environ['W'];st,kit=sys.argv[1:3]
G={}
for l in open(st+'/grades.tsv'):
    q=l.rstrip('\n').split('\t'); G[q[0]]=int(q[1])
par={}
def f(x):
    par.setdefault(x,x)
    while par[x]!=x: par[x]=par[par[x]]; x=par[x]
    return x
def u(a,b): par[f(a)]=f(b)
adr=collections.defaultdict(set)
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)<10 or r[2]!=kit or r[1]=='status': continue
    rows=re.findall(r'[0-9a-f]{8}',r[9])
    for a in rows: u('r'+a,'a'+r[0]); adr[a].add(r[0])
have={re.search(r'_([0-9a-f]{8})\.cpp$',p).group(1):p for p in glob.glob(st+'/rebuild/src/compiled/*/*/*.cpp')}
hdr={}
for p in glob.glob(st+'/rebuild/include/**/*.h',recursive=True):
    h=p.split('/include/')[1]; o=open(W+'/rebuild/include/'+h,encoding='latin1').read(); n=open(p,encoding='latin1').read()
    new=set(re.findall(r'\bFABLE_RETAIL_\w+',n))-set(re.findall(r'\bFABLE_RETAIL_\w+',o)); hdr[h]=new
for a,p in have.items():
    t=open(p,encoding='latin1').read(); f('r'+a)
    for h,new in hdr.items():
        if any(re.search(r'\b%s\b'%m,t) for m in new) or (not new and h in t): u('r'+a,'h'+h)
C=collections.defaultdict(lambda:[set(),set(),set()])
for x in par: C[f(x)]['rah'.index(x[0])].add(x[1:])
for rows,ad,hs in sorted(C.values(),key=lambda c:(-len(c[0]),sorted(c[0]))):
    print(len(rows),'OPEN' if any(a not in have or not G.get(a) or G[a]==3 for a in rows) else 'ok  ',' '.join('%s:%s'%(a,G.get(a,'-') if a in have else 'x') for a in sorted(rows)),'|',' '.join(sorted(hs)))
