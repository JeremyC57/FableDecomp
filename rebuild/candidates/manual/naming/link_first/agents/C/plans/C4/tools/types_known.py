"""types_known.py: builds tmp/types.json: {qualified type name: number of PDB name sets}, from the types and function scopes in the three PDB name sets"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
K=C.defaultdict(set); KEY=C.defaultdict(C.Counter)
for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    n=set(re.findall(r'(?:^|\t)(\?[^\t\n]+)',open(W+'/ghidra_out/'+f,errors='replace').read()))
    L=list(n); D={}
    for i in range(0,len(L),40000): D.update(demangle(L[i:i+40000]))
    for s,u in D.items():
        for k,q in re.findall(r'\b(class|struct|union|enum) ((?:\w+::)*\w+)',u): K[q].add(f[:5]); KEY[q][k]+=1
        for k,q in re.findall(r'\b(class|struct) (\w+(?:<[^<>]*>)?(?:::\w+(?:<[^<>]*>)?)+)',u): KEY[re.sub(r'<[^<>]*>','',q)][k]+=1
        m=re.search(r'__(?:thiscall|fastcall|stdcall|cdecl) ((?:\w+::)+)[~\w`]',u)
        if m: K[m[1][:-2]].add(f[:5])
json.dump({k:len(v) for k,v in K.items()},open(T+'/tmp/types.json','w')); json.dump({q:max(c,key=c.get) for q,c in KEY.items() if max(c.values())>0.95*sum(c.values())},open(T+'/tmp/keys.json','w')); print(len(K),len(KEY))

# retail's own RTTI names carry the class / struct letter too (.?AV / .?AU): for types no PDB decides
R=C.defaultdict(C.Counter)
for m in re.finditer(rb'\.\?A([UV])((?:[A-Za-z_]\w*@)+)@\0',Exe().b): R['::'.join(reversed(m[2].decode().strip('@').split('@')))]['class' if m[1]==b'V' else 'struct']+=1
K2=json.load(open(T+'/tmp/keys.json')); print('RTTI types',len(R),'contradict the PDB letter',[q for q,c in R.items() if q in K2 and K2[q] not in c]); K2.update({q:next(iter(c)) for q,c in R.items() if q not in K2 and len(c)==1}); json.dump(K2,open(T+'/tmp/keys.json','w'))
T1=json.load(open(T+'/tmp/types.json')); n=[q for q in R if q not in T1]; T1.update({q:1 for q in n}); json.dump(T1,open(T+'/tmp/types.json','w')); print('types known from RTTI only',len(n))
