"""cmtfix.py KIT: comments of the kit's sources (in/KIT/src): `// Leaf:` = full own name (ALL names of r/KIT.w/ALL.tsv or the name at HEAD), hand edits of in/KIT/cmt.py (list C of (row, old, new); new None = delete the lines that hold old)"""
import sys,os,re,glob,pickle
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; K=sys.argv[1]; I=f'{L}/in/{K}'
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
N={}
for l in open(f'{L}/r/{K}.w/ALL.tsv').read().splitlines()[1:]:
    a,n=l.split('\t',1); N[a]=n
ns={}; exec(open(I+'/cmt.py').read(),ns)
for a,o,n in ns['C']:
    q=f'{I}/src/{a}.cpp'
    if not os.path.exists(q): continue
    t=open(q).read()
    if o not in t:
        if not(n and n in t): print('not found',a,o[:80])
        continue
    if n is None: t='\n'.join(l for l in t.split('\n') if o not in l)
    else: t=t.replace(o,n)
    open(q,'w').write(t)
for r in open(I+'/rows.txt').read().split():
    q=f'{I}/src/{r}.cpp'; T=open(q).read().rstrip('\n').split('\n'); n=N.get(r) or P.get(r+'#self'); T=[l.rstrip() for l in T]
    assert n and n[0] in '?_@',(r,n)
    l='// Leaf: '+n; i=[k for k,x in enumerate(T) if re.match(r'//\s*Leaf:',x)]
    if i: T[i[0]]=l; T=[x for k,x in enumerate(T) if k not in i[1:]]
    else:
        k=next((k for k,x in enumerate(T[:12]) if re.match(r'//.*Retail',x)),0); T.insert(k+1 if T[k].startswith('//') else 0,l)
    open(q,'w').write('\n'.join(T)+'\n')
print('leafs set')
