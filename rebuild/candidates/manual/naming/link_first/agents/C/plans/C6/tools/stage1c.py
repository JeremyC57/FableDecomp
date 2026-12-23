"""stage1c.py MAX : the two later candidate kinds (bodies_of_home, shared_std) on one holder of each still uncured cluster of >=3 row-modelled copies. -> tmp/stage1c.jsonl"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import probe
from probe import *
from held import held
KEEP=('bodies_of_home','shared_std'); oc=probe.cands
probe.cands=lambda *a,**k:[x for x in oc(*a[:7],maxn=40) if x[0] in KEEP]
G=collections.defaultdict(list)
for l in open(ME+'/tmp/clusters.tsv').read().splitlines(): k,n,a,h=l.split('\t'); G[k].append((n,a,h))
full=set();OUT=ME+'/tmp/stage1c.jsonl'
for f in('stage1','stage1b'):
    for l in open(ME+'/tmp/%s.jsonl'%f):
        r=json.loads(l)
        if r['res'] and any(x.get('cure') for x in r['res']): full.add(r['key'])
if os.path.exists(OUT): full|={json.loads(l)['key'] for l in open(OUT)}
N=lambda:sum(1 for _ in open(ME+'/tmp/COUNT')); n0=N(); g=open(OUT,'a')
for k,v in sorted(G.items(),key=lambda t:-len(t[1])):
    if len(v)<3 or k in full or 'copy=row' not in k or '@std@@' not in v[0][0]: continue
    if N()-n0>int(sys.argv[1]): print('BUDGET');break
    fr=[x for x in v if not held(x[1])][:1]; R=[]
    for n,a,h in fr:
        try: e,s,w=run(a,only=[n],save=False)
        except Exception as x: R.append(dict(n=n,a=a,err=repr(x)[:200])); continue
        R.append(dict(n=n,a=a,cure=[(y['kind'],y['note'],y['state']) for y in e],why=w.get(n,[])))
    g.write(json.dumps(dict(key=k,size=len(v),free=len(fr),res=R))+'\n'); g.flush()
print('DONE',N()-n0)
