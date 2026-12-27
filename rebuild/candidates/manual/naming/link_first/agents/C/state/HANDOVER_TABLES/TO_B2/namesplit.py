import os,re,subprocess,collections
S=os.environ['S'];R=S+'/wt_coord/'
D=[l.rstrip('\n').split('\t') for l in open(S+'/tmp1/diffnames.tsv')]
desc={l.split('\t')[0].lower():l.rstrip('\n').split('\t')[1:3] for l in open(R+'rebuild/oracles/descriptive_names.tsv',errors='replace')}
made=re.compile(r'_[0-9a-f]{8}|_0x|Unproven|Retail|Model|Methods|CClass_|vfunc_|Virtual\d',re.I)
by=collections.defaultdict(list)
for a,k,h,c,w in D:
    if h.startswith(('??_G','??_E')) and c.startswith(('??_G','??_E')): continue
    by[a].append((k,h,c,w))
A=[];B=[];C=[];X=[]
for a,L in sorted(by.items()):
    ks={x[0] for x in L}
    t=(a,L[0][1],' | '.join(x[2]+' <'+x[3]+'>' for x in L),'made-up' if made.search(L[0][1]) else '', 'descriptive' if a in desc else '')
    if 'home_no/caller_pdb' in ks: A.append(t)
    elif any(x.startswith('home_pdb') for x in ks):
        (B if 'home_pdb/caller_no' in ks else C).append(t)
    else: X.append(t)
for n,l in (('HOME_WRONG',A),('CALLER_WRONG',B),('BOTH_PDB',C),('NEITHER',X)):
    print(n,len(l),'home made-up',sum(1 for t in l if t[3]),'descriptive',sum(1 for t in l if t[4]))
    open(S+'/tmp1/names_'+n+'.tsv','w').write('address\thome_name\tcaller_names <rows>\tmade_up\tdescriptive\n'+''.join('\t'.join(t)+'\n' for t in l))
