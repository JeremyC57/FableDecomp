"""ownkit.py FOLDER ROOT : rows of RS6 G008-G012 in FOLDER/list.txt (ADDR lines): RS6 patch, then own.flat (the body goes into the rightly named member itself); CTC factories by allocrow; FOLDER/fix/ADDR.cpp overrides; header hunks from RS6 H000. ROOT '.' = worktree"""
import csv,os,re,subprocess,sys,collections,tempfile,shutil
K=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[K,K+'/RS6']
import rs6; from own import flat; from allocrow import alloc
S=os.environ['S']; D,root=K+'/'+sys.argv[1]+'/',sys.argv[2]; csv.field_size_limit(10**9)
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(p,t): os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
P={}; N={}; HANDL=collections.defaultdict(list)
for g in ('G008','G009','G010','G011','G012'):
    for f,x in rs6.parts(rs6.R+'groups/%s/rows.patch'%g).items():
        a=rs6.adr(f)
        if a: P[a]=(f,x)
    for r in csv.DictReader(open(rs6.R+'groups/%s/HAND.tsv'%g),delimiter='\t',quoting=3):
        if r['owner']==r['target']: N[r['owner']]=r['new']
rows=[l.split()[0] for l in open(D+'list.txt') if l.strip() and l[0]!='#']
H=rs6.hunks(); HM=collections.defaultdict(list); [HM[m].append((f,h)) for f,ms,h in H for m in ms]; done=set(); nh=0
for a in rows:
    f,x=P[a]; head=rd(f); fx=D+'fix/%s.cpp'%a
    if os.path.exists(fx): t=rd(fx)
    elif re.match(r'\?Alloc@.*CTCBase@@AAVCThing',N[a]):
        m=re.match(r'\?Alloc@(\w+)@(?:(\w+)@)?@SI',N[a]); t,sym=alloc(head,m[1],m[2] or '',ref=bool(re.search(r'%s\(CThing& '%m[1],head))); assert sym==N[a],(sym,N[a]); t=t.rstrip('\n')+'\n'
    else:
        tmp=tempfile.mkdtemp(dir=S+'/lanes/ED1'); wr(tmp+'/'+f,head)
        r=subprocess.run(['patch','-p1','-s','--no-backup-if-mismatch'],cwd=tmp,input=x.encode('utf-8','surrogateescape'),capture_output=True)
        if r.returncode: print('PATCH',a,r.stdout[:80]); shutil.rmtree(tmp); continue
        t,n=flat(rd(tmp+'/'+f)); shutil.rmtree(tmp)
        t=re.sub(r'(?m)^// Leaf:[^\n]*\n','',t,count=1); t='// Leaf: %s\n'%N[a]+t
    wr(root+'/'+f,t)
    for m in sorted(rs6.need('\n'.join('+'+l for l in t.split('\n')),HM)):
        for h,u in HM[m]:
            if (h,u) in done or re.search(r'#ifdef %s\b'%m,subprocess.run(['git','show','HEAD:'+h],capture_output=True,text=True,errors='replace').stdout): continue
            done.add((h,u)); nh+=1
            if not os.path.exists(root+'/'+h): wr(root+'/'+h,rd(h))
            e=rs6.apply(root,'--- a/%s\n+++ b/%s\n'%(h,h)+u)
            if e:
                q=subprocess.run(['patch','-p1','-s','-F3','--no-backup-if-mismatch','-r','-'],cwd=root,input=('--- a/%s\n+++ b/%s\n'%(h,h)+u).encode('utf-8','surrogateescape'),capture_output=True)
                if q.returncode: print('HEADER',h,m,e,q.stdout[:100])
if os.path.exists(D+'extra.py'):
    sys.path.insert(0,D); from extra import extra; extra(root,rd,wr)
if root=='.': open(D+'rows.txt','w').write('\n'.join(rows)+'\n')
print(len(rows),'rows',nh,'header hunks')
