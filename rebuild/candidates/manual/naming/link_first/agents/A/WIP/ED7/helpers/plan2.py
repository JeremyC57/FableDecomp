"""plan2.py : the helpers of text.tsv (797) by the row's own function (table name, else Leaf line) and by where else a landed file defines the same function: same PDB object, elsewhere, nowhere -> plan2.tsv"""
import os,pickle,collections,re; W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; D,cat,S1=pickle.load(open(O+'d.pkl','rb')); N=pickle.load(open(O+'own.pkl','rb'))
H=collections.defaultdict(list); [H[q[0]].append(q[1]) for q in (l.rstrip('\n').split('\t') for l in open(O+'text.tsv'))]; X={l.split('\t')[0] for l in open(O+'text.tsv')}
def nm(a):
    x=open(W+'rebuild/src/compiled/'+cat[a],errors='replace').read(); l=[q for q in re.findall(r'// Leaf:\s*(\S+)',x) if q[0] in '?@_']; return S1.get(a) or (l[0] if l else '')
ob=collections.defaultdict(set)
for f in ('fablewin_obj_functions.tsv','egor_obj_functions.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>6: ob[q[6]].add(f[0]+':'+q[0].split('\\')[-1].lower())
by=collections.defaultdict(list)
for a,d in D.items():
    for n in (N.get(cat[a]) or d): by[n].append(a)
K=lambda n:next((k for p,k in ((r'\?\?_[GE]','deleting destructor'),(r'\?\?1','destructor'),(r'\?\?0','constructor'),(r'\?\?4','assignment'),(r'\?\?\$|.*\?\$','template function or member')) if re.match(p,n)),'other') if n else 'no name'
T=collections.Counter(); out=[]; me={}
for a in sorted(H):
    n=nm(a); c=[b for b in by.get(n,()) if b!=a and b not in X] if n else []; same=[b for b in c if ob.get(n,set())&ob.get(me.setdefault(b,nm(b)),set())]; w='same PDB object' if same else 'elsewhere' if c else 'nowhere'
    T[(K(n),w)]+=1; out.append((a,n,K(n),w,' '.join((same or c)[:8]),';'.join(H[a])))
open(O+'plan2.tsv','w').write(''.join('\t'.join(q)+'\n' for q in out)); print(len(out),'rows',sum(map(len,H.values())),'helpers')
for k in sorted({k for k,_ in T}): print('%-30s'%k,{w:T[(k,w)] for w in ('same PDB object','elsewhere','nowhere') if T[(k,w)]})
print(collections.Counter(q[3] for q in out))
