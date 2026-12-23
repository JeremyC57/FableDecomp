#!/usr/bin/env python3
"""pagain.py KDIR : every function COMDAT a trial object defines that HEAD's object lacks (or had with another selection), with its home row (self_symbols)"""
import sys,os,glob,subprocess,collections
W=os.environ['W']; B=os.environ['S']+'/p9_b6/'
def syms(o):
    r=subprocess.run(['python3',B+'tools/syms.py',o],capture_output=True,text=True).stdout.split('\n'); return {l.split(' ',1)[1]:l.split(' ',1)[0] for l in r if l and l[0] in 'DPC'}
home={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); home.setdefault(q[1],q[0])
need=collections.defaultdict(list)
for f in sorted(glob.glob(sys.argv[1]+'/src/*.cpp')):
    a=os.path.basename(f)[:-4]; h=os.path.basename(glob.glob(f'{W}/rebuild/src/compiled/00/*/*_{a}.cpp')[0])[:-4]
    x=syms(f'{B}try/{h}_{a}/{a}.obj'); y=syms(f'{B}try/{a}_{a}/{a}.obj')
    for s,k in y.items():
        if x.get(s)!=k and not s.startswith('??_C') and not s.startswith('??_7') and not s.startswith('??_R'):
            need[s].append((a,x.get(s,'-'),k))
for s,v in need.items(): print(home.get(s,'nohome'),s,';'.join(f'{a}:{o}>{k}' for a,o,k in v),sep='\t')
