"""final12C.py : fills the README of C_ONE_12C from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_12C/'; L=S+'/lanes/ED2/'; N=L+'n1/'
wk=K+'_work/' if os.path.isdir(K+'_work') else L+'work_C_ONE_12C/'
E=[l.split('\t') for l in open(wk+'EQUIV.tsv')]; own={x.strip().lower().replace('0x','') for x in open(K+'rows.txt')}|{l.split('\t')[0].lower().replace('0x','') for l in open(K+'OWNERS.tsv')}
d={q[0] for q in E if len(q[0])==8}; kit=set(open(N+'w/12C/rows').read().split()); assert not d-own; O2=[q[0].lower() for q in (l.rstrip('\n').split('\t') for l in open(K+'OWNERS.tsv')) if len(q[0])==8]; joined=sorted(set(O2)-kit); extra=sorted(d-kit)
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
B=open(L+'bo12C.log').read(); inc=re.search(r'--headers: (\d+) includers of (\d+) headers?, (\d+) differ',B); assert int(inc[3])==len(d); pr=re.search(r'^build: (\d+) rows proven',B,re.M)[1]
M=collections.Counter(l.rstrip('\n').split('\t')[2] for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_12C_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
o3=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o3
assert 'gained 5' in open(L+'fin_C_ONE_12C.log').read(); fin=open(L+'fin_C_ONE_12C.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^strict leaf|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]; u=open(L+'olu.log').read().splitlines()[-1]
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; t=open(S+'/keep/ED6/readme/12C.in').read()
R={'HDR':'the builder read %s includers; the text after preprocessing differs in %d rows and all of them are in the kit and proven.'%(format(int(inc[1]),','),len(d)),'JOINED':' '.join('0x'+a.upper() for a in joined),'KEEP':str(sum(l[:1] in '0' for l in open(K+'MODEL_TESTS.tsv'))),'DEEP':open(L+'hd12C/RESULT.txt').read().strip(),'HEAD':hd,'PROVEN':pr,'HASH':h,'FILES':str(len(F)-1),'NAMESONLY':str(sum('names only' in l for l in open(K+'MODEL_TESTS.tsv'))),
'MOVES':'%d moves: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d.'%n,
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\n**The 7b line above says `gained 5`; it links one object per row.** The five are own names of functions whose unwind rows include the same file (OPTION_S.tsv, seven rows). HEAD has the same double under the old names. The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `%s`. The gate itself was not run.'%u}
nsl=[l.replace(S,'$S') for l in open(K+'logs/newself_scan.log').read().splitlines() if re.match('strong-definition|selection-change|new-self check',l)]; assert len(nsl)==3 and ', 0 clashes' in nsl[0] and '3 define the self: 3 identical' in nsl[2]
R['LINES']+='\n\n6b, read with the texts of this kit in the tree (logs/newself_scan.log):\n\n```\n'+'\n'.join(nsl)+'\n```\n\nlogs/finish.log shows `rc 1` under `== handover`. That is the same scan on the restored tree: the six funclet rows of 0x00C73AF0 then compile the file of HEAD with the second body of ClassifyAudioExtension, which gives 12 lines. With the texts of the kit there is none.'
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert not re.search('@@[A-Z]+@@',t); open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((N+'w/12C/tab/COPY_NOHOME.tsv',''),(N+'w/12C/tab/COPY_FULL.tsv',''),(N+'w/12C/VARIANTS.txt','WRONG_VARIANTS.txt'),(N+'w/12C/refs.tsv',''),(N+'w/12C/unwind_00c73af0.txt',''),(L+'hd12C/RESULT.txt','HEADERS_DEEP.txt'),(L+'fin_C_ONE_12C.log','finish.log'),(L+'o3.log','orphan_check.txt'),(L+'unwindself_12C.txt','unwindself.txt'),*((S+'/keep/ED6/'+x,'') for x in 'unwindself.py copyfull.py expmoves.py ownlink_unit.sh variants.py objneed.py oldall.py exeref.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_12C',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_12C')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
