"""newself.py STAGE : early 6b. For every own name of the stage's rows that HEAD's self_symbols.tsv does not have at that address: landed rows outside the stage that define it (from $S/orphan_cache, only the entry of the newest file), and the kit's own objects"""
import sys,os,re,collections
sys.path.insert(0,os.environ['S']+'/keep/ED6'); import fcmp
S=os.environ['S']; W=os.environ['W']; st=sys.argv[1]; R=open('w/%s/rows'%st).read().split()
SS={l.split('\t')[0].lower():l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
own={}
for a in R:
    p=__import__('glob').glob('w/%s/rebuild/src/compiled/*/*/*_%s.cpp'%(st,a))
    m=re.search(r'^// Leaf: (\S+)',open(p[0],encoding='latin1').read(),re.M) if p else None
    if m and SS.get(a)!=m[1]: own[m[1]]=a
D=collections.defaultdict(set)
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]
    for l in open(e.path,encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[0]=='D' and q[1] in own and a not in R: D[q[1]].add(a)
print(len(own),'new own names'); 
for s,a in sorted(own.items(),key=lambda x:x[1]):
    if D[s]: print(a,s[:80],sorted(D[s]))
