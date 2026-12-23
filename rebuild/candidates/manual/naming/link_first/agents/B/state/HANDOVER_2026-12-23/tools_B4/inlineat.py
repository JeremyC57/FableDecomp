"""inlineat.py KDIR ADDR.. : objects (kit rows KDIR/n, outside KDIR/wo and pf sdo) that define the row's new name, and whether the row's own code calls it: no call = the matching code has it expanded"""
import sys,re,os,glob
src=open('LANEROOT/p9_b4/k_lo/emu/dirt.py').read(); i=src.index('class Obj:'); j=src.index('u=Uc('); exec('import struct\n'+src[i:j])
B='LANEROOT/p9_b4/'; K=sys.argv[1]; own={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(B+K+'/own.tsv')}
SELF={}
for l in open(B+'w2/rebuild/oracles/self_symbols.tsv',errors='replace'): q=l.split('\t'); SELF[q[0]]=q[1]
N=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
F={}
for p in sorted(glob.glob(B+K+'/wo/*.obj'))+sorted(glob.glob(B+K+'/n/*.obj')): F[os.path.basename(p)[:8]]=p
for a in sys.argv[2:]:
    n=own[a]; r={'expanded':[],'called':[],'?':[]}
    for x,p in F.items():
        if x==a: continue
        try: o=Obj(p)
        except Exception: continue
        if n not in o.ext: 
            continue
        leaf=own.get(x) or SELF.get(x); L=[m for m in o.ext if leaf and N(m)==N(leaf)]
        if not L: r['?'].append(x); continue
        sc=o.ext[L[0]][0]; r['called' if any(o.S[s][0]==n for _,s,_ in o.rel(sc)) else 'expanded'].append(x)
    print(a,n[:70],{k:v for k,v in r.items() if v})
