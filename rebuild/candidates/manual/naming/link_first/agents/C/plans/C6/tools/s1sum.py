"""s1sum.py : stage-1 totals: expected cured copies per cluster = size * share of probed holders cured (strict / also accepting a new pick-any copy that has no landed row)."""
import json,collections,sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from held import held
ME=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
G=collections.defaultdict(list)
for l in open(ME+'/tmp/clusters.tsv').read().splitlines(): k,n,a,h=l.split('\t'); G[k].append((n,a,h))
R=collections.defaultdict(dict)
for f in('stage1','stage1b','stage1c'):
    for l in open(ME+'/tmp/%s.jsonl'%f):
        r=json.loads(l)
        for x in r['res']:
            q=2 if x.get('cure') else 1 if any(w[2].startswith('others change: +') and all(m[0]=='+' for m in w[2][15:].split()) for w in x.get('why',[])) else 0
            R[r['key']][(x['n'],x['a'])]=max(q,R[r['key']].get((x['n'],x['a']),0))
tot=free=p=s=c=0;U=[]
for k,v in G.items():
    fr=sum(1 for x in v if not held(x[1])); tot+=len(v); free+=fr
    if R[k]:
        p+=fr; n=len(R[k]); a=sum(q==2 for q in R[k].values())/n; b=sum(q>=1 for q in R[k].values())/n; s+=a*fr; c+=b*fr
        if b<1: U.append(((1-b)*fr,k))
print('copies',tot,'free',free,'in probed clusters',p,'strict',round(s),'with new unlanded copy',round(c), 'free unprobed',free-p,'small(<3)',sum(len(v) for v in G.values() if len(v)<3))
for x,k in sorted(U,reverse=True)[:int(sys.argv[1]) if len(sys.argv)>1 else 0]: print(round(x),k)
