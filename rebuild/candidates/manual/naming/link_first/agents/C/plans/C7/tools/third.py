"""third.py: for homes where neither the landed nor a used name is in a PDB, list PDB spellings of the same Name@Class."""
import sys; sys.path.insert(0,'.')
from base import *
an=tsv(ME+'/data/an1.tsv'); g=collections.OrderedDict()
for x in an: g.setdefault(x['addr'],[]).append(x)
pre=collections.defaultdict(set)
def key(s):
    m=re.match(r'^(\?\?[0-9A-Z_]|\?)(.*?)@@',s); return m.group(1)+m.group(2)+'@@' if m else s
for s in sets: pre[key(s)].add(s)
def third(a):
    c=set()
    for x in g[a]:
        for s in (x['L'],x['U']):
            k=key(s); c|=pre.get(k,set()) if '@' in k else set()
            for suf in ('_Retail','_Methods','View','Calls'):
                c|=pre.get(k.replace(suf+'@@','@@'),set())
    return c
if __name__=='__main__':
    n=0
    for a,v in g.items():
        if v[0]['pl']!='.' or any(x['pu']!='.' for x in v): continue
        c=third(a)
        if c: n+=1; print(a,claim(a),v[0]['L'][:150],'\n    U',' | '.join(x['U'][:150] for x in v),'\n    Z',' | '.join(pdb(s)+' '+s[:170] for s in sorted(c)[:5]))
    print(n)
