"""final06C.py : fills the README of C_ONE_06C from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_06C/'; L=S+'/lanes/ED2/'; N=L+'n1/'
wk=K+'_work/' if os.path.isdir(K+'_work') else L+'work_C_ONE_06C/'
E=[l.split('\t') for l in open(wk+'EQUIV.tsv')]; own={x.strip().lower().replace('0x','') for x in open(K+'rows.txt')}|{l.split('\t')[0].lower().replace('0x','') for l in open(K+'OWNERS.tsv')}
d={q[0] for q in E if len(q[0])==8}; kit=set(open(N+'w/06C/rows').read().split()); assert not d-own; extra=sorted(d-kit)
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'build_C_ONE_06C.log').read(); inc=re.search(r'--headers: (\d+) includers of \d+ headers, (\d+) differ',B); assert int(inc[2])==len(d); pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_06C_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3
fin=open(L+'fin_C_ONE_06C.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/06C.in').read()
DEEP='**Deeper than the builder\'s three include levels:** 38,805 rows reach a changed header at any depth by my count, 36,516 within three levels (logs/hdrdeep.py). The builder\'s own equiv_check.py over the 2,289 others: 0 differ (logs/HDR_DEEP_ROWS.txt). Control: with a marker line at the end of each changed header the same run reports 26 of them, exactly the 26 that open a changed header; the other 2,263 open none (logs/hdrreach.py).'
R={'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'NAMESONLY':str(sum('names only' in l for l in open(K+'MODEL_TESTS.tsv'))),'DEEP':DEEP,
'HDR':'%s includers read (headers reached over up to three including headers); the text after preprocessing differs in %d, and all %d are among the %s proven rows. %s'%(format(int(inc[1]),','),len(d),len(d),pr,('%d of them are proven only because of that: %s.'%(len(extra),' '.join('0x'+a.upper() for a in extra)) if extra else 'None is proven only because of that.')),
'MOVES':'%d moves: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\nThe 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `%s`.'%u}
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert '@@' not in t; open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/06C/tab/COPY_NOHOME.tsv',''),(N+'w/06C/tab/COPY_FULL.tsv',''),(S+'/keep/ED6/variants_06C.txt','WRONG_VARIANTS.txt'),(S+'/keep/ED6/m/localmodel_006d41f0.log',''),(S+'/keep/ED6/m/ends_00461f7c.log',''),(L+'fin_C_ONE_06C.log','finish.log'),(L+'o3.log','orphan_check.txt'),(L+'hd06C/missed.txt','HDR_DEEP_ROWS.txt'),(S+'/keep/ED6/align_leaf_06C.txt',''),(S+'/keep/ED6/selcmp_06C.txt','selcmp.txt'),(S+'/keep/ED6/m/00d408b0/emu_conscious.py',''),(S+'/keep/ED6/m/00d408b0/emu_conscious.log',''),(S+'/keep/ED6/m/ends_06A_rows.log',''),(S+'/keep/ED6/m/controls.py',''),(S+'/keep/ED6/m/kitlogs/controls_06C.log',''),(S+'/keep/ED6/m/kitlogs/controls_06C.txt',''),*((S+'/keep/ED6/'+x,'') for x in 'expmoves.py ownlink_unit.sh hdrdeep.py hdrreach.py variants.py align_leaf.py copyfull.py curneed.py ends.py selcmp.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_06C',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_06C')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
