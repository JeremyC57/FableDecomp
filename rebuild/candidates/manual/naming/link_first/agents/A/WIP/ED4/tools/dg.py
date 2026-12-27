"""dg.py ADDR...: for a non-virtual deleting destructor: nearest landed neighbours whose PDB name lies in few objects, then the QAEPAXI ??_G names of these objects (FableWin, Ego_r) that no landed row has"""
import sys,re,glob,collections,bisect
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>0}
src={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp') if re.search('_[0-9a-f]{8}.cpp$',f)}; K=sorted(src)
def nm(k):
    s=SS.get(k)
    if s: return s
    m=re.search(r'// Leaf: ([?_@]\S+)',open(src[k],errors='replace').read()); return m[1] if m else ''
O=collections.defaultdict(set); G=collections.defaultdict(list)
for t,p in (('FW','ghidra_out/fablewin_obj_functions.tsv'),('ER','ghidra_out/egor_obj_functions.tsv')):
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6 and q[6]:
            o=q[0].split('\\')[-1]; O[q[6]].add(o)
            if q[6].startswith('??_G') and 'QAEPAXI@Z' in q[6]: G[o].append((t,q[1],q[3],q[6]))
for a in sys.argv[1:]:
    i=bisect.bisect_left(K,a); obs=[]
    for side in (range(i-1,i-30,-1),range(i+1,i+30)):
        for j in side:
            o=O.get(nm(K[j]),())
            if 0<len(o)<=2: obs.append((K[j],sorted(o))); 
            if len([x for x in obs if (x[0]<a)==(K[side[0]]<a)])>=3: break
    print('##',a,obs)
    for o in sorted({y for x in obs for y in x[1]}):
        c=sorted({g[3] for g in G[o]}); print('   ',o,len(c),[x[:110] for x in c[:14]])
