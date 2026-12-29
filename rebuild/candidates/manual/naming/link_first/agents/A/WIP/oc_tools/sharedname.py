"""names that stand on two or more addresses today: from the Leaf line / self_symbols; the function's own bytes compared (Fable.exe, relocations by capstone masks), callers in Fable.exe counted"""
import re,glob,os,struct,sys,collections as C,capstone
S=sys.argv[1]
leaf={}
for g in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=g[-12:-4]
    if not re.fullmatch('[0-9a-f]{8}',a): continue
    t=open(g,errors='replace').read(9000); m=re.search(r'^// Leaf: (\S+)',t,re.M); leaf[a]=(m and m[1] or '',bool(re.search(r'^// Toolchain-library',t,re.M)))
full={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\r\n').split('\t')
    if len(q)>1: full[q[0].lower()]=q[1]
N={}; src={}; short=[]
for a,(v,_) in leaf.items():
    f=full.get(a,'')
    if f.startswith('?'): N[a]=f; src[a]='self'
    elif v.startswith('?') and re.search(r'@@.*(Z|[0-9][A-Z@]*)$',v): N[a]=v; src[a]='leaf'
    elif v.startswith('?'): short.append(a)
dis=short
print('rows named',len(N),'short leaf, no self line',len(dis),dis[:3])
sz={}
for f in ('auto-re-candidates.tsv','manual-re-candidates.tsv'):
    for l in open('rebuild/oracles/'+f,errors='replace'):
        q=l.split('\t')
        if re.fullmatch('[0-9a-f]{8}',q[0]) and len(q)>2 and q[2].isdigit(): sz[q[0]]=int(q[2])
X=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]; vs,v,rs,rp=struct.unpack_from('<IIII',X,so+8); b=v+0x400000; T=X[rp:rp+rs]
d=C.defaultdict(list)
for a,n in N.items(): d[n].append(a)
two={n:sorted(v) for n,v in d.items() if len(v)>1 and min(v)<'0120f000'}
want={int(a,16) for v in two.values() for a in v}; calls=C.Counter()
for i in range(len(T)-5):
    if T[i] in(0xe8,0xe9):
        t=(b+i+5+struct.unpack_from('<i',T,i+1)[0])&0xffffffff
        if t in want: calls[t]+=1
md=capstone.Cs(3,4)
def sig(a):
    x=int(a,16); n=sz.get(a,0); o=[]
    for i in md.disasm(T[x-b:x-b+n],x):
        if i.mnemonic=='call' or (i.mnemonic[0]=='j' and i.op_str.startswith('0x')):
            t=int(i.op_str,16) if i.op_str.startswith('0x') else None
            o.append((i.mnemonic,(t-x) if t is not None and x<=t<x+n else t if t is not None else i.op_str))
        else: o.append((i.mnemonic,i.op_str))
    return tuple(o)
pub=set(open(S+'/oc/pub.txt',errors='replace').read().split())
R=[]
for n,v in two.items():
    s={sig(a) for a in v}; R.append((n,v,len(s)==1,n in pub,[calls[int(a,16)] for a in v]))
R.sort(key=lambda r:(r[2],-sum(1 for c in r[4] if c)))
with open(S+'/oc/sharednames.tsv','w') as f:
    f.write('name\taddresses\tbodies\tin_a_pdb\tcalls_in_Fable.exe\n')
    for n,v,e,p,c in R: f.write('%s\t%s\t%s\t%s\t%s\n'%(n,' '.join(v),'equal' if e else 'differ','yes' if p else 'no',' '.join(map(str,c))))
q=C.Counter()
for n,v,e,p,c in R: q[('equal' if e else 'differ','pdb' if p else 'no pdb','called at 2+' if sum(1 for x in c if x)>1 else 'called at 1' if any(c) else 'not called','bracket' if '?A0x' in n else '')]+=1
print(len(R),'names on',sum(len(r[1]) for r in R),'rows'); 
for k,x in sorted(q.items()): print(x,k)
print(C.Counter(src[a] for r in R for a in r[1]))
print('names with ??_G/??_E',sum(r[0].startswith(('??_G','??_E')) for r in R),'template',sum('?\$' in r[0] for r in R),'made-up-looking',sum(bool(re.search(r'0[0-9a-f]{7}|@T@@|_Retail|_dtor|deleting_destr',r[0])) for r in R))
