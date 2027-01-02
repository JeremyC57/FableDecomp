"""try5.py : the 19 units with the short ~CIsThingAlive: three cures as texts: no novtable; destructor only declared; both the constructor part kept and the destructor outside inline_depth(0)"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *; import collections
D1=H('??1CIsThingAlive@NScript@@UAE@XZ'); G1=H('??_GCIsThingAlive@NScript@@UAEPAXI@Z'); HG=syms(obj('00cdf160'))[0][G1]; HD=syms(obj('00e241b0'))[0][D1]; C=collections.Counter()
def own(a):
    l=S1.get(a) or re.search(r'// Leaf: (\S+)',R(a))[1]; return H(l)
def one(a,t):
    p=Q+os.path.basename(src(a)); open(p,'w').write(t); f=re.search(r"CompilerFlags = '([^']+)'",CAT[a]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]; o=Q+a+'.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o]+f,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): return 'does not compile'
    A,_=syms(obj(a)); B,_=syms(o); k=own(a); 
    if k not in A: return 'own name? '+k[:60]
    ch=[z for z in A if z not in(D1,G1) and A[z]!=B.get(z)]; return ('own equal' if A[k]==B.get(k) else 'OWN CHANGES')+', others changed %d'%len([z for z in ch if z!=k])+', ~ '+('gone' if D1 not in B else 'equal to home' if B[D1]==HD else 'differs')+', ??_G '+('equal to home' if B.get(G1)==HG else 'calls ~' if G1 in B else 'gone')
for l in open(os.environ['L']+'/used2/alive.tsv'):
    if '3 instr' not in l: continue
    a=l[:8]; t=R(a); x=re.sub(r'#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE[^\n]*\n','',t); y=re.sub(r'inline NScript::CIsThingAlive::~CIsThingAlive\(\) *\{ *\}[^\n]*\n','',t); y=re.sub(r'virtual ~CIsThingAlive\(\) \{ \}','virtual ~CIsThingAlive();',y); r1,r2=one(a,x),one(a,y); print(a,'| no novtable:',r1,'| only declared:',r2 if y!=t else 'no such text'); C[r1,r2]+=1
for k,v in C.most_common(): print(v,k)
