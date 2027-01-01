"""final3.py : README and logs of C_USED_3A from the build's own files"""
import os,re,hashlib,shutil,collections,subprocess
S=os.environ['S']; X='C_USED_3A'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/U3/'; D='w/USED3A/'; G=K+'logs/'; W=S+'/wt_ed2/'; rows=open(K+'rows.txt').read().split(); assert len(rows)==43
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); nl=lambda p:[x for x in open(p,'rb').read().replace(b'\r',b'').split(b'\n') if not x.startswith(b'// Leaf:')]
for q in F:
    assert sh(K+'stage/'+q[0])==q[1],q[0]
    if os.path.exists(D+q[0]): assert nl(K+'stage/'+q[0])==nl(D+q[0]),q[0]
    else: print('stage only',q[0])
h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F).encode()).hexdigest(); B=open(L+'build_%s.log'%X).read(); bl=re.search(r'^build: 43 rows proven.* 0 lines left',B,re.M)[0]
fin=open(L+'fin_%s.log'%X).read(); pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc; sl=open(G+'strict_leaf.log').read().strip().splitlines()[-1]; assert re.search(r'headers: (\d+) / \1 ',sl)
olu=open(L+'olu.log').read().strip().splitlines()[-1]; assert 'gained 0' in olu; pk=open(L+'pk.txt').read(); assert 'PKGATE %s PASS'%X in pk; ns=open(G+'newself_scan.log').read(); assert ', 0 clashes' in ns; kt=open(G+'kit_tests.log').read().strip().splitlines()[-1]; assert '43 rows, 0 not PASS' in kt; assert 'orphan_check rc 0' in open(L+'o3.log').read()
lines=[bl,'3d: orphan_check rc 0']+[l for l in ns.splitlines() if 'clashes' in l or 'define the self' in l]+[olu]+[l for l in fin.splitlines() if re.match(r'CALLTARGETS|SLOT_CHECK',l)]+[sl,kt,'PKGATE %s PASS'%X,'KIT_%s_PRECHECK_PASS'%X]
R=[l.rstrip('\n').split('\t') for l in open('w/tests_today.txt')][1:]; R=[x for x in R if x[0] in rows]; assert len(R)==39 and all(x[2]=='PASS' and x[3] in('FAIL','LINK_FAIL') for x in R); tr=[x[0] for x in R if x[1]=='text']; assert len(tr)==10
call=sum(x[3]=='FAIL' and ('called:' in x[4] or 'a function ran' in x[4]) for x in R); link=sum(x[3]=='LINK_FAIL' for x in R)
O=[l.rstrip('\n').split('\t') for l in open('w/omut_final.tsv')]; O=[x for x in O if x[0] in rows]; o=collections.Counter(x[-1].split()[0] for x in O); M=[l.rstrip('\n').split('\t') for l in open('w/mutinc_all.tsv')]; m=collections.Counter(x[-1] for x in M); assert not m['PASS']
t=open(Q+'cmphead.txt').read(); c=t[t.index('## CURED'):t.index('## STILL')]; cured=[l for l in c.split('\n') if l.split() and l.split()[0] in rows]
V=dict(HEAD=os.popen('git -C %s rev-parse --short=10 HEAD'%W).read().strip(),CURED=str(len(cured)),TEXTROWS=', '.join('0x'+a.upper() for a in tr),NVAL=str(39-call-link),NCALL=str(call),NLINK=str(link),OMUT=str(len(O)),OFAIL='%d'%(o['FAIL']+o['NO']),OPASS=str(o['PASS']),TMUT=str(len(M)),TFAIL=str(m['FAIL']),TNC=str(m['NO COMPILE']),LINES='\n'.join(x[:330] for x in lines),HASH=h,NF=str(len(F)))
T=open(Q+'README.in').read()
for k,v in V.items(): assert '@@%s@@'%k in T,k; T=T.replace('@@%s@@'%k,v)
assert '@@' not in T; open(K+'README.md','w').write(T); print({k:v for k,v in V.items() if k not in('LINES',)})
# logs
open(G+'tests_on_todays_objects.txt','w').write('# row\twhat the test runs\tnew\tat the head\twhat the test says at the head\n'+''.join('\t'.join(x)+'\n' for x in R))
own=collections.defaultdict(list)
for l in open(D+'own.txt'):
    f=l.split(); own[f[0]].append(f)
U='005c3e91 005c47d5 005c4f42 005c574e 005c5f11 005c66b2 005c8176 005c8459 005c9a95'.split(); eg=[l.rstrip('\n').split('\t') for l in open(W+'ghidra_out/egor_obj_functions.tsv',encoding='latin1') if 'tc_inventory_weapons.obj' in l]
P='/tmp/claude-0/s/849410746575/scratchpad/pdb/debug tlc/'; u=['# the nine functions of the weapon menus: address and size in Fable.exe, gap to the next of them, place in Ego_r.pdb (number in tc_inventory_weapons.obj) and in FableWin.pdb (source lines), own function in the object of its row']
sz={a:int(next(f for f in own['005c3e91'] if f[4]==a)[3]) for a in U}; last=0
for i,a in enumerate(U):
    me=next(f for f in own[a] if f[4]==a and f[1]=='strong'); assert me[5]=='EQUAL'; nm=re.search(r'\?(\w+)@CTCInventoryWeapons',' '.join(me))[1]; e=[x for x in eg if x[5]=='CTCInventoryWeapons::'+nm]; assert len(e)==1 and int(e[0][1])>last,nm; last=int(e[0][1])
    f=subprocess.run(['python3',S+'/keep/oc_tools/srclines.py',P+'FableWin.pdb',P+'FableWin.exe',W+'ghidra_out/fablewin_obj_functions.tsv','CTCInventoryWeapons::'+nm],capture_output=True,text=True).stdout; f=[l for l in f.splitlines() if re.search(r'::%s \|'%nm,l)]; assert len(f)==1,(nm,f)
    u.append('%s\t%d bytes\t%s\t%s\tEgo_r %s\tFableWin %s\town function %s'%(a,sz[a],nm,'gap %d'%(int(U[i+1],16)-int(a,16)-sz[a]) if i<8 else '-',e[0][1],f[0].split('| ')[1],me[5]))
open(G+'weapon_unit.txt','w').write('\n'.join(u)+'\n'); print('\n'.join(u))
ab=[l for l in open(Q+'ablation.txt',encoding='latin1') if not re.match(r'  (now|without) 005c(?!3e91)',l)]; ab='\n'.join(x[:300] for x in ''.join(ab).split('\n') if ' EQUAL ' not in x or '005c3e91 copy' not in x); ab=re.sub(r' \(\d+ lines\)','',ab)
open(G+'ablation.txt','w').write('# every inline control of the kit: functions of the object now and without it. unit: only the object of 005c3e91, lines of equal copies left out\n'+ab+'\n# controls that were tried and are not needed (not in the kit)\n'+''.join(re.sub(r' \(\d+ lines\)','',l) for l in open(Q+'ablation_removed.txt') if l.startswith('==')))
open(G+'variants.txt','w').write('# 1. changes in the machine code of the cured copies: row, home, offset, instruction, change, result of the row\'s test\n'+''.join('\t'.join(x)+'\n' for x in O)+'# 2. changes in the text of the cured functions, for the ten tests that hold the text: row, file, line, old, new, result\n'+''.join('\t'.join(x)+'\n' for x in M))
for a,b in ((Q+'calling_convention.txt','calling_convention.txt'),('w/two_growth_copies.txt','two_growth_copies.txt'),(L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log'),(L+'kit_%s/MODEL.tsv'%X,'model.txt')): shutil.copyfile(a,G+b)
open(K+'LEFT.tsv','w').write('owner\ttarget\tX\tP\treason\n00ac8540\t00ac8170\t-\t-\topen, C_USED_3B: the copy of COptimisedPrimitive::PaintSegment sets only the first face; 6b stops the cured row at its copy of 0042ab73 (62 bytes, used, not the home\'s 23)\n00a91640\t00a97ab0 00a97ce0\t-\t-\tas at HEAD: two growth copies differ in form from their homes, same work by reading, reached by no own function; the tried forms stand in the README\n'+''.join('%s\t00ca7780\t-\t-\topen, C_USED_3B: the copy of ~CUnknown calls ~CMyBaseObject 00cacaf0 under the name ??1CBaseObject@@QAE@XZ, which has no address\n'%a for a in('00cab370','00cac070')))
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/').replace(S.replace('/','\\'),'$S')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,(p,os.path.getsize(p))
print('final ok',h)
