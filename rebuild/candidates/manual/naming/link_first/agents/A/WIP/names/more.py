import os,sys,csv,collections as C
S=os.environ['S'];sys.path.insert(0,S+'/names'); import copies as K
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
O=S+'/lanes/LK2/out4/'
priv={r['name'] for r in R(O+'cut/private.tsv')}; c=R(S+'/names/copies.tsv'); bad=[r for r in c if r['verdict']!='equal']
print('both populations',len(priv&{r['name'] for r in c}))
row={}
for l in open(S+'/lanes/LK2/lp4/rows.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); row[w[0]]=w+['']*5
fl=lambda a:(row.get(a) or ['']*5)[3]
f=C.Counter(); nf=C.defaultdict(set)
for r in bad:
    k='same flags' if fl(r['object'])==fl(r['home']) else 'other flags'; f[(r['verdict'],k)]+=1; nf[k].add(r['name'])
print(f); print('functions with a differing copy at the same flags',len(nf['same flags']),'only at other flags',len(nf['other flags']-nf['same flags']))
n=C.Counter(r['name'] for r in bad if fl(r['object'])==fl(r['home'])); t=sum(n.values()); s=0
for i,(a,v) in enumerate(n.most_common(),1):
    s+=v
    if i in(10,50,100,250,500,1000): print('top',i,'functions cover %.0f%% of %d'%(100*s/t,t))
sh=R(O+'cut/shared.tsv'); g=C.Counter(); ex=C.defaultdict(list)
for r in sh:
    rows=r['rows'].split(); h={}
    for a in rows:
        K.need[a].add(r['name'])
        for m,ob,x,t_,l,cc in K.one(a):
            if m==r['name']: h[a]=(x,t_)
    v='no object' if len(h)<len(rows) else 'all rows the same code' if len(set(h.values()))==1 else 'same bytes, other callees' if len({x[0] for x in h.values()})==1 else 'different code'
    g[v]+=1; g['rows: '+v]+=len(rows); ex[v].append((r['name'],rows))
print(g)
for v in ex: print('==',v); [print('  ',a[:120],b[:4]) for a,b in ex[v][:14]]
