"""edit.py ROOT : pointer-table rows of mine that RS2 (class header) and RS3 (typed pointer) both edit: three-way merge of the two texts over the snapshot ef54e71a97; fix/ADDR.cpp overrides. Rows changed since the snapshot are named and skipped. rows.txt, groups.txt"""
import csv,os,collections,glob,re,subprocess,sys,tempfile
S=os.environ['S']; K=os.environ['KEEP']; root=sys.argv[1]; csv.field_size_limit(10**9); D0=K+'/CCPY_1/'
mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; done=set(open(K+'/NEVER.txt').read().split())
for f in glob.glob(K+'/*/rows.txt'):
    if '/CCPY_1/' not in f: done|=set(open(f).read().split())
D={l:collections.defaultdict(list) for l in('RS2','RS3','RS4','RS5','RS6')}
for l in D:
    for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l),delimiter='\t',quoting=3):
        m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',(r.get('file_or_row') or '').strip())
        if m: D[l][m[1]].append(r)
F={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
def hunkmerge(base,mine,theirs):
    """the changes base->theirs, each put into `mine` at the one place that has its old lines (one line of context before)"""
    import difflib
    b,m,h=[x.replace('\r','').split('\n') for x in(base,mine,theirs)]
    for op,i1,i2,j1,j2 in reversed([o for o in difflib.SequenceMatcher(None,b,h,False).get_opcodes() if o[0]!='equal']):
        for pre,post in((1,0),(0,1),(0,0),(2,0),(3,0),(1,1)):
            old=b[i1-pre:i2+post]; hit=[k for k in range(len(m)-len(old)+1) if m[k:k+len(old)]==old]
            if old and len(hit)==1: m[hit[0]:hit[0]+len(old)]=b[i1-pre:i1]+h[j1:j2]+b[i2:i2+post]; break
        else: return None,(b[i1:i2])
    return '\n'.join(m),None
out=set(open(D0+'OUT.txt').read().split()) if os.path.exists(D0+'OUT.txt') else set(); R=[]; G=[]
for a in sorted(D['RS5']):
    if a not in mine or a in done or a in out or not any(r['group']=='pointer tables' for r in D['RS5'][a]): continue
    f=F[a]; p3=S+'/research/RS3/rows/'+os.path.basename(f); p2=S+'/research/RS2/rows/%s.cpp'%a; why=''
    x=D0+'fix/%s.cpp'%a
    if os.path.exists(x): t=open(x,'rb').read()
    else:
        if not os.path.exists(p3): why='no RS3 text'
        elif not os.path.exists(p2): why='no RS2 text'
        elif subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',f]).returncode: why='changed'
        if why: G.append('%s\t%s\t%s'%(a,why,' '.join(sorted({l+':'+r['group'] for l in D for r in D[l][a]})))); continue
        r=subprocess.run(['git','merge-file','-p',p2,f,p3],capture_output=True); t=r.stdout
        if r.returncode:
            rd=lambda q:open(q,encoding='utf-8',errors='surrogateescape',newline='').read()
            t2,w=hunkmerge(rd(f),rd(p2),rd(p3))
            if t2 is not None: t=t2.encode('utf-8','surrogateescape'); r.returncode=0
            else: print(a,w)
        if r.returncode: G.append('%s\tconflict %d'%(a,r.returncode)); open(D0+'conf_%s.txt'%a,'wb').write(t) if len(sys.argv)>2 else None; continue
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'wb').write(t); R.append(a)
open(D0+'rows.txt','w').write('\n'.join(R)+'\n'); open(D0+'LEFT.tsv','w').write('\n'.join(G)+'\n'); print(len(R),'rows',len(G),'left')
