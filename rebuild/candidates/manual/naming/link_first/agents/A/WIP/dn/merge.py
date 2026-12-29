import sys,csv,collections,os
S=os.environ['S']; V=collections.defaultdict(collections.Counter); info={}; F=collections.defaultdict(set); name={}; val={}
for i in range(3):
    for r in csv.DictReader(open(f'{S}/oc/dn/ego.{i}.tsv'),delimiter='\t'):
        a=r['address']; k=r['debug_address']; V[a][k]+=int(r['weight']); info[a]=(r['ours'],r['kind']); name[k]=r['pdb']; val[a,k]=r['value']; F[a,k]|=set(r['functions'].split())
rows={r['address']:r for r in csv.DictReader(open(S+'/prog_now/NAMES.tsv'),delimiter='\t')}
bysym=collections.defaultdict(set)
for a,r in rows.items(): bysym[r['symbol']].add(a)
back=collections.defaultdict(set)
for a in V: back[V[a].most_common(1)[0][0]].add(a)
good=[];weak=[]
for a in sorted(V):
    o,kind=info[a]
    if kind!='want': continue
    c=V[a].most_common(2); k,w=c[0]; n=name[k]; s=c[1][1] if len(c)>1 else 0
    if n.startswith(('__real@','??_C@','__imp','__xmm')) : continue
    e=dict(a=a,o=o,n=n,w=w,s=s,f=len(F[a,k]),fn=' '.join(sorted(F[a,k])[:4]),oth=' '.join(sorted(bysym.get(n.split('|')[0],set())-{a})),v=val[a,k],shared=' '.join(sorted(back[k]-{a})))
    (good if w>=6 and s*4<=w and not e['shared'] and not e['oth'] else weak).append(e)
same=[e for e in good if e['o'] in e['n'].split('|')]
print('clear',len(good),'(name already the PDB one:',len(same),') weak',len(weak))
with open(S+'/oc/dn/CLEAR.tsv','w') as g:
    g.write('address\tours\tpdb_name\tweight\tsecond\tvalue\tfunctions\n')
    for e in good:
        if e in same: continue
        g.write('\t'.join(str(e[x]) for x in('a','o','n','w','s','v','fn'))+'\n')
with open(S+'/oc/dn/WEAK.tsv','w') as g:
    g.write('address\tours\tpdb_name\tweight\tsecond\tvalue\tfunctions\tname_stands_at\tdebug_variable_also_matched_by\n')
    for e in weak: g.write('\t'.join(str(e[x]) for x in('a','o','n','w','s','v','fn','oth','shared'))+'\n')

import collections as c
print('values, clear:',dict(c.Counter(e['v'] for e in good)))
for e in good:
    if e['v'] in('OTHER','bss/init','pointer','byte same'): print(e['a'],e['o'][:60],'->',e['n'][:80],e['w'],e['v'])
