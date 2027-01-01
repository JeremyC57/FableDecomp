"""finalL1.py : fills the README of C_ONE_LEFT1 from the build's own files and puts the logs into the kit"""
import os,re,hashlib,collections,shutil,subprocess
S=os.environ['S']; K=S+'/codex_review/kits/C_ONE_LEFT1/'; L=S+'/lanes/ED2/'; N=L+'n1/'; Q=S+'/keep/ED6/'; D=N+'w/LEFT1/'
rows=open(D+'rows').read().split(); assert rows==sorted(open(K+'rows.txt').read().split()),'rows differ'
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')]; h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F[1:]).encode()).hexdigest(); assert all(hashlib.sha1(open(K+'stage/'+q[0],'rb').read()).hexdigest()==q[1] for q in F[1:])
for a in rows:    # the stage is the text that the tests and variants ran on
    import glob; f=glob.glob(D+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; r=f[len(D):]
    if os.path.exists(K+'stage/'+r): assert open(f,'rb').read().replace(b'\r',b'')==open(K+'stage/'+r,'rb').read().replace(b'\r',b'').replace(b'// Flags: /O2 /Oy /W3 /O1 /Oy-\n',b'' if a=='0041cfb2' else b'// Flags: /O2 /Oy /W3 /O1 /Oy-\n'),r   # the builder writes this comment line from CATALOG_EDITS.tsv
B=open(L+'build_C_ONE_LEFT1.log').read(); inc=re.search(r'--headers: (\d+) includers of (\d+) headers?, (\d+) differ',B); pr=re.search(r'^build: (\d+) rows proven.* 0 lines left',B,re.M)[1]
M=collections.Counter((l.rstrip('\n').split('\t')[2]) for l in list(open(K+'EXPECTED_MOVES.tsv'))[1:]); n=sum(M.values()); pc=open(K+'logs/precheck.log').read(); assert 'moves %d expected %d'%(n,n) in pc and 'KIT_C_ONE_LEFT1_PRECHECK_PASS' in pc and 'UNEXPECTED' not in pc
assert 'orphan_check rc 0' in open(L+'o3.log').read()
fin=open(L+'fin_C_ONE_LEFT1.log').read(); lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|class tables with|PKGATE|vthead|orphans:|PRECHECK_PASS',l)]
sl=open(K+'logs/strict_leaf.log').read(); assert 'TREE DIFFERS' not in sl; sl=sl.strip().splitlines()[-1]; m=re.match(r'strict leaf \+ headers: (\d+) / (\d+) ',sl); assert m[1]==m[2]; hh=len(open(K+'HDR_AS_HEAD.txt').read().split()); u=open(L+'olu.log').read().splitlines()[-1]; assert 'gained 0' in u
hd=subprocess.check_output(['git','-C',S+'/wt_ed2','rev-parse','HEAD'],text=True)[:10]; assert open(Q+'L1/base.txt').read().split('DROP=')[1].startswith(hd); t=open(Q+'L1/README.in').read()
vt=open(D+'VARIANTS.txt').read().splitlines(); assert all('\tFAIL ' in l for l in vt); assert not open(D+'landed.txt').read().strip()
mt=[l for l in open(K+'MODEL_TESTS.tsv') if l[:1]=='0']; TC=[l.rstrip('\n').split('\t') for l in open(K+'TABLE_CHANGES.tsv',encoding='latin1')]; tb=[q for q in TC if q[-1].startswith('C_ONE_LEFT1:')]; assert all(q[0]=='delete' for q in tb)
W=[l.rstrip('\n').split('\t') for l in open(D+'tab/COPY_FULL.tsv')][1:]; c=collections.Counter('a' if int(q[4]) and not int(q[5]) else 'b' if int(q[4]) else 'c' if int(q[5]) else 'd' for q in W); assert all(q[3]=='no' for q in W)
NH=[l.split('\t') for l in open(D+'tab/COPY_NOHOME.tsv')][1:]
nsl=[l.replace(S,'$S') for l in open(K+'logs/newself_scan.log').read().splitlines() if re.match('strong-definition|selection-change|new-self check',l)]; assert len(nsl)==3 and ', 0 clashes' in nsl[0]
R={'HDR':'the builder read %s includers; the text after preprocessing differs in %s rows, all of them in the kit.'%(inc[1],inc[3]),'NROWS':str(len(rows)),'PROVEN':pr,'KEEP':str(len(mt)),'HEAD':hd,'HASH':h,'FILES':str(len(F)-1),'NADR':str(sum(v for k,v in M.items() if k!='agree_unverified')),'VAR':'%d variants'%len(vt),'VROWS':str(len({l[:8] for l in vt})),
'MOVES':'%d lines: '%n+', '.join('%d to %s'%(v,k) for k,v in M.most_common())+'. The pre-check measures exactly these %d. The lines beyond the builder\'s 15 are mine. I had guessed agree_std for 0x00AF5430 and 0x00B836E0; an earlier pre-check measured agree_descriptive (both have a descriptive line), and I corrected them. The two that go to agree_unverified are the map constants (above).'%n,
'TAB':'%d delete lines for bindings whose only holder was the HEAD object of a row of this kit (logs/stalebind.txt): '%len(tb)+', '.join('`%s` 0x%s'%(q[1] if len(q[1])<60 else q[1][:57]+'...',q[2].upper()) for q in tb)+'.',
'NOHOME':str(len(NH)),'NHROWS':str(len({q[0] for q in NH})),'FULL':'%d equal every other copy, %d equal a landed form while others differ, %d have no other copy, %d differ from every other copy.'%(c['a'],c['b'],c['d'],c['c']),
'LINES':'```\n'+'\n'.join(lines)+'\n```\n\nStrict step (logs/strict_leaf.log, on the local flag commit, %s rows with the rows that include them): `%s`. %d rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.\n\nThe gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `%s`. The 7b line of finish.log links one object per row.\n\n6b, read with the texts of this kit in the tree (logs/newself_scan.log):\n\n```\n'%(m[2],sl,hh,u)+'\n'.join(nsl)+'\n```'}
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert not re.search('@@[A-Z]+@@',t),re.findall('@@[A-Z]+@@',t); open(K+'README.md','w').write(t); G=K+'logs/'
for a,b in ((D+'tab/COPY_NOHOME.tsv',''),(D+'tab/COPY_FULL.tsv',''),(D+'VARIANTS.txt','WRONG_VARIANTS.txt'),(D+'landed.txt',''),(D+'formsall.txt','changed_copies.txt'),(L+'hdLEFT1/deep.log','HEADERS_DEEP.txt'),(L+'stalebind_LEFT1.txt','stalebind.txt'),(Q+'L1/forms_004115a0.txt',''),(L+'fin_C_ONE_LEFT1.log','finish.log'),(L+'o3.log','orphan_check.txt'),(L+'ct5430/ct.txt','calltargets_00af5430.txt'),*((Q+'L1/'+x,'') for x in 'tabL1.py resid.py leftL1.py model.py landed.py formsof.py homes.py'.split()),*((Q+x,'') for x in 'stalebind.py copyfull.py expmoves.py ownlink_unit.sh variants.py'.split())): shutil.copyfile(a,G+(b or os.path.basename(a)))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_C_ONE_LEFT1',ignore_errors=True); shutil.move(K+'_work',L+'work_C_ONE_LEFT1')
for x in [K+'README.md']+[G+q for q in os.listdir(G)]:
    y=open(x,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/')
    if z!=y: open(x,'w',encoding='latin1').write(z)
    if '/tmp/claude' in z: print('PATH left in',x)
    if os.path.getsize(x)>400000: print('TOO BIG',x,os.path.getsize(x))
print('head',hd,'stage',h,len(F)-1,'files',pr,'rows proven',n,'moves',dict(M))
