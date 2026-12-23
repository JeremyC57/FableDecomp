"""facts per non-destructor entry: PDB sets of both names, near PDB names of the same function, homes/bindings of the used name, retail refs of each using row, claims"""
import sys;sys.path.insert(0,sys.path[0]);from common import *
R=inp();P=load_pdb();SE=selfs();B=bindings();CL=claims();E=catalog();I=src_index()
inv=collections.defaultdict(set)
for a,s in SE.items():inv[s].add(a)
def key(s):
    m=re.match(r'\?(\?\$?_?\w|\w+|\?_?.)',s)
    m=re.match(r'\?(\w[\w$]*)@(\w+)@',s)
    return m.groups() if m else None
K=collections.defaultdict(set);F=collections.defaultdict(set)
for s in P:
    k=key(s)
    if k:K[k].add(s);F[k[0]].add(s)
out=[]
for i,r in enumerate(R):
    if r['addr']=='00f35b40' and re.match(r'\?\?1.*@UAE@XZ$',r['used']):continue
    L,U,a=r['landed'],r['used'],r['addr']
    x=['#%d %s'%(i,a),'  L %s  pdb=%s selfs=%s'%(L[:200],','.join(sorted(P.get(L,()))) or '-',SE.get(a)==L)]
    x.append('  U %s  pdb=%s otherhome=%s bound=%s'%(U[:200],','.join(sorted(P.get(U,()))) or '-',','.join(sorted(inv.get(U,set())-{a})) or '-',','.join(sorted(B.get(U,()))) or '-'))
    for s in(L,U):
        k=key(s)
        if k and not P.get(s):
            for z in sorted(K.get(k,()))[:3]:x.append('    pdb~ %s [%s]'%(z[:230],','.join(sorted(P[z]))))
            if not K.get(k):x.append('    fn-only %s: %s'%(k[0],' '.join(sorted(F.get(k[0],()))[:4])[:300]))
    for w in r['rows'].split()[:6]:x.append('  use %s refs=%s self=%s'%(w,refs(w,a),SE.get(w,'')[:110]))
    h=[y+':'+CL[y][1] for y in [a]+r['rows'].split() if y in CL]
    x.append('  claims now: %s | list: %s | src %s'%(' '.join(h),r['held'],os.path.basename(I.get(a,'-'))))
    out.append('\n'.join(x))
open(ME+'/tmp/facts.txt','w').write('\n'.join(out))
