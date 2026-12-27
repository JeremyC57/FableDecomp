import csv,re
from collections import Counter,defaultdict
csv.field_size_limit(10**9)
S='/tmp/claude-0/s/912842151751/scratchpad/research/'
D='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/name_risk/research/RS6/'
rd=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
F=rd(D+'FOR_C.tsv'); f={(r['name_used'],r['row']):r for r in F}
adr=lambda x:x.lower().replace('0x','').strip().zfill(8)
mine=defaultdict(list)
for c in ('C2','C3','C4','C7'):
    for r in rd(S+c+'/EDITS.tsv'):
        for a in re.findall(r'(?<![0-9a-f])[0-9a-f]{8}(?![0-9a-f])',adr(r.get('retail_address') or '')): mine[(r['old'],a)].append((c,r))
print('FOR_C',len(F),'plan pairs',len(mine),'both',len(set(f)&set(mine)))
res=Counter();diff=[]
for k in set(f)&set(mine):
    a=f[k]['right_name'].strip()
    for c,r in mine[k]:
        n=(r['new'] or '').strip()
        if n==a: res['same']+=1
        elif not n.startswith('?'): res['C by hand/no name: '+c]+=1
        else: res['differ '+c]+=1; diff.append((c,k[1],k[0],n,a,f[k]['which_side_changes'],f[k]['evidence'],r['evidence']))
print(res)
csv.writer(open(S+'rs6_diff.tsv','w'),delimiter='\t').writerows(diff)
only=[k for k in f if k not in mine]
print('A only',len(only),Counter(f[k]['which_side_changes'] for k in only)); print(Counter(('00980000'<=k[1]<'00c00000' and 'eng' or 'scr') for k in only)); print('objects using, A only: 0 =',sum(f[k]['objects_that_use_it']=='0' for k in only))
for d in diff[:14]: print([str(x)[:170] for x in d])
