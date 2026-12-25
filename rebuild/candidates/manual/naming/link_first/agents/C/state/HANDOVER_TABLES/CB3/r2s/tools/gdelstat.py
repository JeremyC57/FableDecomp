import ren,collections,rowfix2 as F
db,tr,slf,fin,lines,d,tabs=ren.load()
g=[a for a in d if d[a][1].startswith('??_G')]; c=collections.Counter(); ex={}
for a in g:
    x=F.virt.tcls(d[a][1].replace('??_G','??_7').split('@@')[0]+'@@6B@')
    r=F.V.rec(x) if x else None; h=F.hclass(x) if x else []
    b=F.bases(x) if x else []; rc=[bool(F.RC.get(y,(None,))[0]) for y in b]
    k=('header' if h else 'no header','rec' if r else 'no rec',len(b),all(rc),'implicit' if r and all(m['artificial'] for m in r[1] if m['name'].startswith('~')) else 'declared'); c[k]+=1; ex.setdefault(k,(a,x,b))
for k,n in c.most_common(): print(n,k,ex[k])
