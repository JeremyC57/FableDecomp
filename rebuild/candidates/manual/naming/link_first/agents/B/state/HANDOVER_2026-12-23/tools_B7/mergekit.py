# mergekit.py DST SRC : puts the prepared (not built) kit SRC into DST: rows, objects, HAND, header patches, table, PK_DEBT / VT_GONE / flags lines. The README stays by hand.
import sys,os,shutil,glob,re
B='LANEROOT/p9_b7/'; D,S=B+sys.argv[1]+'/',B+sys.argv[2]+'/'
A=open(D+'A.txt').read().split(); N=open(S+'A.txt').read().split(); assert not set(A)&set(N),set(A)&set(N)
bk=D+'before_merge_'+sys.argv[2]; os.makedirs(bk)
for f in ('A.txt','HAND.tsv','KIT.tsv','headers.patch','table.py','PK_DEBT.tsv','VT_GONE.tsv','flags.tsv','README.md','fix.py'):
    if os.path.exists(D+f): shutil.copy(D+f,bk+'/'+f)
for a in N:
    for d,x in (('p',''),('p','_test'),('hd','')):
        for f in glob.glob(S+'%s/*%s%s.cpp'%(d,a,x)): os.makedirs(D+d,exist_ok=True); shutil.copy(f,D+d+'/'+os.path.basename(f))
    for d in ('no','hh'): shutil.copy(S+d+'/%s.obj'%a,D+d+'/%s.obj'%a)
    if os.path.isdir(S+'g/'+a): shutil.copytree(S+'g/'+a,D+'g/'+a,dirs_exist_ok=True)
open(D+'A.txt','w').write(' '.join(A+N)+'\n')
rd=lambda p:[l for l in open(p).read().split('\n') if l] if os.path.exists(p) else []
def cat(f):
    a,b=rd(D+f),rd(S+f)
    if b: open(D+f,'w').write('\n'.join(a+b[1:] if a else b)+'\n'); print(f,len(a),'+',len(b))
for f in ('HAND.tsv','PK_DEBT.tsv','VT_GONE.tsv'): cat(f)
a,b=rd(D+'flags.tsv'),rd(S+'flags.tsv')
if b: open(D+'flags.tsv','w').write('\n'.join(a+b)+'\n')
h=[open(x+'headers.patch').read() for x in (D,S) if os.path.exists(x+'headers.patch')]
if h:
    F=re.findall(r'(?m)^\+\+\+ (\S+)',''.join(h)); assert len(F)==len(set(F)),'one header in both'; open(D+'headers.patch','w').write(''.join(x if x.endswith('\n') else x+'\n' for x in h)); print('headers',F)
t1=open(D+'table.py').read().rstrip('\n'); t2=open(S+'table.py').read().rstrip('\n')
open(D+'table.py','w').write(t1+'\n_T1,_W1=T,WHY\n'+t2+'\nT=_T1+T; WHY={**_W1,**WHY}\n'); g={}; exec(open(D+'table.py').read(),g); print('table',len(g['T']),'WHY',len(g['WHY'])); assert len({x[0] for x in g['T']})==len(g['T'])
print('rows',len(A),'+',len(N))
