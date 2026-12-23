#!/usr/bin/env python3
"""pacmp.py KDIR : every gained copy of pagain.tsv against its home row's object (kit source first, else HEAD): selection of the home, comdat_cmp result"""
import sys,os,glob,subprocess,csv
from concurrent.futures import ThreadPoolExecutor
W=os.environ['W']; LT=W+'/'+os.environ['LT'] if not os.environ['LT'].startswith('/') else os.environ['LT']; B=os.environ['S']+'/p9_b6/'; K=sys.argv[1]
ad={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); 
    if len(q)>1: ad.setdefault(q[0],set()).add(q[1].lower().replace('0x','').zfill(8))
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); ad.setdefault(q[1],set()).add(q[0])
def src(a):
    k=f'{K}/src/{a}.cpp'
    if os.path.exists(k): return k
    p=glob.glob(f'{W}/rebuild/src/compiled/00/*/*_{a}.cpp'); return p[0] if p else None
def obj(a):
    f=src(a); o=f'{B}try/{os.path.basename(f)[:-4]}_{a}/{a}.obj'
    if not os.path.exists(o): subprocess.run(['bash',B+'tools/try.sh',f,a],capture_output=True)
    return o
rows=[l.rstrip('\n').split('\t') for l in open(K+'/pagain.tsv')]
hs={a for r in rows for a in ad.get(r[1],()) if src(a)}
with ThreadPoolExecutor(2) as ex: O=dict(zip(sorted(hs),ex.map(obj,sorted(hs))))
for r in rows:
    A=[a for a in sorted(ad.get(r[1],())) if a in O]
    if not A: continue
    for a in A:
        s=subprocess.run(['python3',B+'tools/syms.py',O[a]],capture_output=True,text=True).stdout.split('\n'); sel=[l.split(' ',1)[0] for l in s if l.endswith(' '+r[1])]
        for c in r[2].split(';'):
            c=c.split(':')[0]
            if c==a: continue
            x=subprocess.run(['python3',LT+'/coordinator/kit/comdat_cmp.py',r[1],f'{B}try/{c}_{c}/{c}.obj',O[a]],capture_output=True,text=True)
            print(a,(sel or ['none'])[0],c,(x.stdout.strip().split('\n') or ['?'])[-1][:20] if x.returncode in(0,1) else 'ERR',r[1][:140],sep='\t')
