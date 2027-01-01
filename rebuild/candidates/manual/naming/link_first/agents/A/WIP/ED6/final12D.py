"""final12D.py : fills the README of C_ONE_12D from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_12D/'; L=S+'/lanes/ED2/'; N=L+'n1/'
wk=K+'_work/' if os.path.isdir(K+'_work') else L+'work_C_ONE_12D/'
E=[l.split('\t') for l in open(wk+'EQUIV.tsv')]; own={x.strip().lower().replace('0x','') for x in open(K+'rows.txt')}|{l.split('\t')[0].lower().replace('0x','') for l in open(K+'OWNERS.tsv')}
d={q[0] for q in E if len(q[0])==8}; kit=set(open(N+'w/12D/rows').read().split());  O2=[q[0].lower() for q in (l.rstrip('\n').split('\t') for l in open(K+'OWNERS.tsv')) if len(q[0])==8]; joined=sorted(set(O2)-kit); extra=sorted(d-kit)
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'bo12D.log').read(); inc=re.search(r'--headers: (\d+) includers of (\d+) headers?, (\d+) differ',B);  pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_12D_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3
assert 'gained 0' in open(L+'fin_C_ONE_12D.log').read(); fin=open(L+'fin_C_ONE_12D.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; sl=open(K+'logs/strict_leaf.log').read(); assert 'TREE DIFFERS' not in sl; sl=sl.strip().splitlines()[-1]; assert sl.startswith('strict leaf + headers: 76 / 76'); f1=[l for l in lines if l.startswith('strict leaf')][0]; lines=[l for l in lines if not l.startswith('strict leaf')]; hh=len(open(K+'HDR_AS_HEAD.txt').read().split()); u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/12D.in').read()
vt=open(N+'w/12D/VARIANTS.txt').read().splitlines(); assert all(' FAIL ' in l for l in vt) and len({l[:8] for l in vt})==23
leq=open(L+'hd12D/LEAFEQ_008fc430.txt').read().strip().splitlines(); assert leq[-1].startswith('LEAFEQ PASS') and sum(l.startswith('LEAFEQ_DATA_ADDEND') for l in leq)==9
mt=[l for l in open(K+'MODEL_TESTS.tsv') if l[:1]=='0']; assert len(mt)==50
nad=sum(v for k,v in M.items() if k!='-')
OWN='\n\nThe gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `%s`. The 7b line of finish.log links one object per row. The gate itself was not run.'
SL='\n\nStrict step (logs/strict_leaf.log): `%s`. This is a second run. The first, inside finish.sh (logs/finish.log), said `%s`: the tree held HEAD\'s test of 0x009A0B30 instead of the kit\'s, which does not compile against the new name. The second run had the kit\'s files in the tree, each compared with the stage. %d of the 76 rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.'%(sl,f1,hh)
R={'HDR':'the builder read %s includers; the text after preprocessing differs in %d rows, all of them in the kit and proven, and in 0x008FC430 (staged by hand).'%(format(int(inc[1]),','),len(d)),'JOINED':' '.join('0x'+a.upper() for a in joined if a!='008fc430'),'KEEP':str(len(mt)),'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'NADR':str(nad),'VAR':'%d variants'%len(vt),
'LEQ':'`%s`, nine references compared with their addends (logs/LEAFEQ_008fc430.txt).'%leq[-1],
'MOVES':'%d lines: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common() if k!='-')+'; 3 addresses (0x013893B8, 0x013893C4, 0x013893D0) leave the record, because nothing binds them any more. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```'+SL+OWN%u}
nsl=[l.replace(S,'$S') for l in open(K+'logs/newself_scan.log').read().splitlines() if re.match('strong-definition|selection-change|new-self check',l)]; assert len(nsl)==3 and ', 0 clashes' in nsl[0]
R['LINES']+='\n\n6b, read with the texts of this kit in the tree (logs/newself_scan.log):\n\n```\n'+'\n'.join(nsl)+'\n```'
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert not re.search('@@[A-Z]+@@',t); open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/12D/tab/COPY_NOHOME.tsv',''),(N+'w/12D/tab/COPY_FULL.tsv',''),(N+'w/12D/VARIANTS.txt','WRONG_VARIANTS.txt'),(L+'hd12D/deep.log','HEADERS_DEEP.txt'),(L+'hd12D/LEAFEQ_008fc430.txt',''),(L+'stalebind_12D.txt','stalebind.txt'),(L+'cmp3_12D.txt','cmp3.txt'),(L+'forms_12D.txt',''),(L+'callsite_12D.txt','callsite.txt'),(S+'/keep/ED6/m/004a93c0/emu_equal.py',''),(S+'/keep/ED6/m/004a93c0/emu.log','emu_equal.txt'),(L+'fin_C_ONE_12D.log','finish.log'),(L+'o3.log','orphan_check.txt'),(L+'unwindself_12D.txt','unwindself.txt'),*((S+'/keep/ED6/'+x,'') for x in 'forms.py cmp3.py callsite.py own12D.sh left12D.py tab12D.py stagetest.py stalebind.py desc3.py unwindself.py copyfull.py expmoves.py ownlink_unit.sh variants.py objneed.py oldall.py exeref.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_12D',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_12D')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
