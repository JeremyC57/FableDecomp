"""r2in.py N...: R2_PLAIN_N -> in/C_R2PLAIN_N/{rows.txt,src/}: HEAD text (origin/FullDecomp-C) + reader's patch per file; leaves out rows of CB2's R4 kits, rows not READY, rows another in/ kit of mine holds; report in in/C_R2PLAIN_N/in.log"""
import sys,os,re,subprocess,glob,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; G=S+'/wt_cb4_t'; R=S+'/r2/R2'
sh=lambda *a,**k:subprocess.run(a,cwd=k.pop('cwd',G),capture_output=True,**k)
F={os.path.basename(f)[-12:-4]:f for f in sh('git','ls-tree','-r','--name-only','origin/FullDecomp-C','rebuild/src/compiled').stdout.decode().split()}
cb2={}
for l in open(S+'/r2/R4/PLAN.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[-1] in('R4_NAMES_01','R4_NAMES_02'): cb2[q[0]]=q[-1]
mine={}
for f in glob.glob(L+'/in/C_*/rows.txt'):
    for a in open(f).read().split(): mine.setdefault(a,set()).add(f.split('/')[-2])
P={}
for l in open(R+'/PLAN.tsv'):
    q=l.rstrip('\n').split('\t'); P.setdefault(q[0],[]).append(q)
for n in sys.argv[1:]:
    K='C_R2PLAIN_'+n; I=f'{L}/in/{K}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src'); T=f'{L}/r/{K}.t'; shutil.rmtree(T,ignore_errors=True); os.makedirs(T); log=open(I+'/in.log','w'); rows=[]; from collections import Counter; C=Counter()
    txt=open(f'{R}/patches/R2_PLAIN_{n}.patch',encoding='utf-8',errors='surrogateescape').read()
    for part in re.split(r'(?m)^(?=diff --git |--- a/(?!.*\n\+\+\+.*\n@@.*\n--- a/))',txt):
        m=re.search(r'^--- a/(\S+)',part,re.M)
        if not m: continue
        f=m[1]; a=f[-12:-4]
        def out(w): C[w.split(':')[0]]+=1; log.write(f'{a}\t{w}\n')
        if not f.startswith('rebuild/src/compiled'): out('not a source: '+f); continue
        if a in cb2: out('CB2: '+cb2[a]); continue
        o=mine.get(a,set())-{K}
        if o: out('other kit of mine: '+' '.join(o)); continue
        st={q[1] for q in P.get(a,[])}
        if st and not st&{'READY','DONE'}: out('state: '+' '.join(st)); 
        h=F.get(a)
        if not h: out('no file at HEAD'); continue
        os.makedirs(os.path.dirname(T+'/'+f),exist_ok=True); open(T+'/'+f,'wb').write(sh('git','show','origin/FullDecomp-C:'+h).stdout)
        r=sh('git','apply','-',cwd=T,input=part.encode('utf-8','surrogateescape'),env=dict(os.environ,GIT_CEILING_DIRECTORIES=L+'/r'))
        if r.returncode: out('patch does not apply: '+r.stderr.decode()[:150].replace('\n',' ')); continue
        shutil.copy(T+'/'+f,f'{I}/src/{a}.cpp'); rows.append(a)
    open(I+'/rows.txt','w').write('\n'.join(rows)+'\n'); shutil.rmtree(T); print(K,'rows',len(rows),dict(C))
