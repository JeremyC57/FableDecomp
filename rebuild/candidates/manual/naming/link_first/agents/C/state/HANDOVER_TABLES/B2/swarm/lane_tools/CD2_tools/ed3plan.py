# ed3plan.py: for each row of ROWS_TABLES_B.tsv: RS2 edit groups that touch it, whether its draft source sees a header that RS2 adds or changes, its proof line, landed changes since. Output $L/uc/ed3.tsv and counts
import os,re,collections,glob
L=os.environ['L'];RS=os.environ['RS'];os.chdir(os.environ['W'])
rows=[l.split('\t') for l in open(RS+'/editors/ROWS_TABLES_B.tsv').read().splitlines()[1:]]
g=collections.defaultdict(set); hd=set(os.listdir(RS+'/RS2/headers')); cl=collections.Counter()
for l in open(RS+'/RS2/EDITS.tsv').read().splitlines()[1:]:
    c=l.split('\t')
    for a in re.findall(r'_([0-9a-f]{8})\.cpp|^([0-9a-f]{8})$',c[2]): a=a[0] or a[1]; g[a].add(c[0]+'/'+c[1]); cl[a]+=int(c[7]) if len(c)>7 and c[7].isdigit() else 0
P={l.split('\t')[0]:l.split('\t') for l in open(RS+'/RS2/PROVEN.tsv').read().splitlines()[1:]}
ent={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
inc={}
def sees(p,seen):
    if p in seen or not os.path.exists(p): return
    seen.add(p)
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"',open(p,errors='replace').read(),re.M):
        q='rebuild/include/'+m[1]
        if os.path.exists(q): sees(q,seen)
        elif m[1].startswith('engine/') and m[1][7:] in hd: seen.add(q)
o=open(L+'/uc/ed3.tsv','w'); C=collections.Counter(); fam=collections.Counter()
for r in rows:
    a=r[0]; d=RS+'/RS2/rows/%s.cpp'%a; s=set()
    if os.path.exists(d): sees(d,s)
    h=sorted(os.path.basename(x) for x in s if os.path.basename(x) in hd); base=[x.rstrip('\n') for x in [(P.get(a) or ['','','','','',''])[-1]]]
    gs=','.join(sorted(g[a])); k=('header' if h else 'nohdr','draft' if os.path.exists(d) else 'nodraft',r[2]); C[k]+=1; fam[(k[0],re.sub(r'/\w+','',gs))]+=1
    o.write('\t'.join([a,r[2],gs,str(cl[a]),base[0],','.join(h),ent.get(a,'?')])+'\n')
for k,v in C.most_common(): print(v,k)
print()
for k,v in fam.most_common(60): print(v,k)
