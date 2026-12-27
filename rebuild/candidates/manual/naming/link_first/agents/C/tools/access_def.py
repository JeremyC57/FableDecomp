# access_def.py ROWSFILE OBJDIR [W=tree]: A's lfc/access.py for any folder of objects (OBJDIR/<row>.obj): every name in an object, defined or called, whose access or
# virtual letter no PDB has, though a PDB has the same name and signature. Exit 1 when one is found or an object is missing.
import re,sys,os
W=os.environ.get('W') or os.environ['S']+'/wt_coord'
rows=sorted({l[:8].lower() for l in open(sys.argv[1]) if re.match(r'[0-9a-fA-F]{8}',l)}); D=os.path.abspath(sys.argv[2]); os.chdir(W)
def key(n):
    i=re.match(r'(\?.*?@@)([A-Z])([AB]E)(.*)$',n)
    return (i[1],i[3]+i[4],i[2]) if i else None
P={}
def add(n):
    k=key(n)
    if k: P.setdefault(k[:2],set()).add(k[2])
for f in ('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%f): add(l.rstrip('\n').split('\t')[-1])
for l in open('ghidra_out/egod_carved_names.tsv'): add(l.split('\t')[0])
B={};miss=[]
for r in rows:
    o=D+'/%s.obj'%r
    if not os.path.exists(o): miss.append(r); continue
    for s in set(re.findall(rb'\?[A-Za-z0-9_?$@]+',open(o,'rb').read())):
        k=key(s.decode())
        if k and k[:2] in P and k[2] not in P[k[:2]]: B.setdefault(s.decode(),[P[k[:2]],[]])[1].append(r)
print('objects',len(rows)-len(miss),'of',len(rows),'missing',*(miss[:5] or ['none']),'| names with another letter',len(B))
for s,(p,r) in sorted(B.items()): print(s[:170],'PDB',''.join(sorted(p)),len(r),*r[:5])
sys.exit(1 if B or miss else 0)
