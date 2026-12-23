"""stage1.py BUDGET : probe up to 2 holders (3 if they disagree) of each cause cluster with >=3 copies, biggest first. -> tmp/stage1.jsonl"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
from held import held
G=collections.defaultdict(list)
for l in open(ME+'/tmp/clusters.tsv').read().splitlines():
    k,n,a,h=l.split('\t'); G[k].append((n,a,h))
n0=sum(1 for _ in open(ME+'/tmp/COUNT')) if os.path.exists(ME+'/tmp/COUNT') else 0; B=int(sys.argv[1]); OUT=ME+'/tmp/stage1b.jsonl'
done={json.loads(l)['key'] for l in open(OUT)} if os.path.exists(OUT) else set(); done|={json.loads(l)['key'] for l in open(ME+'/tmp/stage1.jsonl') if all(x.get('cure') for x in json.loads(l)['res']) and json.loads(l)['res']}; g=open(OUT,'a'); t0=time.time()
cnt=lambda: sum(1 for _ in open(ME+'/tmp/COUNT'))-n0 if os.path.exists(ME+'/tmp/COUNT') else 0
for k,v in sorted(G.items(),key=lambda t:-len(t[1])):
    if len(v)<3 or k in done: continue
    if cnt()>B: print('BUDGET'); break
    fr=[x for x in v if not held(x[1])]; pick=[];fs=set()
    for x in fr:
        if x[0] not in fs and len(pick)<2: pick.append(x);fs.add(x[0])
    for x in fr:
        if len(pick)<2 and x not in pick: pick.append(x)
    R=[];learn={}
    for n,a,h in pick:
        try: e,s,w=run(a,only=[n],learn=learn,maxn=9,save=False) 
        except Exception as x: R.append(dict(n=n,a=a,err=repr(x)[:200])); continue
        R.append(dict(n=n,a=a,cure=[(y['kind'],y['note'],y['state']) for y in e],why=w.get(n,[])))
        if e: learn={k:[gen(y['kind'],y['note']) for y in e]}
    g.write(json.dumps(dict(key=k,size=len(v),free=len(fr),res=R))+'\n'); g.flush()
print('DONE',cnt(),round(time.time()-t0))
