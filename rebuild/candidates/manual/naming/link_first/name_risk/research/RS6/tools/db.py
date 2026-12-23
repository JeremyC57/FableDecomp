"""db.py: joins ALIASES with uses, definers, tracker status and PDB membership -> work/db.json"""
import sys,os,json,re,collections,subprocess
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *
sys.path.insert(0,W+'/tools/decomp_pipeline')
sys.dont_write_bytecode=True
import naming_status as NS
pdb=NS.pdb_names()
def sets(s):
    r=[]
    return r
AL=aliases(); X={a[0]:a for a in AL}
na={r[0]:r for r in tsv(LK+'/out4/alias/names_alias.tsv') if r[0] in X}
slf=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False))
count=collections.Counter(re.sub(r'\?A0x[0-9a-f]{8}','?A0x',v) for v in slf.values())
rec=json.load(open(ME+'/work/rec.json'))
use=collections.defaultdict(set); dfn=collections.defaultdict(dict); ref=collections.defaultdict(lambda:collections.defaultdict(set)); alt=collections.defaultdict(set)
for q in tsv(ME+'/work/coff_alias.tsv',False):
    o,k,s=q[:3]
    if k=='U': use[s].add(o)
    elif k=='D': dfn[s][o]=(q[4],q[5],q[6])
    elif k=='R': ref[s][o].add(q[4])
    elif k=='A': alt[s].add(o)
desc=set()
for r in tsv(W+'/rebuild/oracles/descriptive_names.tsv',False):
    for c in r:
        if c.startswith(('?','_','@')): desc.add(c)
def norm(s): return NS.norm(s)
def rank(s):
    if not s: return 'none'
    if norm(s) in pdb: return 'pdb'
    if NS.STANDIN.search(s): return 'standin'
    if s in desc: return 'descriptive'
    try:
        if NS.is_std(s): return 'std'
    except Exception: pass
    return 'plain'
out=[]
for x,p,ad in AL:
    r=na.get(x)
    a=ad or (r[3].lower() if r and r[3] else '')
    m=re.search(r'_?_?lkfn_([0-9a-f]{8})',p)
    if m: a=a or m.group(1)
    real=slf.get(a,'') or p
    rc=rec.get(a,{})
    out.append(dict(x=x,p=p,a=a,row=real,shared=count.get(re.sub(r'\?A0x[0-9a-f]{8}','?A0x',real),0),
      users=sorted(use[x]),defs={o:v for o,v in dfn[x].items()},refs={o:sorted(v) for o,v in ref[x].items()},alt=sorted(alt[x]),
      rx=rank(x),rp=rank(real),status=rc.get('status',''),sets=rc.get('pdb_sets',''),cls=(r[1] if r else ''),reason=(r[8] if r else ''),nspell=rc.get('n_spellings',0)))
json.dump(out,open(ME+'/work/db.json','w'))
print(len(out),'no addr',sum(not o['a'] for o in out))
print('real!=p',sum(o['row']!=o['p'] for o in out))
print(collections.Counter((o['rx'],o['rp']) for o in out).most_common())
print('defined by copies',sum(bool(o['defs']) for o in out),'no users no defs',sum(not o['users'] and not o['defs'] for o in out))
def tabonly(o): 
    c=[s for v in o['refs'].values() for s in v]
    return bool(c) and all(s.startswith('??_7') for s in c)
print('table only',sum(tabonly(o) for o in out),'no refs',sum(not o['refs'] for o in out))
u=[len(set(o['users'])|set(o['defs'])) for o in out]
print('user objects: total pairs',sum(u),'distinct objs',len({x for o in out for x in list(o['users'])+list(o['defs'])}),collections.Counter(min(v,10) for v in u))
