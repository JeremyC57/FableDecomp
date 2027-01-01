"""final.py : README and logs of C_USED_5 from the build's own files"""
import os,re,hashlib,shutil,collections
S=os.environ['S']; X='C_USED_5'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/'; D='w/USED5/'; G=K+'logs/'; W=S+'/wt_ed2/'; rows=open(K+'rows.txt').read().split(); assert len(rows)==6,rows
F=[l.rstrip('\n').split('\t')[0] for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); nl=lambda p:[x for x in open(p,'rb').read().replace(b'\r',b'').split(b'\n')]
assert len(F)==9; n=0
for a,_,fs in os.walk(D+'rebuild'):
    for f in fs: q=os.path.relpath(a+'/'+f,D); assert nl(K+'stage/'+q)==nl(D+q),q; n+=1
assert n==9
h=hashlib.sha1(''.join('%s\t%s\n'%(q,sh(K+'stage/'+q)) for q in F).encode()).hexdigest()
B=open(L+'build_%s.log'%X).read(); bl=re.search(r'^build: 6 rows proven.* 0 lines left',B,re.M)[0]; pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc; sl=open(G+'strict_leaf.log').read().strip().splitlines()[-1]; assert '6 / 6 ' in sl
fin=open(L+'fin_%s.log'%X).read(); olu=open(L+'olu.log').read().strip().splitlines()[-1]; assert 'gained 0' in olu and X in olu; pk=open(L+'pk.txt').read(); assert 'PKGATE %s PASS'%X in pk; ns=open(G+'newself_scan.log').read(); assert ', 0 clashes' in ns
kt=open(G+'kit_tests.log').read().strip().splitlines()[-1]; assert '6 rows, 0 not PASS' in kt; assert 'orphan_check rc 0' in open(L+'o3.log').read()
lines=[bl,'3d: orphan_check rc 0']+[l for l in ns.splitlines() if 'clashes' in l]+[olu]+[l for l in fin.splitlines() if re.match(r'CALLTARGETS|SLOT_CHECK',l)]+[sl,kt,'PKGATE %s PASS'%X,'KIT_%s_PRECHECK_PASS'%X]
O=[l.rstrip('\n').split('\t') for l in open('w/F5/var.tsv')]; O=[x for x in O if x[4]!='unchanged']; o=collections.Counter(x[-1] for x in O); assert set(o)=={'FAIL','PASS'} and o['PASS']==3
V=dict(HEAD='6194141315',NMUT=str(len(O)),NFAIL=str(o['FAIL']),LINES='\n'.join(x[:330] for x in lines),HASH=h,NF=str(len(F))); T=open(Q+'F5/README.in').read()
for k,v in V.items(): assert '@@%s@@'%k in T,k; T=T.replace('@@%s@@'%k,v)
assert '@@' not in T; open(K+'README.md','w').write(T)
open(G+'variants.txt','w').write('# changes in the machine code of the copy in the row\'s object, and in the source of ~CAction: row, function, offset, instruction, change, result of the test\n'+''.join('\t'.join(x)+'\n' for x in O))
for a,b in (('w/F5/copies.txt','copies.txt'),('w/F5/fov.txt','view_cone_emulator.txt'),('w/F5/tests.txt','tests_on_both_objects.txt'),(Q+'F5/fov_object_test.cpp.txt','view_cone_test.cpp.txt'),(L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log')): shutil.copy(a,G+b)
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/').replace(S.replace('/','\\'),'$S')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,(p,os.path.getsize(p))
print('final ok',h)
