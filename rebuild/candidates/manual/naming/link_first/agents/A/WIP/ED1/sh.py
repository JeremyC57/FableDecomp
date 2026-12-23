import sys; sys.path.insert(0,sys.argv[0].rsplit('/',1)[0])
from comp import *
S=rd('RS5/SHARED.tsv')
use=collections.defaultdict(list)
for x in U: use[x['retail_address']].append(x['using_row'])
a,b=int(sys.argv[1]),int(sys.argv[2])
for s in S[a:b]:
    e=EN.get('S%d'%S.index(s)); print('\n##',S.index(s),s['name'][:110],s['rows_compared'],e and (e['class'],e['group'],e['right_name'][:60]))
    for r in s['rows'].split():
        es=[x for x in ed.get(r,[])]
        print('  ',r,st(r),'|',' ; '.join(x['group']+'/'+x['method'][:4]+' '+x['ready_file'][:6]+' '+x['new'][:120] for x in es),'| uses',[(q,st(q)) for q in use.get(r,[])])
