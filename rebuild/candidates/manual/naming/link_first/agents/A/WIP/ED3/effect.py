#!/usr/bin/env python3
"""effect.py KIT [-v] : what the kit's new objects change against HEAD's (_work/obj/<a>.head.obj, .new.obj), every section but debug data:
class table slots, copies gone / come / changed in bytes / changed in called names, and any difference in the row's own function. Prints counts and lines for the README."""
import sys,os,re,glob,collections
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff,N
K=os.environ['KITS']+'/'+sys.argv[1]; O=K+'/_work/obj/'
if not os.path.isdir(O): O=os.environ['L']+'/work_'+sys.argv[1]+'/obj/'
own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(K+'/OWNERS.tsv').read().splitlines()[1:]}
def items(p):
    secs,syms=coff(p); out={}
    by=collections.defaultdict(list)
    for s in syms.values():
        if s['sec']>0 and s['cls'] in(2,3) and not s['name'].startswith('.') : by[s['sec']].append(s)
    for i,x in enumerate(secs,1):
        if x['name'].startswith('.debug') or x['name']=='.drectve': continue
        ext=sorted((s for s in by[i] if not s['name'].startswith('$')),key=lambda s:s['value'])
        lab=lambda n:'$L' if n.startswith('$L') else N(n)
        rel=[(o,t,lab(syms[k]['name'])) for o,k,t in x['rel']]
        for j,s in enumerate(ext or [dict(name=x['name'],value=0)]):
            a=s['value']; b=ext[j+1]['value'] if j+1<len(ext) else x['size']
            if s['name'].startswith('??_7'): a,b=a,x['size']
            key=N(s['name']) if ext else x['name']+'#'
            out.setdefault(key,[]).append((x['name'],x['raw'][a:b],tuple(r for r in rel if a<=r[0]<b),a))
    return out
T=collections.Counter(); cls=set(); gone=collections.defaultdict(list); come=collections.defaultdict(list); byt=collections.defaultdict(list); nam=collections.defaultdict(list); ownd=[]; slots=[]; rowsT=set()
for a in open(K+'/rows.txt').read().split():
    h,n=items(O+a+'.head.obj'),items(O+a+'.new.obj'); me=N(own.get(a,''))
    if me in h and me in n and h[me][0][1:3]!=n[me][0][1:3]: ownd.append((a,'bytes' if h[me][0][1]!=n[me][0][1] else 'names',[ (x[2],y[2]) for x,y in zip(h[me][0][2],n[me][0][2]) if x!=y][:3]))
    if me not in h or me not in n: ownd.append((a,'own function not found under one name',me))
    for k in sorted(set(h)|set(n)):
        if k==me or k.startswith('.') : continue
        if k not in n: gone[k].append(a); continue
        if k not in h: come[k].append(a); continue
        x,y=h[k][0],n[k][0]
        if k.startswith('??_7'):
            p={r[0]-x[3]:r[2] for r in x[2]}; q={r[0]-y[3]:r[2] for r in y[2]}
            for z in sorted(set(p)|set(q)):
                if p.get(z)!=q.get(z): T['slots']+=1; cls.add(k); rowsT.add(a); slots.append((a,k,z//4,p.get(z,'-'),q.get(z,'-')))
        elif x[1]!=y[1] and [r[:2] for r in x[2]]!=[r[:2] for r in y[2]] or x[1]!=y[1]: byt[k].append(a)
        elif x[2]!=y[2]: nam[k].append(a)
print('slots that name another function: %d in %d rows, %d tables'%(T['slots'],len(rowsT),len(cls)))
print('own function differs:',ownd or 'no row')
for t,d in (('copies gone',gone),('copies come',come),('copies with other bytes',byt),('copies with other called names',nam)):
    print('%s: %d'%(t,sum(map(len,d.values()))))
    for k,v in sorted(d.items()): print('  ',k,' '.join('0x'+x.upper() for x in v)[:300])
if '-v' in sys.argv: [print(*s) for s in slots]
