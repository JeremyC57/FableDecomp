# access.py KIT : every ??0/??1/??_G and member name defined by the kit's objects ($S/oc/<row>.obj) whose access/virtual letter no PDB has, though a PDB has the same name and signature
import re,sys,os
S=os.environ['S']; os.chdir(S+'/wt_coord'); K='rebuild/candidates/manual/naming/link_first/agents/C/kits/'+sys.argv[1]
def key(n):
    i=n.find('@@'); m=re.match(r'(\?.*?@@)([A-Z])([AB]E)(.*)$',n)
    return (m[1],m[3]+m[4],m[2]) if m else None
P={}
def add(n):
    k=key(n)
    if k: P.setdefault(k[:2],set()).add(k[2])
for f in ('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%f): add(l.rstrip('\n').split('\t')[-1])
for l in open('ghidra_out/egod_carved_names.tsv'): add(l.split('\t')[0])
B={};n=0
for r in open(K+'/rows.txt'):
    r=r[:8]; o=S+'/oc/%s.obj'%r
    if not os.path.exists(o): continue
    n+=1
    for s in set(re.findall(rb'\?[A-Za-z0-9_?$@]+',open(o,'rb').read())):
        k=key(s.decode())
        if k and k[:2] in P and k[2] not in P[k[:2]]: B.setdefault(s.decode(),[P[k[:2]],[]])[1].append(r)
print('objects',n,'names with another letter',len(B))
for s,(p,r) in sorted(B.items()): print(s[:170],'PDB',''.join(sorted(p)),len(r),*r[:5])
