"""landed.py TERM HOME=OBJ .. : compile every landed row whose source names TERM (HEAD text, catalog flags) and compare each copy of the homes' symbols (k_s13/own.tsv) with the new home object"""
import os,re,subprocess,sys
S=os.environ['S'];R=S+'/p9_b4/w2';os.environ['FABLE_ROOT']=R;sys.argv,A=['grade'],sys.argv
src=open(S+'/p9_b4/k10/grade.py').read().split('def one(')[0].replace("K+'/g/%s_%s'%(a,t)","S+'/p9_b4/land/%s'%a"); exec(src)
sys.path.insert(0,R+'/'+LT+'/coordinator'); from objeq_rename import coff
own=dict((q[0],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(S+'/p9_b4/k_s13/own.tsv')))
H=dict(x.split('=') for x in A[2:]); fs=subprocess.run(['git','grep','-l',A[1],'HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
fs=[f.split(':',1)[1] for f in fs]; n=bad=0
def do(p):
    a=re.search(r'_([0-9a-f]{8})\.cpp$',p)[1]
    if a in H: return a,'home',[]
    r=g(a,p,'l'); o=S+'/p9_b4/land/%s/%s.obj'%(a,a)
    if not os.path.exists(o): return a,'NOOBJ '+r[2],[]
    d={s['name']:s for s in coff(o)[1].values() if s['sec']>0 and s['cls']==2}; out=[]
    for h,ho in H.items():
        if own[h] in d: out.append((h,subprocess.run(['python3',LT+'/coordinator/kit/comdat_cmp.py',own[h],ho,o],capture_output=True,text=True).stdout.strip().split('\n')[-1][:160]))
    return a,r[0],out
with ThreadPoolExecutor(2) as x:
    for a,s,o in x.map(do,fs):
        n+=1
        if s.startswith('NOOBJ') or not s.startswith(('MATCH','RELOC','home')): print(a,s)
        for h,v in o: bad+=v!='IDENTICAL'; print('copy',a,h,v,flush=True)
print('LANDED %d rows compiled, %d copies not IDENTICAL'%(n,bad))
