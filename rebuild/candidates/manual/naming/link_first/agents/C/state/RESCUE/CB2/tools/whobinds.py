"""whobinds.py ADDR NAME : every landed row (present text at wt_cb2_h's HEAD) whose census file binds ADDR (8 hex) by another name than NAME; rows without a census file are counted"""
import sys,os,subprocess,hashlib
S='/tmp/claude-0/s/912842151751/scratchpad/'; H=S+'wt_cb2_h'; A,N=sys.argv[1:3]
ls=[l for l in subprocess.run(['git','ls-tree','-r','--name-only','HEAD','rebuild/src/compiled'],cwd=H,capture_output=True,text=True).stdout.split('\n') if l.endswith('.cpp')]
D=[S+'census/cache/',S+'lanes/CB2/cens/census/cache/']; no=[]; ok=0; bad=[]
p=subprocess.Popen(['git','cat-file','--batch'],cwd=H,stdin=subprocess.PIPE,stdout=subprocess.PIPE)
for f in ls:
    p.stdin.write(('HEAD:'+f+'\n').encode()); p.stdin.flush(); n=int(p.stdout.readline().split()[2]); t=p.stdout.read(n); p.stdout.read(1); a=f[-12:-4]; h=hashlib.sha1(t).hexdigest()
    c=[d+'%s.%s.tsv'%(a,h) for d in D if os.path.exists(d+'%s.%s.tsv'%(a,h))]
    if not c: no.append(a); continue
    for l in open(c[0],errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1]==A:
            if q[0]==N: ok+=1
            else: bad.append((a,q[0]))
for b in sorted(set(bad)): print('OTHER',*b)
print('WHOBINDS',A,'rows',len(ls),'right name',ok,'other',len(set(bad)),'without census',len(no)); open(S+'lanes/CB2/tmp/nocens.txt','w').write('\n'.join(no)+'\n')
