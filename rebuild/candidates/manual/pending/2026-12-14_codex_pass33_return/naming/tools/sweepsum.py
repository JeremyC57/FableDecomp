# sweepsum.py : collect the sweep -> data/sweep_rows.tsv (unit, addr, objcmp, head grade/test, new grade/test, old self, new self) and data/sweep_renames.tsv (addr target kind old new)
import os,glob,re,collections
S=os.environ['S']; rows=[]; ren=[]
for G in sorted(glob.glob(S+'/naming/sweep/c*')):
    if not os.path.exists(G+'/DONE'): continue
    us=dict(l.split('\t')[:2] for l in open(G+'/units.tsv').read().splitlines() if l.strip())
    def grades(w):
        g={}
        for l in open(f'{G}/{w}/grade.log',errors='replace').read().splitlines():
            m=re.match(r'^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s',l)
            if m and m.group(2)!='WARN': g[m.group(1)]=(m.group(2),m.group(3))
        return g
    gh,gn=grades('head'),grades('new')
    oc={l.split('\t')[0]:l.split('\t') for l in open(G+'/OBJCMP.tsv').read().splitlines()[1:]}
    def pairs(w):
        d=collections.defaultdict(lambda: collections.defaultdict(set))
        for l in open(f'{G}/PAIRS_{w}.tsv').read().splitlines()[1:]:
            a,s,t=l.split('\t'); d[a][t].add(s)
        return d
    H,N=pairs('head'),pairs('new')
    for a,u in us.items():
        o=oc.get(a,[a,'NO_CMP','','',''])
        rows.append('\t'.join([u.split('pass33_return/')[1],a,o[1],*gh.get(a,('?','?')),*gn.get(a,('?','?')),o[2],o[3]]))
        if o[1]!='SAME': continue
        if o[2]!=o[3]: ren.append(f'{a}\t{a}\tself\t{o[2]}\t{o[3]}')
        for t in sorted(set(H[a])|set(N[a])):
            if H[a][t]!=N[a][t]: ren.append(f'{a}\t{t}\tcallee\t{" | ".join(sorted(H[a][t]-N[a][t]))}\t{" | ".join(sorted(N[a][t]-H[a][t]))}')
open(S+'/naming/data/sweep_rows.tsv','w').write('unit\taddress\tobjcmp\thead_grade\thead_test\tnew_grade\tnew_test\told_self\tnew_self\n'+'\n'.join(rows)+'\n')
open(S+'/naming/data/sweep_renames.tsv','w').write('row\ttarget\tkind\told\tnew\n'+'\n'.join(ren)+'\n')
c=collections.Counter((r.split('\t')[2],r.split('\t')[5].split('(')[0]) for r in rows); print(len(rows),'rows'); [print(' ',k,v) for k,v in c.most_common()]
print(len(ren),'renames;',len(set(r.split('\t')[1] for r in ren)),'renamed addresses; rows with 0 renames (SAME):',sum(1 for r in rows if r.split('\t')[2]=='SAME')-len(set(r.split('\t')[0] for r in ren)))
