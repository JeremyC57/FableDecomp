"""final12A.py : fills the README of C_ONE_12A from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_12A/'; L=S+'/lanes/ED2/'; N=L+'n1/'
wk=K+'_work/' if os.path.isdir(K+'_work') else L+'work_C_ONE_12A/'
E=[l.split('\t') for l in open(wk+'EQUIV.tsv')]; own={x.strip().lower().replace('0x','') for x in open(K+'rows.txt')}|{l.split('\t')[0].lower().replace('0x','') for l in open(K+'OWNERS.tsv')}
d={q[0] for q in E if len(q[0])==8}; kit=set(open(N+'w/12A/rows').read().split()); assert not d-own; extra=sorted(d-kit)
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'bo12A.log').read(); inc=re.search(r'--headers: (\d+) includers of (\d+) headers?, (\d+) differ',B); assert int(inc[3])==len(d); pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_12A_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3
fin=open(L+'fin_C_ONE_12A.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/12A.in').read()
R={'HDR':'Header proof by the builder: %s includers read, the text after preprocessing differs in %d (%s).'%(format(int(inc[1]),','),len(d),' '.join('0x'+a.upper() for a in sorted(d))),'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'NAMESONLY':str(sum('names only' in l for l in open(K+'MODEL_TESTS.tsv'))),
'MOVES':'%d moves: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\nThe 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `%s`.'%u}
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert not re.search('@@[A-Z]+@@',t); open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/12A/tab/COPY_NOHOME.tsv',''),(N+'w/12A/tab/COPY_FULL.tsv',''),(N+'w/12A/VARIANTS.txt','WRONG_VARIANTS.txt'),(L+'fin_C_ONE_12A.log','finish.log'),(L+'o3.log','orphan_check.txt'),*((S+'/keep/ED6/'+x,'') for x in 'copyfull.py curneed.py expmoves.py ownlink_unit.sh variants.py objneed.py oldall.py exeref.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_12A',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_12A')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
