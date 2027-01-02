# header functions: does the unit with the copy belong to the same class or header file as the function (one unit possible without a change of selection)?
import sys,os; exec(open('w/J/dbltab.py').read().split("src=collections.Counter(); OP={}")[0].replace("A=sys.argv[1:]","A=['x']"))
print('LEAF',repr(LEAF.get('00ef3e00')))
for a in P:
    if not LEAF.get(a):
        m=re.search(r'^// Leaf: *(\S+)',open(W+P[a],encoding='latin1').read(4000),re.M); LEAF[a]=m[1] if m else ''
O=pickle.load(open('w/J/PDBFILE.pkl','rb'))
def fl(n): return {x[1].lower() for k in O for x in O[k].get(n,()) if x[1]!='-'}
def cls(n):   # the class scope of a member function
    m=re.match(r'\?(?:\?_[A-Z0-9]|\?[0-9A-Z]|\?_[A-Z0-9]|[A-Za-z_]\w*|\?\$\w+.*?@)@?(.*?)@@',n); 
    return m[1] if m else ''
T_=[l.rstrip('\n').split('\t') for l in open('w/J/DBL.tsv',encoding='latin1')]; c=collections.Counter(); out=[T_[0]]; K=collections.defaultdict(set)
for t in T_[1:]:
    if t[4].startswith('shared'):
        L=re.findall(r'([0-9a-f]{8})=(.*?)(?= [0-9a-f]{8}=|$)',t[7]); cp=[a for a,b in L if not b.startswith('home')]; f=fl(t[0]); k=cls(t[0]); ok=0
        for u in cp:
            S2={LEAF.get(a) or '' for a in ROWS[u]}
            if any((fl(x)&f) or (k and cls(x)==k) for x in S2): ok+=1
        hm=any(b.startswith('home') for a,b in L); t[4]='header function: one unit with the class' if ok==len(cp) and hm else 'header function: one unit for some copies' if ok and hm else 'header function: shared inline form'
        c[t[4],t[6]]+=1; K[t[4]].add(t[5].split()[1]); 
        for u in cp: K[t[4],'u'].add(u)
    out.append(t)
for k,v in sorted(c.items()): print(v,*k,sep=' | ')
for k in {x[0] for x in c}: print(k,'|',len(K[k]),'header files |',len(K[k,'u']),'units with a copy')
open('w/J/DBL2.tsv','w').write('\n'.join('\t'.join(t) for t in out)+'\n')
