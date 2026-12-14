# groups.py <first group number> : closed groups from the mega set (connected components of "row renames address"), ordered by
# addresses reaching agree_pdb per row; components >= 20 rows stand alone, smaller ones are packed to about 40 rows. -> data/groups.tsv
import os,sys,collections
S=os.environ['S']; D=S+'/naming/data/'; M=S+'/naming/'+(sys.argv[2] if len(sys.argv)>2 else 'mega'); first=int(sys.argv[1])
units=dict(l.split('\t') for l in open(M+'/units.tsv').read().splitlines())
ren=[l.split('\t') for l in open(M+'/RENAMES.tsv').read().splitlines()[1:]]
par={}
def f(x):
    while par.setdefault(x,x)!=x: par[x]=par[par[x]]; x=par[x]
    return x
for r in ren: par[f('r'+r[0])]=f('t'+r[1])
comp=collections.defaultdict(list)
for a in units: comp[f('r'+a)].append(a)
mv={l.split('\t')[0]:l.split('\t') for l in open(M+'/EXPECTED_MOVES.tsv').read().splitlines()[1:]}
tcomp={r[1]:f('r'+r[0]) for r in ren}
score=collections.Counter()
for t,m in mv.items():
    if t in tcomp and m[2]=='agree_pdb': score[tcomp[t]]+=1
cs=sorted(comp.items(),key=lambda kv:(-score[kv[0]]/len(kv[1]),-len(kv[1]),min(kv[1])))
groups=[]; cur=[]; sc=0
for k,rows in cs:
    if len(rows)>=20: groups.append((sorted(rows),score[k])); continue
    cur+=rows; sc+=score[k]
    if len(cur)>=40: groups.append((sorted(cur),sc)); cur=[]; sc=0
if cur: groups.append((sorted(cur),sc))
groups.sort(key=lambda g:-g[1]/len(g[0]))
open(D+'groups.tsv','w').write(''.join(f'g{i:02d}\t{len(r)}\t{s}\t-\t{",".join(r)}\n' for i,(r,s) in enumerate(groups,first)))
print(len(groups),'groups; sizes',[len(g[0]) for g in groups],'agree_pdb',[g[1] for g in groups])
