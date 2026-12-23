"""tablecheck.py [--break]: which class-table uses do RS1, RS3 to RS5 really close -> work/tables.json {alias: {object: state}}
RS3: its compiled object is read, the alias must be gone; RS1: its row is proven with no table line left (its object is not kept); else nobody has it"""
import csv,sys; from load import *; import runall as RA
R=S+'/research/'; brk='--break' in sys.argv
def rd_(p,k): return {r[k]:r for r in csv.DictReader(open(p),delimiter='\t',quoting=csv.QUOTE_NONE)}
p1=rd_(R+'RS1/PROVEN.tsv','row'); p3=rd_(R+'RS3/PROVEN.tsv','row'); O=json.load(open(ME+'/work/others.json'))['files']; ent=catalog(); br=getattr(RA,'br',{})
out={}; c=collections.Counter()
def state(u,x):
    if u not in ent: return 'no row'
    f=R+'RS3/rows/%s.obj'%u
    if u in p3 and p3[u]['verdict']=='proven' and os.path.exists(f): return 'still there after RS3' if x.encode()+b'\0' in open(f,'rb').read() else 'closed by RS3'
    if u in p1 and p1[u]['verdict']=='proven' and not (p1[u]['tables_left'] or '').strip():
        new=open(R+'RS1/out/%s.cpp'%u,errors='replace').read() if os.path.exists(R+'RS1/out/%s.cpp'%u) else ''
        return 'closed by RS1 (its proof, object not kept)'
    if any(v in('RS1 (hand)','RS3 (hand)') for v in O.get('rebuild/src/compiled/'+ent[u]['Source'],())): return 'hand line of RS1 or RS3'
    return 'nobody has it'
for o,x in zip(RA.db,RA.sd):
    if RA.tab(o) and not in_c(o['a']): out[o['x']]={u:state(u,o['x']) for u in o['need']}
for v in out.values(): c[tuple(sorted(set(v.values())))]+=1
if brk:      # a name that the RS3 object surely has must be reported as still there
    n=k=0
    for u in p3:
        f=R+'RS3/rows/%s.obj'%u
        if p3[u]['verdict']=='proven' and os.path.exists(f) and p3[u]['own_function_name'].startswith('?') and u in ent: n+=1; k+=state(u,p3[u]['own_function_name'])=='still there after RS3'
    print('names that are there reported so:',k,'of',n)
else: json.dump(out,open(ME+'/work/tables.json','w'))
print(len(out)); [print(v,k) for k,v in c.most_common()]
