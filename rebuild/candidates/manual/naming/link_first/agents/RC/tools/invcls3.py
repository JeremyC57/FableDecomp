import pickle,re,collections,sys
S=sys.argv[1]; rows=pickle.load(open(S+'/invcls2.pkl','rb')); c,inarg,sdk=pickle.load(open(S+'/invcls.pkl','rb'))
rtti={l.split('\t')[1].split('::')[-1] for l in open('ghidra_out/rtti_bases.tsv',errors='replace') if l.count('\t')>2}
cur=collections.Counter()
def fam(k,sym):
    if k.startswith('PB') or sym.startswith('??$_') : return 'template free function (not a class)'
    if re.match(r'(list_T|vector_T|map_T|set_T|ListNodeOwner|CRetail(Vector|List|Tree|Map|Set|Deque)|.*(Vector|List|Tree|Map)Owner|TreeOwner|.*Tree_|.*Node(Owner)?_0)',k): return 'container stand-in'
    if 'CVtable_' in k: return 'table stand-in (CVtable_)'
    if re.search(r'(Owner|Holder|Unproven|Unknown|Aggregate|Record|Stub|Shape|Local)',k): return 'owner/record stand-in'
    if re.match(r'^[A-Z]$|^[CST]_?0?[0-9a-f]{7,8}$|^T\d*$|^C[0-9a-f]{8}$',k): return 'letter stand-in'
    if re.search(r'_[0-9a-f]{8}$',k): return 'real-looking name + address'
    if k.startswith('PKC'): return 'libpk PKC class'
    return 'other plain'
F=collections.defaultdict(lambda:[0,0,0]); O=collections.defaultdict(list)
for k,kind,n,r,d,cl,lk,lib,a,sym in rows:
    if kind=='std' or r or cl or d>=n: continue
    f=fam(k,sym)+(' / libpk' if lib>n/2 else ' / game'); F[f][0]+=1;F[f][1]+=n;F[f][2]+=lk; O[f].append((k,n,a,sym))
for f,v in sorted(F.items(),key=lambda x:-x[1][1]): print(f,v); print('   ',[x[0] for x in sorted(O[f],key=lambda x:-x[1])[:14]])
pickle.dump(dict(O),open(S+'/invcls3.pkl','wb'))
