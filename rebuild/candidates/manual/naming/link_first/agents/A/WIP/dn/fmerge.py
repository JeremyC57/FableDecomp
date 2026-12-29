import os,collections,re
S=os.environ['S']; pre=os.environ.get('PRE','free'); C=collections.defaultdict(list); info={}; K=collections.defaultdict(list)
for i in range(3):
    for l in open(f'{S}/oc/dn/{pre}.{i}.tsv'):
        a,n,st,o,r,m,k=l.rstrip('\n').split('\t'); C[a].append((float(r),int(m),k)); info[a]=(int(n),st,o); K[k].append((float(r),a))
stand=collections.defaultdict(set)
for l in open(S+'/prog_now/NAMES.tsv'):
    c=l.split('\t'); stand[c[1]].add(c[0])
out=[]
for a in sorted(C):
    L=sorted(C[a],reverse=True); r,m,k=L[0]; n,st,o=info[a]
    if k==o or r<0.75: continue
    s=L[1][0] if len(L)>1 else 0; oth=sorted(K[k],reverse=True); s2=max([x for x,b in oth if b!=a] or [0])
    if oth[0][1]!=a: continue
    out.append((a,st,o,k,r,s,s2,n,m,' '.join(sorted(stand.get(k,set()) - {a}))))
print(len(out),collections.Counter(x[1] for x in out)); clear=[x for x in out if x[4]-max(x[5],x[6])>=0.08 and not x[9]]
print('clear',len(clear),'name stands elsewhere',sum(1 for x in out if x[9]))
W=open(f'{S}/oc/dn/BODY_{pre}.tsv','w')
W.write('address\tstatus\tours\tpdb_name\tlikeness\tsecond_name\tsecond_address\tinstructions\tinstructions_debug\tpdb_name_stands_at\n')
for x in out: W.write('\t'.join(map(str,x))+'\n')
for x in clear: print(x[0],x[1][:12],x[2][:75],'=>',x[3][:90],x[4],x[5],x[6],'n%d/%d'%(x[7],x[8]))
