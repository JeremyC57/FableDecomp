"""final.py : README and logs of C_UISTATE_1 from the build's own files"""
import os,re,hashlib,shutil
S=os.environ['S']; X='C_UISTATE_1'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/UI/'; D='w/UISTATE1/'; G=K+'logs/'
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); assert len(F)==5
for q in F: assert sh(K+'stage/'+q[0])==q[1],q[0]; assert open(K+'stage/'+q[0],'rb').read().replace(b'\r',b'')==open(D+q[0],'rb').read().replace(b'\r',b''),q[0]
h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F).encode()).hexdigest(); B=open(L+'build_%s.log'%X).read(); assert re.search(r'^build: 4 rows proven.* 0 lines left',B,re.M)
fin=open(L+'fin_%s.log'%X).read(); pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc and 'moves 2 expected 2' in pc
lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|PKGATE|orphans:|PRECHECK_PASS|^new-self',l)]+[open(G+'strict_leaf.log').read().strip().splitlines()[-1]]; j='\n'.join(lines); assert 'PKGATE %s PASS'%X in j and '4 rows, 0 not PASS' in j and '4 / 4 MATCH' in j and '0 BAD,' in j
assert 'orphan_check rc 0' in open(L+'o3.log').read(); lines.insert(0,'3d: orphan_check rc 0'); assert open(K+'LEFT.tsv').read().strip().count('\n')==0
V=open(D+'VARIANTS.txt').read().splitlines(); assert len(V)==4 and all('\tFAIL ' in l for l in V)
ab=open(Q+'ablation.txt').read(); P=[re.search(r'without pair %d: .*?: own (\d+) DIFFERS'%i,ab)[1] for i in range(1,8)]; P0=re.search(r'without all seven: own (\d+) DIFFERS',ab)[1]; T=[int(x) for x in re.findall(r'own function (\d+) DIFFERS',open(Q+'d2inlT.txt').read())]; assert len(T)==12
n_=lambda x:f'{int(x):,}'; t=open(Q+'README.in').read()
R=dict(HEAD=os.popen('git -C %s/wt_ed2 rev-parse --short=10 HEAD'%S).read().strip(),LINES='\n'.join(lines),HASH=h,NF=str(len(F)),VAR='Four',P0=n_(P0),TLO=n_(min(T)),THI=n_(max(T)),**{'P%d'%(i+1):n_(x) for i,x in enumerate(P)})
for k,v in R.items(): t=t.replace('@@%s@@'%k,v)
assert '@@' not in t; open(K+'README.md','w').write(t)
for a,b in ((Q+'functions.tsv','functions.tsv'),(Q+'ablation.txt','ablation.txt'),(Q+'d2inlT.txt','d2inlT.txt'),(D+'VARIANTS.txt','WRONG_VARIANTS.txt'),(L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log'),(L+'kit_%s/edits.patch'%X,'edits.patch')): shutil.copyfile(a,G+b)
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,p
print('final ok',h)
