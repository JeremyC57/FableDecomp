"""final.py KIT README.in COPIES [LOG=NAME ..] : README and logs from the build's own files; extra values from F7/vals_<KIT>.json"""
import os,re,sys,json,hashlib,shutil
S=os.environ['S']; X,RI,CP=sys.argv[1:4]; K=S+'/codex_review/kits/%s/'%X; L=S+'/lanes/ED2/'; Q=S+'/keep/ED6/'; D='w/%s/'%X; G=K+'logs/'; rows=open(K+'rows.txt').read().split(); NR=len(rows); assert set(open(D+'rows').read().split())<=set(rows)
F=[l.rstrip('\n').split('\t')[0] for l in open(K+'FILES.tsv')][1:]; sh=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); nl=lambda p:open(p,'rb').read().replace(b'\r',b'').split(b'\n'); n=0
for a,_,fs in os.walk(D+'rebuild'):
    for f in fs: q=os.path.relpath(a+'/'+f,D); x,y=nl(K+'stage/'+q),nl(D+q); add=[k for k in x if k.startswith(b'// Leaf: ') and not any(l.startswith(b'// Leaf:') for l in y)]+[k for k in x if k.startswith(b'// Flags: ') and k not in y and os.path.exists(S+'/lanes/ED2/kit_%s/CATALOG_EDITS.tsv'%X) and k[10:].decode() in open(S+'/lanes/ED2/kit_%s/CATALOG_EDITS.tsv'%X).read()]; add and print('Leaf line added:',q); x=[k for k in x if k not in add]; z=[(i,j) for i,j in zip(x,y) if i!=j]; assert len(x)==len(y) and all(j.startswith(b'// Leaf: ') and (i.startswith(j) or i.startswith(j.replace(b'Leaf: ',b'Leaf: ?')+b'@')) for i,j in z),q; z and print('Leaf line in full:',q); n+=1
assert n==len(F),(n,len(F)); h=hashlib.sha1(''.join('%s\t%s\n'%(q,sh(K+'stage/'+q)) for q in F).encode()).hexdigest()
B=open(L+'build_%s.log'%X).read(); bl=re.search(r'^build: %d rows proven.* 0 lines left'%NR,B,re.M)[0]; pc=open(G+'precheck.log').read(); assert 'KIT_%s_PRECHECK_PASS'%X in pc; sl=open(G+'strict_leaf.log').read().strip().splitlines()[-1]; assert re.search(r' (\d+) / \1 ',sl) and {l.split()[0] for l in open(G+'strict_leaf.log') if re.match(r'[0-9a-f]{8} +(RELOCATION_)?MATCH +PASS ',l)}==set(rows),sl; print("strict rows outside the kit (read a changed header):",sorted({l.split()[0] for l in open(G+"strict_leaf.log") if re.match(r"[0-9a-f]{8} ",l)}-set(rows)))
fin=open(L+'fin_%s.log'%X).read(); OL=L+'olu.log' if 'OWNLINK '+X in open(L+'olu.log').read() else G+'ownlink_unit.log'; O3=L+'o3.log' if OL==L+'olu.log' else G+'orphan3d.log'; olu=open(OL).read().strip().splitlines()[-1]; assert 'gained 0' in olu and X in olu,olu; pk=open(L+'pk.txt').read()+open('w/T7/run%s.log'%X[-1]).read(); assert 'PKGATE %s PASS'%X in pk; ns=open(G+'newself_scan.log').read(); assert ', 0 clashes' in ns
kt=open(G+'kit_tests.log').read().strip().splitlines()[-1]; assert '%d rows, 0 not PASS'%NR in kt,kt; assert 'orphan_check rc 0' in open(O3).read()
lines=[bl]+['3d: '+' ; '.join(l for l in open(O3).read().splitlines() if re.match(r'orphan_check rc|orphan check: .*lose',l))]+[l for l in ns.splitlines() if 'clashes' in l]+[olu]+[l for l in fin.splitlines() if re.match(r'CALLTARGETS|SLOT_CHECK',l)]+[sl,kt,'PKGATE %s PASS'%X,'KIT_%s_PRECHECK_PASS'%X]
V=dict(HEAD=os.popen('git -C %s/wt_ed2 rev-parse --short=10 HEAD'%S).read().strip(),LINES='\n'.join(x[:330] for x in lines),HASH=h,NF=str(len(F)),ROWS=', '.join('0x'+r.upper() for r in rows)); J=Q+'F7/vals_%s.json'%X; V.update(json.load(open(J)) if os.path.exists(J) else {}); T=open(RI).read()
for k,v in V.items(): T=T.replace('@@%s@@'%k,v)
assert not re.findall(r'@@[A-Z]+@@',T),re.findall(r'@@[A-Z]+@@',T); open(K+'README.md','w').write(T)
for a,b in [(CP,'copies.txt')]+([(O3,'orphan3d.log'),(OL,'ownlink_unit.log')] if OL==L+'olu.log' else [])+[tuple(x.split('=')) for x in sys.argv[4:]]: shutil.copy(a,G+b)
if os.path.isdir(K+'_work'): shutil.rmtree(L+'work_'+X,ignore_errors=True); shutil.move(K+'_work',L+'work_'+X)
for p in [K+x for x in os.listdir(K) if os.path.isfile(K+x)]+[G+x for x in os.listdir(G) if os.path.isfile(G+x)]:
    y=open(p,encoding='latin1').read(); z=y.replace(S,'$S').replace('/tmp/claude-0/','$TMP/').replace(S.replace('/','\\'),'$S')
    if z!=y: open(p,'w',encoding='latin1').write(z); print('paths',p[len(K):])
    assert os.path.getsize(p)<400000,(p,os.path.getsize(p))
print('final ok',h,V['HEAD'])
