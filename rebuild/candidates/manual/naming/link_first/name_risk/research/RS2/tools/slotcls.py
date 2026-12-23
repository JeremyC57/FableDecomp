import csv,os,collections,pickle,ren
S=os.environ['S']; R=S+'/research/RS2/'
db,tr,slf,fin,lines,d,tabs=ren.load()
rd=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
sl=rd(R+'SLOTS.tsv'); c=collections.Counter(); w=collections.Counter()
for r in sl:
    a=r['retail_address']; l,p,s=d.get(a,(None,)*3)
    k='row name differs' if p else 'row name right'
    kk=('dtor glue' if p and p.startswith('??_G') else 'thunk' if p and '@@W' in p else 'fn') if p else ''
    c[k,kk]+=1
    if p: w[a]+=1
print(c,len(w)); print([ (a,n,d[a][:2]) for a,n in w.most_common(25)])
rows=set(d); g=[a for a in rows if d[a][1].startswith('??_G')]
print(len(rows),'rows;',len(g),'deleting destructors;',sum('@@Y' in d[a][0] for a in g),'free functions')
print(sum(1 for a in rows if '@@W' in d[a][1]),'thunks', len(set(w)),'in SLOTS lines')
# tables whose copies would be complete only with the rename
T=rd(R+'TABLES.tsv'); print(collections.Counter(x['verdict'] for x in T))
