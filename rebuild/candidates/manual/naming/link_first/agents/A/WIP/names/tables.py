"""class tables: which header or source declares the class whose table is wrong, so that one edit closes many"""
import os,csv,re,collections as C,subprocess
S=os.environ['S'];W=S+'/wt_coord/rebuild/'; R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
tb=R(S+'/lanes/LK2/out4/cut/tables_norightcopy.tsv')
def cls(t):
    m=re.match(r'\?\?_7(.*)@@6B',t); return m[1] if m else t
src={}
for l in open(S+'/lanes/LK2/lp4/rows.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); src[w[0]]=w
print(list(src.items())[:2])
inc=set(f[:-2] for f in os.listdir(W+'include/engine'))
k=C.Counter(); lists=C.defaultdict(list)
for r in tb:
    c=cls(r['table']).split('@')[0]
    where='shared header' if c in inc else 'template' if c.startswith('?$') else 'stand-in name' if re.search(r'[0-9a-f]{8}|^T$|Vtable|Stand',c) else 'other'
    k[(where,r['verdict'])]+=1; lists[where].append((int(r['copies']),r['table'],r['closest_object'],r['first_wrong_slot'][:60]))
for a,n in sorted(k.items(),key=lambda x:-x[1]): print(n,a)
for w in lists: print('==',w,len(lists[w])); [print('  ',x) for x in sorted(lists[w],reverse=True)[:8]]
