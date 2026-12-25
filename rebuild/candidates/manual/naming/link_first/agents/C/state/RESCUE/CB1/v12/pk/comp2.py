import os,re
exec(open(os.environ['L']+'/v12/pk/kits.py').read().split("print(len(AF)")[0])
E_=[]
for f in('PLAN.tsv','PLAN_2.tsv','PLAN_3.tsv'):
    for l in open(S+'/r2/R1/'+f).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>=13: E_.append((q[0],q[1],q[2],q[3],q[11],q[12]))
print(len(E_),'plan lines')
# union rows over the same renamed address
par={}
def F(x):
    while par.setdefault(x,x)!=x: x=par[x]
    return x
adr={}
for r,st,o,n,k,a in E_:
    if o!=n and st!='NOEDIT': adr.setdefault(a or n,[]).append(r)
for a,rs in adr.items():
    for x in rs[1:]: par[F(x)]=F(rs[0])
    if re.match('[0-9a-f]{8}$',a) : pass
faulty={r for t,r in inst}; C={}
rows={r for r,*_ in E_}
for r in rows: C.setdefault(F(r),set()).add(r)
cs=sorted(((len(v),len(v&faulty)) for v in C.values() if v&faulty),reverse=True); print(cs[:15],sum(x for x,y in cs),len(cs)); print('faulty not in plan',len(faulty-rows),' '.join(sorted(faulty-rows)))
for r in sorted(faulty)[:4]: print([e for e in E_ if e[0]==r][:3])
print('=====')
pre=set().union(*[kits[k] for k in('C_ATMOS_1','C_BANK_CLASS_1','C_EVENT_LISTS_1','C_SYSTEM_LIST_1','C_BANK_LISTS_2','R1_HEADERS_1')])
rem=[v for v in C.values() if (v&faulty)-pre]; u=set().union(*rem)-pre; print('rows',len(u),'faulty',len((u&faulty)),'tables',len({t for t,r in inst if r in u}))
own={}
for r in u:
    for k,v in kits.items():
        if r in v and k.startswith('R1'): own.setdefault(k,set()).add(r)
print({k:len(v) for k,v in own.items()}, len(u-set().union(*own.values())))
other=[a.split('_')[-1] for a in ()]
