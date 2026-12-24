import re,glob,collections,pickle,os
S=os.environ['S']; b=set()
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'): b.add(l.split('\t')[0])
have=set(); nm=set()
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t'); have.add(q[0]); nm.add(q[1] if len(q)>1 else '')
gap={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if not m or m[1] in have: continue
    m2=re.search(r'^// Leaf:\s*([?@_]\S+)',open(f,encoding='utf-8',errors='replace').read(4000),re.M)
    if m2 and m2[1] not in b and m2[1] not in nm: gap.setdefault(m2[1],[]).append(m[1])
H=S+'/research/RS4/'
D,home,_,_=pickle.load(open(H+'work/all.pkl','rb')); L=pickle.load(open(H+'work/final.pkl','rb'))
print('gap names',len(gap),'doubled',sum(len(v)>1 for v in gap.values()),'known to RS4 as homes',sum(n in home for n in gap),'of RS4 homes',len(home))
cp=[(n,o) for n,os_ in D.items() if n in gap for o in os_ if o not in gap[n]]
print('copies of gap names in other objects',len(cp),'names',len({n for n,_ in cp}))
l=[d for d in L if d['n'] in gap]; print('differing copies',len(l),'names',len({d['n'] for d in l}),collections.Counter(d['beh'] for d in l),'used',sum(bool(d['used']) for d in l))
for d in [x for x in l if x['beh']!='same' and x['used']][:8]: print(gap[d['n']],d['ob'],d['n'][:80],d['beh'])
print('--- doubled')
for n,v in gap.items():
    if len(v)>1: print(v,n[:140])
