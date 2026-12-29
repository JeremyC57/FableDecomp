import csv,collections,os,re
S=os.environ['S']; V=collections.defaultdict(collections.Counter); info={}; F=collections.defaultdict(set); name={}
for i in range(3):
    for r in csv.DictReader(open(f'{S}/oc/dn/call.{i}.tsv'),delimiter='\t'):
        a,k=r['address'],r['debug_address']; V[a][k]+=int(r['weight']); info[a]=(r['ours'],r['status']); name[k]=r['pdb'].split('|'); F[a,k]|=set(r['functions'].split())
rows={r['address']:r for r in csv.DictReader(open(S+'/prog_now/NAMES.tsv'),delimiter='\t')}
by=collections.defaultdict(set)
for a,r in rows.items(): by[r['symbol']].add(a)
def plain(s): return '?$' not in s and not s.startswith(('??_','??1','??3','??2')) and s.startswith('?')
def core(s): return re.sub(r'@@.*','',s)
A=[];B=[]
for a in sorted(V):
    o,st=info[a]; c=V[a].most_common(2); k,w=c[0]; s=c[1][1] if len(c)>1 else 0; n=name[k]
    if o in n or not any(plain(x) for x in n): continue
    if any(core(x)==core(o) for x in n): continue
    if s*3>w: continue
    e=(a,st,o,'|'.join(n)[:200],w,s,len(F[a,k]),' '.join(sorted(F[a,k])[:4]),' '.join(sorted(set().union(*[by.get(x,set()) for x in n])-{a})))
    if st.startswith('agree_pdb'):
        if plain(o): A.append(e)
    else: B.append(e)
for n,l in (('SUSPECT_PROVEN',A),('UNPROVEN',B)):
    with open(f'{S}/oc/dn/{n}.tsv','w') as g:
        g.write('address\tstatus\tours\tpdb_name_called_there\tweight\tsecond\tcallers\tcaller_list\tthat_name_stands_at\n')
        for e in sorted(l,key=lambda e:-e[4]): g.write('\t'.join(map(str,e))+'\n')
    print(n,len(l),collections.Counter(e[1] for e in l).most_common(8),'pdb name free:',sum(1 for e in l if not e[8]))
