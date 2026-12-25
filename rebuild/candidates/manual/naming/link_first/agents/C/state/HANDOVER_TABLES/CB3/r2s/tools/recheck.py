"""recheck.py <Header.h>..: after a late change of these overlay headers every edited row and every includer that sees them (directly or through
another header) is compiled again, and every row that failed before"""
import sys,os,re,pickle,glob,subprocess,clp,ct,incchk
R=clp.R; H=set(x for x in sys.argv[1:] if x[0] not in '-+'); MC=[x[1:] for x in sys.argv[1:] if x[0]=='+']; ED={x[1:] for x in sys.argv[1:] if x[0]=='-'}; inc=pickle.load(open(R+'incl.pkl','rb')); P=pickle.load(open(R+'pick.pkl','rb')); L=sorted(P)
def up(H):                                                     # headers that include them
  al=set(H); ch=True
  while ch:
    ch=False
    for d in (clp.W+'rebuild/include/engine/',R+'ov/engine/'):
        for h in os.listdir(d):
            if h in al or not h.endswith('.h'): continue
            if set(re.findall(r'#include "engine/([^"]+)"',open(d+h,errors='replace').read()))&al: al.add(h); ch=True
  return al
al=up(H); ae=up(H|ED)
see=set().union(*[inc.get('engine/'+h,set()) for h in al]); seee=set().union(*[inc.get('engine/'+h,set()) for h in ae])
txt=lambda a:P[a][1] or open(ct.path(a),errors='replace').read()
A=[a for a in L if a in seee or set(re.findall(r'engine/([\w.]+\.h)',txt(a)))&ae or P[a][0]=='del' and 'include "../src' in txt(a)]
print('headers',len(al),len(ae),'edited rows',len(A),flush=True)
for a in A:
    try: os.remove(R+'ver/'+a+'.pkl')
    except OSError: pass
if A: subprocess.run([sys.executable,'verify.py','run']+[a for a in A if a in L])
g=lambda a:os.path.exists(R+'ver/'+a+'.pkl') and pickle.load(open(R+'ver/'+a+'.pkl','rb'))['good']
bad=[a for a in L if not g(a)]; print('edited rows failing',len(bad),bad,flush=True)
S=set(incchk.rows()); old={os.path.basename(p)[:8] for p in glob.glob(R+'inc/*.pkl')}
for a in old-S: os.remove(R+'inc/'+a+'.pkl')
B=[a for a in sorted(S) if a in see or any(m in open(ct.path(a),errors='replace').read() for m in MC) or a not in old or not (lambda v:v['rc']==0 and v['own'].startswith('same'))(pickle.load(open(R+'inc/'+a+'.pkl','rb')))]
print('includers',len(B),flush=True); f=[]
for a in B:
    z=clp.judge(a,open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read(),'inc')
    if not(z['rc']==0 and z['own'].startswith('same')):
        if incchk.same(a): z=dict(rc=0,own='same: preprocesses to the same text',tabs={},msg='')
        else: f.append(a); print(a,z['rc'],z['own'],z['msg'][-170:],flush=True)
    pickle.dump(z,open(R+'inc/'+a+'.pkl','wb'))
print('includers failing',len(f),'recheck done',flush=True)
