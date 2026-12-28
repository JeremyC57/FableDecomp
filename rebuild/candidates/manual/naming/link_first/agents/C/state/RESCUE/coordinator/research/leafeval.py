import glob,re,collections,pickle
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_coord/rebuild'
hits=[]
for p in sorted(glob.glob(S+'/research/gs/leafrun/part_*.out')):
    for l in open(p,errors='replace'):
        if 'USED by' in l:
            q=l.rstrip('\n').split('\t')
            if len(q)<5: continue
            d=[x for x in q if x.startswith('DIFF')]
            hits.append((q[0],q[1],q[2],(d or ['NODIFF '+l[:80]])[0].strip(),q[-1],[x for x in q if x.startswith('USED')][0]))
print('hits',len(hits),'rows',len({h[0] for h in hits}),'names',len({h[4] for h in hits}))
ps=open(W+'/build_candidates.ps1',encoding='utf-8-sig').read()
leaf=collections.defaultdict(set)
for b in ps.split('Address = ')[1:]:
    a=b[1:9]; m=re.search(r"Source = '([^']*)'",b)
    if not m: continue
    try: t=open(W+'/src/compiled/'+m[1],encoding='latin-1').read()
    except OSError: continue
    x=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M)
    if x: leaf[x[1]].add(a)
by=collections.defaultdict(list)
for h in hits: by[h[4]].append(h)
pickle.dump((hits,dict(leaf)),open(S+'/tmp1/leafhits.pkl','wb'))
for n,h in sorted(by.items(),key=lambda x:-len(x[1])):
    k='MULTI%d'%len(leaf[n]) if len(leaf.get(n,()))>1 else 'LEAF' if leaf.get(n) else 'BIND'
    print(k,len(h),h[0][1],'sizes',','.join(sorted({x[2] for x in h})),n[:105],'|',' '.join(sorted({x[0] for x in h}))[:62])
