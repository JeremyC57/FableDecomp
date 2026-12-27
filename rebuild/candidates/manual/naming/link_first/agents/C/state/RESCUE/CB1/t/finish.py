# finish.py KIT: out/KIT -> $KITS/KIT (no _work); a LEFT line "residual text hit" is answered here when the named landed row's own object does not hold the old name
import shutil,hashlib
from lib import *
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
k=sys.argv[1]; O=L+'/out/'+k; K=os.environ['KITS']+'/'+k; os.makedirs(K+'/logs',exist_ok=True)
for f in os.listdir(O):
    if f in('_work','FINDINGS.tsv','logs'): continue
    (shutil.copytree if os.path.isdir(O+'/'+f) else shutil.copy)(O+'/'+f,K+'/'+f,**({'dirs_exist_ok':True} if os.path.isdir(O+'/'+f) else {}))
shutil.copy(LT+'/coordinator/kit/land_check.stub.sh',K+'/land_check.sh'); shutil.copy(L+'/k/%s/HAND.tsv'%k,K+'/logs/HAND.tsv')
for f in ('NOHOME_BOOK.tsv',):
    if os.path.exists(L+'/k/%s/%s'%(k,f)): shutil.copy(L+'/k/%s/%s'%(k,f),K+'/'+f)
shutil.copy(L+'/k/%s.README.md'%k,K+'/README.md')
l=open(K+'/LEFT.tsv').read().rstrip('\n').split('\n'); keep=[l[0]]
bind=[x.split('\t') for x in open(W+'/rebuild/oracles/reloc_bindings.tsv').read().split('\n')]
for x in l[1:]:
    q=x.split('\t'); m=re.search(r'residual text hit with no census proof \(([^)]*)\)',q[4])
    if not m: keep.append(x); continue
    hits=re.findall(r'_([0-9a-f]{8})\.cpp',m[1]); ok=True
    for a in hits:
        o=L+'/obj/res_%s.obj'%a; cc(src(a),o,flags(a)); s={y['name'] for y in coff(o)[1].values()}; ok&=q[2] not in s
    b=[y for y in bind if y[0]==q[2]]
    if not ok or len(b)>1 or not hits: keep.append(x); print('NOT PROVEN',x[:200]); continue
    if b: open(K+'/TABLE_CHANGES.tsv','a').write('\t'.join(('delete',q[2],b[0][1],b[0][2],'by hand: every binder of this spelling is respelt (%s)'%q[0]))+'\n')
    zz=[z for a in hits for z in open(K+'/stage/'+src(a) if os.path.exists(K+'/stage/'+src(a)) else src(a),errors='replace').read().split('\n') if q[2] in z or (cm:=re.match(r'\?\?[01](\w+)@',q[2])) and re.search(r'\b%s::~?%s\b'%(cm[1],cm[1]),z) or (cm:=re.match(r'\?(\w+)@(\w+)@@',q[2])) and re.search(r'\b%s::%s\b'%(cm[2],cm[1]),z)]
    if not zz: keep.append(x); print('NO TEXT HIT FOUND',x[:200]); continue
    com=all(z.lstrip().startswith('//') or '//' in z.split(q[2])[0] and q[2] in z for z in zz)
    ln=q[2]+'\tby hand: the text hit is '+(('a comment that names the old spelling' if any(q[2] in z for z in zz) else 'a comment that names a function of a class with the same name') if com else 'another instance of the same template' if '?$' in q[2] else 'a function of the same class and name with other arguments')+'; the compiled object of %s does not hold this spelling\n'%' '.join('0x'+a.upper() for a in hits)
    f=K+'/RESIDUAL_OK.tsv'
    if not os.path.exists(f) or ln not in open(f).read(): open(f,'a').write(ln)
    print('answered',q[2][:90],hits)
open(K+'/LEFT.tsv','w').write('\n'.join(keep)+'\n'); n=0
for r in csv.DictReader(open(K+'/FILES.tsv'),delimiter='\t'):
    p=W+'/'+r['staged_path']; h=hashlib.sha1(open(p,'rb').read()).hexdigest() if os.path.exists(p) else '-'
    if h!=r['head_sha1'] and r['kind']=='replace': n+=1; print('STALE',r['staged_path'])
print(k,'stale',n,'left',len(keep)-1)
