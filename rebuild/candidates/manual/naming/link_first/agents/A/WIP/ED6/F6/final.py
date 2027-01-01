"""final.py : README and logs of C_USED_6 from the build's own files"""
import os,re,hashlib,shutil,collections
S=os.environ['S']; X='C_USED_6'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/'; D='w/USED6/'; G=K+'logs/'; W=S+'/wt_ed2/'; rows=open(K+'rows.txt').read().split(); assert len(rows)==10,rows
F=[l.rstrip('\n').split('\t')[0] for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); nl=lambda p:[x for x in open(p,'rb').read().replace(b'\r',b'').split(b'\n')]
assert len(F)==20; n=0
for a,_,fs in os.walk(D+'rebuild'):
    for f in fs: q=os.path.relpath(a+'/'+f,D); assert nl(K+'stage/'+q)==nl(D+q),q; n+=1
assert n==20
h=hashlib.sha1(''.join('%s\t%s\n'%(q,sh(K+'stage/'+q)) for q in F).encode()).hexdigest()
B=open(L+'build_%s.log'%X).read(); bl=re.search(r'^build: 10 rows proven.* 0 lines left',B,re.M)[0]; pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc; sl=open(G+'strict_leaf.log').read().strip().splitlines()[-1]; assert '10 / 10 ' in sl
fin=open(L+'fin_%s.log'%X).read(); olu=open(L+'olu.log').read().strip().splitlines()[-1]; assert 'gained 0' in olu and X in olu; pk=open(L+'pk.txt').read(); assert 'PKGATE %s PASS'%X in pk; ns=open(G+'newself_scan.log').read(); assert ', 0 clashes' in ns
kt=open(G+'kit_tests.log').read().strip().splitlines()[-1]; assert '10 rows, 0 not PASS' in kt; assert 'orphan_check rc 0' in open(L+'o3.log').read()
lines=[bl,'3d: orphan_check rc 0']+[l for l in ns.splitlines() if 'clashes' in l]+[olu]+[l for l in fin.splitlines() if re.match(r'CALLTARGETS|SLOT_CHECK',l)]+[sl,kt,'PKGATE %s PASS'%X,'KIT_%s_PRECHECK_PASS'%X]
RD=lambda f:[l.rstrip('\n').split('\t') for l in open(f)]; B2=RD('w/F6/varb.tsv'); O=[x for x in RD('w/F6/var.tsv') if x[0] not in('00540620','0055ef00','00cd3f50')]+B2; o=collections.Counter(x[-1] for x in O); assert set(x[0] for x in O)==set(rows) and set(x[0] for x in O if x[-1]=='PASS')=={'00540620','00cd3f50'} and o['PASS']==29,o
assert len([x for x in O if x[-1]=='PASS' and x[0]=='00540620'])==3
V=dict(HEAD='f4aa91f165',NMUT=str(len(O)),NFAIL=str(o['FAIL']+o['NO END']),NHANG=str(o['NO END']),NPASS=str(o['PASS']),LINES='\n'.join(x[:330] for x in lines),HASH=h,NF=str(len(F))); T=open(Q+'F6/README.in').read()
for k,v in V.items(): assert '@@%s@@'%k in T,k; T=T.replace('@@%s@@'%k,v)
assert '@@' not in T; open(K+'README.md','w').write(T)
open(G+'variants.txt','w').write('# changes in the machine code of the row\'s function and of the copies that it uses: row, function, offset, instruction, change, result of the test (NO END: stopped after 10 seconds)\n'+''.join('\t'.join(x)+'\n' for x in O))
for a,b in (('w/F6/copies.txt','copies.txt'),('w/F6/tests.txt','tests_on_both_objects.txt'),(L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log')): shutil.copy(a,G+b)
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/').replace(S.replace('/','\\'),'$S')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,(p,os.path.getsize(p))
print('final ok',h)
