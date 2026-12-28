from pick import *
CD=pickle.load(open(BD+'cand14.pkl','rb'));n=collections.Counter();ex=collections.defaultdict(list)
for f,c in CD.items():
    a=Q.fa(f)
    for q in c[:2]:
        x=q[1];fl=tuple(q[2]) if len(q)>2 and q[2] is not None else flags(a)
        k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
        if k not in CA:n['not run']+=1;continue
        r=CA[k]
        t=re.sub(r"'[^']*'|\d+|[0-9a-f]{8}",'#',r)[:100] if isinstance(r,str) else r['own'];n[t]+=1;ex[t].append((a,q[0],r[:260] if isinstance(r,str) else (r['ownname'],[ (s) for s in r['syms']][:3])))
for t,c in n.most_common(16):
    print(c,t)
    for e in ex[t][:3]:print('     ',str(e)[:420])
