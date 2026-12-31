"""pdbnames.py KIT : every address of KIT in TABLE.tsv: which PDB name sets hold the plan name as spelled, else names of the same class::member there"""
import sys,os,csv,re
S=os.environ['S'];W=os.environ['W'];G=W+'/ghidra_out/'
def load(f): 
    d={}
    for m in re.finditer(r'(?:^|[\t "])([?_@][^\s"]{3,})',open(G+f,encoding='latin1').read(),re.M): d[m[1]]=1
    return d
P={k:load(f) for k,f in(('Er','egor_pdb_names.tsv'),('FW','fablewin_pdb_names.tsv'),('Ed','egod_carved_names.tsv'))}; print({k:len(v) for k,v in P.items()})
key=lambda n: re.match(r'(\?\?[0-9A-Z_]|\?)([\w$]*@?[\w$@]*?)@@',n)
near={}
for k,d in P.items():
    for n in d:
        m=re.match(r'\?+[\w$?]*?([A-Za-z_]\w+)@(\w+)@@',n)
        if m: near.setdefault((m[1],m[2]),{}).setdefault(n,[]).append(k)
rows=[r for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3) if len(r)>5 and r[2]==sys.argv[1]]
for r in rows:
    n=r[4]; h=[k for k in P if n in P[k]]; m=re.match(r'\?+[\w$?]*?([A-Za-z_]\w+)@(\w+)@@',n)
    o=[] if h or not m else ['%s(%s)'%(x[:110],'/'.join(v)) for x,v in near.get((m[1],m[2]),{}).items()][:3]
    print(r[0],r[3],'+'.join(h) or 'NONE',n[:120],'| near',o if o else '-')
