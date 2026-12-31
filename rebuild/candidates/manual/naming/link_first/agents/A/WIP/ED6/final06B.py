"""final06B.py : fills the README of C_ONE_06B from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_06B/'; L=S+'/lanes/ED2/'; N=L+'n1/'
wk=K+'_work/' if os.path.isdir(K+'_work') else L+'work_C_ONE_06B/'
E=[l.split('\t') for l in open(wk+'EQUIV.tsv')]; own={x.strip().lower().replace('0x','') for x in open(K+'rows.txt')}|{l.split('\t')[0].lower().replace('0x','') for l in open(K+'OWNERS.tsv')}
d={q[0] for q in E if len(q[0])==8}; kit=set(open(N+'w/06B/rows').read().split()); assert not d-own; extra=sorted(d-kit)
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'build_C_ONE_06B.log').read(); inc=re.search(r'--headers: (\d+) includers of \d+ headers, (\d+) differ',B); assert int(inc[2])==len(d); pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_06B_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3 and 'booked addr:0043e1c0 EQ' in o3
fin=open(L+'fin_C_ONE_06B.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/06B2.in').read()
R={'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'ORPH':'`orphan_check rc 0`, `booked addr:0043e1c0 EQ`.',
'HDR':'%s includers read (headers reached over up to three including headers); the text after preprocessing differs in %d, and all %d are among the %s proven rows. %d of them are proven only because of that: %s.'%(format(int(inc[1]),','),len(d),len(d),pr,len(extra),' '.join('0x'+a.upper() for a in extra)),
'MOVES':'%d moves: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\nThe 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `%s`.\n\n6b\'s HEAD debt is `EndScreenFadeOut` (see the top). The orphan is the destructor of 0x0043E1C0, which step 3d proves.'%u}
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert '@@' not in t; open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/06B/tab/COPY_NOHOME.tsv',''),(N+'w/06B/tab/COPY_FULL.tsv',''),(S+'/keep/ED6/variants_06B.txt','WRONG_VARIANTS.txt'),(L+'kit_C_ONE_06B/edits.patch',''),(L+'fin_C_ONE_06B.log','finish.log'),(L+'o3.log','orphan_check.txt'),(L+'hd06B/missed.txt','HDR_DEEP_ROWS.txt'),*((S+'/keep/ED6/'+x,'') for x in 'tabledel.py expmoves.py ownlink_unit.sh swout.py hdrdeep.py hdrreach.py variants.py align.py copyfull.py curneed.py ends.py selcmp.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_06B',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_06B')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
