import os,re,csv,collections,subprocess
S=os.environ['S']; C=S+'/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C/state'
have=collections.defaultdict(set); trees=[]
pat=re.compile(r'(?<![0-9a-f])(00[0-9a-f]{6})\.cpp$')
for top in (S+'/lanes',S+'/codex_review/kits',C):
    for dp,dn,fn in os.walk(top):
        if '.git' in dn+fn or os.path.isdir(dp+'/rebuild/src/compiled/00/40') and len(os.listdir(dp+'/rebuild/src/compiled/00/40'))>150: trees.append(dp); dn[:]=[]; continue
        for f in fn:
            m=pat.search(f)
            if m: have[m.group(1)].add(dp.replace(S+'/','')[:70])
print('trees skipped',len(trees)); 
head={}
for l in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=S+'/wt_coord').stdout.split('\n'):
    m=pat.search(l)
    if m: head[m.group(1)]=l
since=int(os.path.getmtime(S+'/research/sweep/GROUPS2.tsv'))
ch=set()
for l in subprocess.run(['git','log','--since=@%d'%since,'--name-only','--format=','--','rebuild/src/compiled'],capture_output=True,text=True,cwd=S+'/wt_coord').stdout.split('\n'):
    m=pat.search(l)
    if m: ch.add(m.group(1))
rows=list(csv.DictReader(open(S+'/research/sweep/GROUPS2.tsv'),delimiter='\t'))
t=collections.defaultdict(set); d=collections.defaultdict(set); x=collections.defaultdict(set); out=[]
for r in rows:
    k=(r['builder'],r['group'])
    for a in filter(None,r['wrong_rows'].split(',')):
        t[k].add(a)
        if a in ch: d[k].add(a)
        elif a not in have: x[k].add(a); out.append((*k,r['table'],r['name'],a))
open(S+'/research/NOKIT.tsv','w').write('\n'.join('\t'.join(o) for o in out)+'\n')
for k in t: print(k,'rows',len(t[k]),'changed since',len(d[k]),'no draft',len(x[k]),' '.join(sorted(x[k])[:6]))
print('all: rows',len(set().union(*t.values())),'changed',len(set().union(*d.values())),'no draft',len(set().union(*x.values())),'drafts',len(have))
