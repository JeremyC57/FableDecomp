"""final.py : README and logs of C_USED_3B from the build's own files"""
import os,re,hashlib,shutil,collections
S=os.environ['S']; X='C_USED_3B'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/'; D='w/USED3B/'; G=K+'logs/'; W=S+'/wt_ed2/'; rows=open(K+'rows.txt').read().split(); assert len(rows)==70
F=[l.rstrip('\n').split('\t')[0] for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); nl=lambda p:[x for x in open(p,'rb').read().replace(b'\r',b'').split(b'\n') if not x.startswith(b'// Leaf:')]
for q in F:
    if os.path.exists(D+q): assert nl(K+'stage/'+q)==nl(D+q),q
    else: assert [x for x in nl(K+'stage/'+q) if not x.startswith(b'// Flags:')]==nl(W+q),q; print('as at the head but for a comment',q)
h=hashlib.sha1(''.join('%s\t%s\n'%(q,sh(K+'stage/'+q)) for q in F).encode()).hexdigest(); old=[l.rstrip('\n').split('\t') for l in open(S+'/codex_review/kits/C_USED_3A/FILES.tsv')][:2]; print('format of FILES.tsv in 3A',old)
B=open(L+'build_%s.log'%X).read(); bl=re.search(r'^build: 70 rows proven.* 0 lines left',B,re.M)[0]; hb=re.search(r'--headers: .*',B)[0]
fin=open(L+'fin_%s.log'%X).read(); pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc; sl=open(G+'strict_leaf.log').read().strip().splitlines()[-1]; assert re.search(r'headers: (\d+) / \1 ',sl)
olu=open(L+'olu.log').read().strip().splitlines()[-1]; assert 'gained 0' in olu and X in olu; pk=open(L+'pk.txt').read(); assert 'PKGATE %s PASS'%X in pk; ns=open(G+'newself_scan.log').read(); assert ', 0 clashes' in ns; kt=open(G+'kit_tests.log').read().strip().splitlines()[-1]; assert '70 rows, 0 not PASS' in kt; assert 'orphan_check rc 0' in open(L+'o3.log').read()
lines=[bl,'3d: orphan_check rc 0']+[l for l in ns.splitlines() if 'clashes' in l]+[olu]+[l for l in fin.splitlines() if re.match(r'CALLTARGETS|SLOT_CHECK',l)]+[sl,kt,'PKGATE %s PASS'%X,'KIT_%s_PRECHECK_PASS'%X]
O=[l.rstrip('\n').split('\t') for l in open('w/omut3b_pins.tsv') if not l.startswith('009b7b10')]+[l.rstrip('\n').split('\t') for l in open('w/omut3b/RES.tsv')]; o=collections.Counter(x[-1].split()[0] for x in O); assert set(o)=={'FAIL','PASS'}
V=dict(HEAD=os.popen('git -C %s rev-parse --short=10 HEAD'%W).read().strip(),NROWS='70',NHDR='63',ALL='58,980',BUILDER=hb[11:]+'.',NTAB=str(len(open('w/U3B/tabrows').read().split())),OMUT=str(len(O)),OFAIL=str(o['FAIL']),OPASS=str(o['PASS']),LINES='\n'.join(x[:330] for x in lines),HASH=h,NF=str(len(F)))
T=open(Q+'U3b/README.in').read()
for k,v in V.items(): assert '@@%s@@'%k in T,k; T=T.replace('@@%s@@'%k,v)
assert '@@' not in T; open(K+'README.md','w').write(T); print({k:v for k,v in V.items() if k!='LINES'})
open(G+'variants.txt','w').write('# changes in the machine code of the cured copies: row, home, offset, instruction, change, result of the row\'s test\n'+''.join('\t'.join(x)+'\n' for x in O))
for a,b in ((L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log'),('w/U3B/tab_new.txt','tables.txt'),('w/U3B/class_a.txt','class_a.txt'),('w/tests3b.txt','tests_on_todays_objects.txt'),(Q+'U3/unit_ac8/six_b.log','open_00ac8540_6b.txt'),(Q+'U3/emu/emu_list_base.log','open_00ac8540_emulator.txt'),(Q+'U3/unit_ac8/QuadricOptimiserInternalsCOptimisedPrimitive_PaintSegment_00ac8170.cpp','open_00ac8170.cpp.txt'),(D+'funclets.txt','funclets.txt'),(L+'hdU3B/EQ.tsv','header_text_differs.tsv'),(L+'kit_%s/MODEL.tsv'%X,'model.txt')): shutil.copyfile(a,G+b)
open(K+'LEFT.tsv','w').write('owner\ttarget\tX\tP\treason\n00ac8540\t00ac8170\t-\t-\topen: the unit with 00ac8170 is ready and both own functions are equal; 6b stops at its copy of 0042ab73 (62 bytes, used, the same copy that 00ac8170 has at the head)\n')
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/').replace(S.replace('/','\\'),'$S')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,(p,os.path.getsize(p))
print('final ok',h)
