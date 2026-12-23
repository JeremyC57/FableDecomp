import csv,os,sys,re,collections as C
S=os.environ['S'];sys.path.insert(0,S+'/names'); import claims
O=S+'/lanes/LK2/out4/'; R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
cl=claims.newest(S+'/wt_coord/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'); B={a for a,v in cl.items() if v[0]=='B' and v[1]=='claimed'}
for f in os.listdir(S+'/research/B_plans/lines'):
    B|=set(re.findall(r'\b(0[01][0-9a-f]{6})\b',open(S+'/research/B_plans/lines/'+f,errors='replace').read().lower())) if 0 else set()
al=R(S+'/research/RS6/ALIASES.tsv'); names={r['name_used'] for r in al}
user=C.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/coff.tsv',errors='replace'):
    w=l.split('\t',4)
    if w[2] in names: user[w[2]].add(w[0])
bands=[(0x400000,0x500000),(0x500000,0x600000),(0x600000,0x700000),(0x700000,0x800000),(0x800000,0x900000),(0x900000,0x980000),(0x980000,0xa00000),(0xa00000,0xa80000),(0xa80000,0xb00000),(0xb00000,0xc00000),(0xc00000,0xc60000),(0xc60000,0xcd0000),(0xcd0000,0xe00000),(0xe00000,0xf40000),(0xf40000,0x1200000),(0x1200000,0x1300000)]
def band(a):
    a=int(a,16)
    for i,(x,y) in enumerate(bands):
        if x<=a<y: return i
    return -1
T=C.defaultdict(C.Counter)
for r in al:
    h=(r['row'].split() or ['0'])[0]; u=user[r['name_used']]; T[band(h)]['alias home']+=1
    bs={band(x) for x in u}|{band(h)}
    if len(bs)==1: T[band(h)]['alias all inside']+=1
    if h in B or u&B: T[band(h)]['alias touches B']+=1
for r in R(S+'/wt_coord/rebuild/candidates/manual/naming/link_first/name_risk/COPIES.tsv'): T[band(r['landed_row'])]['copies home']+=1
for r in R(S+'/names/copies.tsv'):
    if r['verdict']!='equal': T[band(r['object'])]['copies held']+=1
for i in(1,2,3):
    for r in R(S+'/research/RS%d/TABLES.tsv'%i):
        a=r['closest_object']
        if a: T[band(a)]['tables RS%d'%i]+=1
for a in B: T[band(a)]['B claims']+=1
ks=['alias home','alias all inside','alias touches B','copies home','copies held','tables RS1','tables RS2','tables RS3','B claims']
print('band'.ljust(18),*[k.rjust(16) for k in ks])
for i,(x,y) in enumerate(bands): print('%06x-%06x'%(x,y),*[str(T[i][k]).rjust(16) for k in ks])
import pickle; pickle.dump(dict(user),open(S+'/names/alias_users.pkl','wb'))
