# uniqtext.py DIR...: source texts (.cpp .h .tsv .py .sh .md .patch .rows .lst) inside DIR whose content is in no file of in/, the kits, ht, tools, tt/*/handsrc|hand|out, nv/keep*, readmes
import os,sys,hashlib,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB3'; X=('.cpp','.h','.py','.sh','.md','.patch','.rows','.lst')
blob=lambda b: hashlib.sha1(b'blob %d\0'%len(b)+b).hexdigest()
K=set(subprocess.run(['git','-C',S+'/wt_cb3_t','rev-list','--objects','-n','60','origin/FullDecomp-C'],capture_output=True,text=True).stdout.split())
K|={l.split()[2] for l in subprocess.run(['git','-C',S+'/wt_cb3_t','ls-tree','-r','origin/FullDecomp-C'],capture_output=True,text=True).stdout.splitlines()}
def files(d):
    for p,ds,fs in os.walk(d):
        for f in fs:
            q=os.path.join(p,f)
            if f.endswith(X) and not os.path.islink(q): yield q
A=[os.path.abspath(d) for d in sys.argv[1:]]; ins=lambda q: any(q.startswith(a+'/') for a in A)
for d in [L+'/in',S+'/codex_review/kits',L+'/tools',L+'/r2s',L+'/nv',L+'/tt',L+'/ht/rebuild/include']:
    for q in files(d):
        if not ins(q): K.add(blob(open(q,'rb').read()))
for a in A:
    u=[(q,blob(open(q,'rb').read())) for q in files(a)]; u=[(q,b) for q,b in u if b not in K]
    print(len(u),'unique texts in',a); [print('   ',os.path.getsize(q),q[len(L)+1:]) for q,b in u[:12]]
