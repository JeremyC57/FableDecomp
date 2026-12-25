import os,re
L=os.environ['L'];S=os.environ['S'];P=L+'/v12/pk/'
kits={}
for k in('C_ATMOS_1','C_BANK_CLASS_1','C_EVENT_LISTS_1','C_SYSTEM_LIST_1','C_BANK_LISTS_2','C_BANK_CLASS_2','C_LIBPK_1x'):
    r=set()
    for f in(L+'/v12/%s.lst'%k,L+'/k/%s/KIT.tsv'%k,os.environ['KITS']+'/%s/rows.txt'%k,L+'/k/%s.patch'%k):
        if not os.path.exists(f): continue
        t=open(f,errors='replace').read()
        if f.endswith('.patch'): r|=set(re.findall(r'^\+\+\+ b/rebuild/src/compiled/\S*_([0-9a-f]{8})\.cpp',t,re.M))
        elif f.endswith('KIT.tsv'):
            for l in t.split('\n')[1:]:
                q=l.split('\t')
                if len(q)>6: r|=set(re.findall(r'[0-9a-f]{8}',q[6]))
        else: r|=set(t.split())
    kits[k]=r
for l in open(S+'/r2/R1/KITS.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>14: kits[q[1]]=set(re.findall(r'\b[0-9a-f]{8}\b',q[14]))
pk=set(open(P+'rows.lst').read().split())
AF=[l.rstrip('\n').split('\t') for l in open(P+'AF.tsv')][1:]
AF=[(q[2],q[3],q[1],set(q[9].split(','))) for q in AF if set(q[9].split(','))&pk]
inst=[(t,r) for t,n,f,w in AF for r in w if r in pk]
bad=set(); cur=None
for l in open(P+'vt2.txt'):
    m=re.match(r'(\w{8}) GATE2 (\w+)',l)
    if m: cur=m[1]; continue
    m=re.search(r'retail (\w{8}) slots \d+ BAD',l)
    if m: bad.add((m[1],cur))
print(len(AF),'tables',len(inst),'pairs',len({r for t,r in inst}),'rows'); left=set(inst); 
for k,r in kits.items():
    c={(t,x) for t,x in inst if x in r}; new=c&left; left-=c; full=[t for t,n,f,w in AF if not {(t,x) for x in w&pk}&left and {(t,x) for x in w&pk}&new]
    print('%-18s rows %3d faulty rows %3d tables %3d pairs-new %3d still-bad %d tables-finished %d'%(k,len(r),len({x for t,x in c}),len({t for t,x in c}),len(new),len(c&bad),len(full)))
print('left',len(left),len({t for t,x in left}),' '.join(sorted({x for t,x in left})))
