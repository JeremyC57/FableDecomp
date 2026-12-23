import csv,collections,re,sys
R='rebuild/candidates/manual/naming/link_first/name_risk/research/'
rd=lambda f:list(csv.DictReader(open(R+f),delimiter='\t',quoting=3))
own={r['row']:r for r in rd('editors/ROWS.tsv')}
mine=set(re.findall(r'\b[0-9a-f]{8}\b',open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p7_inflight/ED1.txt').read()))
held={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)<5: continue
    for k in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',f[2]): held[k.lower()]=(f[1],f[4])
E=rd('RS5/EDITS.tsv'); U=rd('RS5/USES.tsv'); EN={e['entry']:e for e in rd('RS5/ENTRIES.tsv')}
row=lambda f:(re.findall(r'([0-9a-f]{8})(?:_test)?\.cpp',f) or [f])[-1]
def st(r):
    if r in held and held[r][1]=='claimed' and held[r][0]!='A': return held[r][0]
    o=own.get(r)
    if o and o['claim']: return o['claim']
    if o and o['editor']!='calls': return o['editor']
    return 'mine' if r in mine else 'free'
# union find over rows by address of new name
par={}
def f(x):
    par.setdefault(x,x)
    while par[x]!=x: par[x]=par[par[x]]; x=par[x]
    return x
def u(a,b): par[f(a)]=f(b)
ed=collections.defaultdict(list)
for e in E:
    r=row(e['file_or_row']); ed[r].append(e); f(r)
for x in U:
    u(x['using_row'],x['retail_address']) 
comp=collections.defaultdict(set)
for r in list(par): comp[f(r)].add(r)
if __name__=='__main__':
    c=[]
    for k,v in comp.items():
        s=collections.Counter(st(r) for r in v); m={e['method'] for r in v for e in ed.get(r,[])}
        ents={x for r in v for e in ed.get(r,[]) for x in e['entries'].split()}
        c.append((len(v),dict(s),m,sorted(ents),sorted(v)))
    c.sort(key=lambda t:-t[0])
    print(len(c)); 
    for t in c[:15]: print(t[0],t[1],t[2],len(t[3]))
    ok=[t for t in c if set(t[1])<={'mine','free'} and t[2]<={'auto_respell'}]
    print('closed free auto comps',len(ok),sum(t[0] for t in ok)); print(collections.Counter(t[0] for t in ok))
    print(sum(1 for r in mine),collections.Counter(st(r) for r in {x['using_row'] for x in U}))
