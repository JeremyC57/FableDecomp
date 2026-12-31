"""final12B.py : fills the README of C_ONE_12B from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_12B/'; L=S+'/lanes/ED2/'; N=L+'n1/'
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'bo12B.log').read(); assert '--headers' not in B; pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_12B_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3
fin=open(L+'fin_C_ONE_12B.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/12B.in').read()
R={'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'NAMESONLY':str(sum('names only' in l for l in open(K+'MODEL_TESTS.tsv'))),
'MOVES':'%d moves: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\n**The 7b line above says `gained 8`; it links one object per row.** The eight are the strings that become external. Each stands in the object of its own row and again in the object of the atexit row, which includes that same file (OPTION_S.tsv lists the eight pairs). HEAD shows none because the names were static. The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `%s`. The gate itself was not run.'%u}
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert not re.search('@@[A-Z]+@@',t); open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/12B/VARIANTS.txt','WRONG_VARIANTS.txt'),(S+'/keep/ED6/m/names_12B.txt',''),(L+'fin_C_ONE_12B.log','finish.log'),(L+'o3.log','orphan_check.txt'),(S+'/keep/ED6/einit12B/one_at_a_time.txt',''),(S+'/keep/ED6/einit12B/all12_withheld.log',''),(S+'/keep/ED6/tablerep.py',''),*((S+'/keep/ED6/'+x,'') for x in 'expmoves.py ownlink_unit.sh variants.py objneed.py exeref.py oldall.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_12B',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_12B')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
