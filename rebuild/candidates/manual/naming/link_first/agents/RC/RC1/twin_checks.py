import sys,os,re,pickle,collections,csv,bisect
os.chdir(sys.argv[1]+'/rc/RC1'); sys.path.insert(0,'.')
import container_name as K
from order import *
import refs
W=list(csv.DictReader(open('WITNESS.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE))
fam=[w for w in W if w['kit'] in('K6','K7','K8','K9')]
A=set()
for w in fam:
    for k in('lower twin','higher twin','third body'):
        if w[k]: A.add(int(w[k],16))
R=refs.refs(A); print('1. addresses',len(A),'any reference (abs or rel):',{hex(a):[(k,hex(p)) for k,p in v] for a,v in R.items()})
# 2 objects: per exact type, order of tree dtor vs container dtor by symbol order among equal sizes
O=pickle.load(open('objorder.pkl','rb')); ty=collections.defaultdict(collections.Counter)
def inst(s):
    try:
        c=K.parse(s)
        return K.norm(K.spell(K.tree_from(c)[1])) if c and isinstance(c[0],tuple) and c[0][1] in('_Rb_tree','map','set','multimap') else None
    except Exception: return None
memo={}
for k in O:
    t={}
    for i,(s,v,n,z) in enumerate(k):
        m=re.match(r'^\?\?1\?\$(_Rb_tree|map|set|multimap)@',n)
        if not m: continue
        if n not in memo: memo[n]=inst(n)
        if memo[n]: t.setdefault(memo[n],[]).append((s,v,'T' if m[1]=='_Rb_tree' else 'C',z))
    for i,l in t.items():
        T=[x for x in l if x[2]=='T']; C=[x for x in l if x[2]=='C']
        if T and C and T[0][3]==C[0][3]: ty[i]['base' if T[0][:2]<C[0][:2] else 'cont']+=1
print('objects: types',len(ty),'sets',sum(ty.values(),collections.Counter()))
def cb(a):
    k=bisect.bisect_left(starts,a); pv=starts[k-1]
    if K.end(pv)!=a or 0xbfea0e not in K.first_ret(pv): return None
    for i in md.disasm(rd(pv,a-pv),pv):
        if i.mnemonic=='ret': return 'tree' if i.op_str in('8','4','0x8') else 'container'
G=collections.defaultdict(list)
for a,v_ in names.items():
    s=v_[0]
    if re.match(r'^\?\?1\?\$(_Rb_tree|map|set|multimap)@',s):
        i=inst(s)
        if i: G[i].append((int(a,16),'T' if s.startswith('??1?$_Rb_tree') else 'C'))
res=collections.Counter(); 
for i,v in G.items():
    T=[x[0] for x in v if x[1]=='T']; C=[x[0] for x in v if x[1]=='C']
    if len(T)==1 and len(C)==1 and cb(T[0])=='tree' and cb(C[0])=='container':
        rl='base' if T[0]<C[0] else 'cont'; o=ty.get(i); res[('retail '+rl, 'no object' if not o else 'object '+'/'.join(sorted(o)))]+=1
print('2. both-constructor pairs:',dict(res))
print('3. between the twins')
for w in fam:
    lo,hi=int(w['lower twin'],16),int(w['higher twin'],16); i=bisect.bisect_right(starts,lo); mid=[]
    while starts[i]<hi: mid.append('%08x %s'%(starts[i],names.get('%08x'%starts[i],('?',))[0][:75])); i+=1
    print(w['kit'],w['subject'][-14:],'%08x %08x gap %d'%(lo,hi,hi-lo),'ctorC' if cb(hi)=='container' else '-','|',len(mid),mid[:4],'third '+w['third body'] if w['third body'] else '')
