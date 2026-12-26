"""nocachehits.py KIT NOCACHE.out TREE: landed rows without a census cache entry whose source holds `Class::Function` of an old name of k/KIT/HAND.tsv (the builder's text census). Without the entry the builder keeps the old table line
("residual text hit with no census proof"). NOCACHE.out: nocache.py over all landed rows. Prints the rows; fill them with research/run_cen.sh before the build."""
import os,re,subprocess,sys
L=os.environ['L']; K,N,T=sys.argv[1:]; no=set(re.findall(r'\b[0-9a-f]{8}\b',open(N).read()))
old=sorted({l.split('\t')[1] for l in open(L+'/k/%s/HAND.tsv'%K) if l.count('\t')>2 and l.split('\t')[1][:1]=='?' and l.split('\t')[1]!=l.split('\t')[2]})
u=subprocess.run(['llvm-undname'],input='\n'.join(old),capture_output=True,text=True).stdout.split('\n'); pat=set()
for l in u:
    if '::' not in l.split('(')[0] and l[:1]!='?':
        m=re.search(r'(\w{8,})\s*\(',l)   # a free function
        if m: pat.add(m[1])
    if '::' not in l or l[:1]=='?': continue
    l=re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','',l)))
    m=re.search(r'(\w+::~?\w+)\s*(?:\(|$)',l)
    if m: pat.add(m[1])
    for x in re.findall(r"(\w+)::`(?:scalar|vector) deleting dtor'",l): pat.add(x+'::')
open(L+'/pm/nch_pat','w').write('\n'.join(sorted(pat))+'\n'); hit={}
r=subprocess.run(['grep','-rFoHf',L+'/pm/nch_pat',T+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n')
for l in r:
    m=re.search(r'_([0-9a-f]{8})\.cpp:(.*)$',l)
    if m and m[1] in no: hit.setdefault(m[1],set()).add(m[2])
print(K,'old names',len(old),'patterns',len(pat),'rows without an entry that hold one',len(hit)); print('\n'.join(sorted(hit)))
