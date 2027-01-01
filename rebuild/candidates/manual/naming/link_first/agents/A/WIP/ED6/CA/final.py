"""final.py : README and logs of C_CARRAY_1 from the build's own files"""
import os,re,hashlib,shutil
S=os.environ['S']; X='C_CARRAY_1'; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/CA/'; D='w/CARRAY1/'; G=K+'logs/'
F=[l.rstrip('\n').split('\t') for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); assert len(F)==7
for q in F: assert sh(K+'stage/'+q[0])==q[1],q[0]; assert open(K+'stage/'+q[0],'rb').read().replace(b'\r',b'')==open(D+q[0],'rb').read().replace(b'\r',b''),q[0]
h=hashlib.sha1(''.join('\t'.join(q[:2])+'\n' for q in F).encode()).hexdigest(); B=open(L+'build_%s.log'%X).read(); inc=re.search(r'--headers: (\d+) includers of \d+ headers?, (\d+) differ',B); assert re.search(r'^build: 3 rows proven.* 0 lines left',B,re.M) and inc[2]=='3'
eqv=sorted({l.split('\t')[0] for l in open(L+'work_%s/EQUIV.tsv'%X if not os.path.isdir(K+'_work') else K+'_work/EQUIV.tsv') if l[0]=='0'}); assert eqv==['00afcc30','00b03ca0','00b1f200'],eqv
hp=open(Q+'hdproof.log').read(); H=L+'hdCARRAY1/'; ck=re.findall(r'rows checked (\d+)',hp); d=re.search(r'^differ: (\d+)',hp,re.M)[1]; g=re.search(r'gap rows that differ: (\d+)',hp)[1]; mk=re.search(r'with the marker: (\d+) rows',hp)[1]; assert len(ck)==2 and d==g=='0',(ck,d,g)
allr=set(open(H+'all.txt').read().split()); cov=set(open(H+'missed.txt').read().split())|set(open(H+'gap.txt').read().split())|set(open((K+'_work' if os.path.isdir(K+'_work') else L+'work_'+X)+'/eqrows.txt').read().split()); assert allr<=cov
fin=open(L+'fin_%s.log'%X).read(); pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc and 'moves 0 expected 0' in pc
lines=[l for l in fin.splitlines() if re.search(r'KIT_TESTS|^OWNLINK|clashes|CALLTARGETS|SLOT_CHECK|PKGATE|orphans:|PRECHECK_PASS',l)]+[open(G+'strict_leaf.log').read().strip().splitlines()[-1]]; assert any('PKGATE C_CARRAY_1 PASS' in l for l in lines) and any('3 rows, 0 not PASS' in l for l in lines)
o=open(L+'o3.log').read(); assert 'orphan_check rc 0' in o; lines.insert(0,'3d: orphan_check rc 0')
V=open(D+'VARIANTS.txt').read().splitlines(); assert len(V)==21 and all('\tFAIL ' in l for l in V)
t=open(Q+'README.in').read()
lf=open(K+'LEFT.tsv').read().split('\n')[0]+'\n'; fn={'00afe5c0':'??$__uninitialized_copy@PAV?$CArray@J@@PAV1@@std@@YIPAV?$CArray@J@@PAV1@00ABU__false_type@0@@Z','00afe4b0':'??$__uninitialized_fill_n@PAV?$CArray@J@@IV1@@std@@YIPAV?$CArray@J@@PAV1@IABV1@ABU__false_type@0@@Z'}; ho=open('w/HOLD/own.txt').read()
for a in ('00afe6f0','00afe7c0'):
    for k,(n,z) in {'00afe5c0':(46,115),'00afe4b0':(42,127)}.items():
        assert re.search(r'%s copy\s+used1 %d %s DIFFERS'%(a,n,k),ho); lf+='\t'.join((a,k,fn[k],fn[k],'used, %d bytes, home %d: it calls the copy constructor 0x00514160, which the home expands. Same work, read and not run. So at HEAD; the row is not in this kit'%(n,z)))+'\n'
open(K+'LEFT.tsv','w').write(lf)
for k,v in dict(HEAD=os.popen('git -C %s/wt_ed2 rev-parse --short=10 HEAD'%S).read().strip(),INC=f'{int(inc[1]):,}',DIFF=inc[2],MISS=f'{int(ck[0]):,}',D2=d,GAP=f'{int(ck[1]):,}',D3=g,MARK=mk,LINES='\n'.join(lines),HASH=h,NF=str(len(F))).items(): t=t.replace('@@%s@@'%k,v)
assert '@@' not in t; open(K+'README.md','w').write(t)
for a,b in ((Q+'functions.tsv','functions.tsv'),(Q+'ablation.log','ablation.txt'),(D+'VARIANTS.txt','WRONG_VARIANTS.txt'),(Q+'hdproof.log','HEADERS_DEEP.txt'),('w/CAHEAD/t.log','head_objects.txt'),(L+'o3.log','orphan3d.log'),(L+'olu.log','ownlink_unit.log'),(L+'kit_%s/edits.patch'%X,'edits.patch'),('w/HOLD/own.txt','holders_at_head.txt')): shutil.copyfile(a,G+b)
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/'); z=re.sub(r'Z:\\tmp\\claude-0\\\S*?scratchpad','$S',z)
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    if os.path.getsize(p)>400000: print('LARGE',p)
print('final ok',h)
