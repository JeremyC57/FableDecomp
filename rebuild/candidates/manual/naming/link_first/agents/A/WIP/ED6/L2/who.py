"""who.py : for every address the tracker calls split after LEFT1 (out_C_ONE_LEFT1/after.json): each spelling of reloc_bindings / self_symbols and the landed objects of lp5 whose symbol table holds it (lp5 is older than the head). -> L2/WHO.tsv"""
import os,json,collections,subprocess,re
from multiprocessing import Pool
S=os.environ['S']; W=S+'/wt_ed2/'; D=S+'/lanes/LK2/lp5/obj/'; d=json.load(open(S+'/lanes/ED2/out_C_ONE_LEFT1/after.json')); sp={a:v for a,v in d.items() if v['status'].startswith('split')}
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); B=collections.defaultdict(set)
K=S+'/codex_review/kits/C_ONE_LEFT1/'; gone=set(); T=[]
for l in open(K+'TABLE_CHANGES.tsv',encoding='latin1'):
    q=l.split('\t')
    if q[0]=='delete': gone.add((q[1],q[2]))
    if q[0]=='add': T.append((q[1],q[2]))
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] in sp and (q[0],q[1]) not in gone: B[q[1]].add(q[0])
for s,a in T:
    if a in sp: B[a].add(s)
SE={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[0] in sp: SE[q[0]]=q[1]; B[q[0]].add(q[1])
al=sorted({s for v in B.values() for s in v}); pat=S+'/lanes/ED2/n1/w/who.pat'; open(pat,'w').write('\n'.join(al)+'\n')
fs=sorted(e.name for e in os.scandir(D) if e.name.endswith('.obj'))
def f(part): return subprocess.run(['grep','-aoF','-f',pat,'-H']+part,cwd=D,capture_output=True).stdout.decode('latin1')
H=collections.defaultdict(set)
with Pool(3) as p:
    for o in p.imap_unordered(f,[fs[i:i+400] for i in range(0,len(fs),400)]):
        for l in o.splitlines():
            n,s=l.split(':',1); H[s].add(n[:8])
with open(S+'/keep/ED6/L2/WHO.tsv','w') as o:
    for a in sorted(sp):
        o.write('## %s %s self=%s\n'%(a,sp[a]['status'],SE.get(a,'-')[:150]))
        for s in sorted(B[a],key=lambda s:-len(H[s])): o.write('   %d\t%s\t%s\n'%(len(H[s]),s[:170],' '.join(sorted(H[s])[:14])))
