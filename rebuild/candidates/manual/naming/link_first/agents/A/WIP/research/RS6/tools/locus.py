"""locus.py: for every (object, alias) where the wrong name is declared -> work/locus.json"""
from kinds import *; import src
db=json.load(open(ME+'/work/db.json')); ent=catalog()
def strip(n): return re.split(r'<',n)[0]
def find(sp,x):
    d=parse(x); f=strip(d['base']) if not d['name'].startswith('operator') else d['name']
    comps=[strip(c) for c in d['comps']]; files=[sp]+src.closure(sp)
    cls=comps[-2] if len(comps)>1 and d['st'] not in('free','c') else ''
    if d['name']=='' : return ('?','','')
    if cls:
        pat={'<ctor>':cls}.get(f,f)
        if d['name'].startswith('<ctor>') or f==cls: pat=cls
        if d['name'].startswith('<dtor>') or f=='~'+cls: pat='~'+cls
        if d['name'].startswith("`"): pat=None
        hit=None
        for p in files:
            for s in src.sc(p):
                if s['name']==cls and s['kind']!='namespace':
                    where='row' if p==sp else 'hdr'
                    if pat is None: return (where+'_class_gen',p,s['namepos'])
                    q=src.inside(p,s,pat) if not pat.startswith('operator') else [s['body']+m.start() for m in re.finditer(re.escape(pat).replace('\\ ','\\s*')+r'\s*\(',src.load(p)[1][s['body']:s['end']])] or [s['body']+m.start() for m in re.finditer(r'operator\s*'+re.escape(pat[8:].strip())+r'\s*\(',src.load(p)[1][s['body']:s['end']])]
                    if q: return (where+'_member',p,q[0])
                    hit=hit or (where+'_class_only',p,s['namepos'])
        return hit or ('no_class','','')
    if f.startswith('operator'): rx=re.compile(r'operator\s*'+re.escape(f[8:].strip())+r'\s*\(')
    else: rx=re.compile(r'(?<![\w~.>:])'+re.escape(f)+r'\s*\(')
    for p in files:
        for m in rx.finditer(src.load(p)[1]):
            if src.depth0(p,m.start()) : return (('row' if p==sp else 'hdr')+'_free',p,m.start())
    return ('no_decl','','')
out=[]; c=collections.Counter()
import time; t0=time.time()
for i,o in enumerate(db):
    L=[]
    for u in sorted(set(o['users'])|set(o['defs'])):
        if u not in ent: L.append((u,'no_row','','')); c['no_row']+=1; continue
        sp=W+'/rebuild/src/compiled/'+ent[u]['Source']
        r=find(sp,o['x']); L.append((u,)+r); c[r[0]]+=1
    out.append(L)
json.dump(out,open(ME+'/work/locus.json','w')); print(time.time()-t0,c.most_common())
