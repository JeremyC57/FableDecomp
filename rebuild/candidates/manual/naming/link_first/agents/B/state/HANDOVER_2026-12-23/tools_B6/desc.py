"""desc.py kNN : descriptive_names lines for the kit's homes that no PDB lists (~_Rb_tree, ~_List_base, clear() of a tree or container), from the Identity / Order lines of the thin sources -> kNN/desc.json {addr:[basis,note]}; fix.py: desc('kNN') takes the symbol from HAND.tsv"""
import sys,re,glob,json
P='LANEROOT/p9_b6/'; k=sys.argv[1]; D={}
PDB=set() if k!='k77' else {l.split('\t')[0] for l in open(P+'../sr/ORIG_OPEN/K3_SHARED_lines.tsv') if '\tself\t' in l and 'evidence ' in l and 'evidence none' not in l}
H={q[0]:q[2] for q in (l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:] if l) if q[0]==q[3]}
for f in sorted(glob.glob(P+k+'/thin/*.cpp')):
    a=f[-12:-4]; s=H.get(a,'') if a not in PDB else ''
    if not s or not re.match(r'\?\?1\?\$(_Rb_tree|_List_base)@|\?clear@\?\$',s) and 'descriptive_names.tsv line' not in open(f).read(): continue
    c=' '.join(l[2:].strip() for l in open(f).read().split('\n') if l.startswith('//')); m=re.search(r'(Identity: .*?)(?= Was a shared stand-in| Best-guess name| \(descriptive_names| Naming:|$)',c); assert m,a
    n=m[1].replace(' (ORIG_OPEN/CLEAR_ORDER.md)','').replace('`','').replace('\t',' ')
    n=n.split(' Best-guess name')[0]
    if s.startswith('??1'): n+=' RC1: in 212 compiled object sets and in 31 landed pairs the tree or base destructor is the lower twin.' if '_Rb_tree' in s[:13] else ''
    D[a]=['best-evidence:callee spelling + order of the two destructors in one object' if s.startswith('??1') else 'one-source:callee-tree',n+' No PDB set lists this STLport instance.']
for g in sys.argv[2:]:   # researcher lines (address, symbol, basis, note): their note, which names the twin
    for l in open(g):
        q=l.rstrip('\n').split('\t')
        if q[0] in D: D[q[0]]=[q[2],re.sub(r'^Kit \S+ ','',q[3])+' RC1: in 212 compiled object sets and in 31 landed pairs the tree destructor is the lower twin.']
json.dump(D,open(P+k+'/desc.json','w'),indent=1); print(k,len(D))
for a,(b,n) in D.items(): print(a,b[:30],n[:330])
