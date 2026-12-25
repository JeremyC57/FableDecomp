# cutkit.py STEP KIT LIST [headers]: kit files C_KIT from ne4/STEP for the rows of LIST; patch from v12/STEP/orig (before) and blt (now); `headers` = the include files go in here
import os,sys,re,subprocess
L=os.environ['L']; st,k,lst=sys.argv[1:4]; hd='headers' in sys.argv; I=L+'/ne4/%s/'%st; Q=L+'/v12/%s/'%st; R=set(open(lst).read().split()); N='C_'+k; K=L+'/k/%s/'%N; os.makedirs(K,exist_ok=True)
r=lambda f:[l.split('\t') for l in open(I+f,encoding='utf-8').read().splitlines()]
fun=dict((l.split()+['-'])[:2] for l in open(I+'funclets.tsv')) if os.path.exists(I+'funclets.tsv') else {}
H=r('HAND.tsv'); own={}
for a,o,n,t in H[1:]:
    if a[:2]=='00' and t==a: own[n]=a
out=[]
for a,o,n,t in H[1:]:
    if a in R: out.append((a,o,n,own.get(n,t) if a[:2]=='01' and t==a else t))
if 'keephand' not in sys.argv: open(K+'HAND.tsv','w').write('\t'.join(H[0])+'\n'+''.join('\t'.join(x)+'\n' for x in out))
f=[x for x in os.listdir(I) if x.startswith('NE3_') and x.endswith('.tsv')][0]; T=r(f)
open(K+'KIT.tsv','w').write('\t'.join(T[0])+'\n'+''.join('\t'.join([q[0],N,'respell']+q[3:])+'\n' for q in T[1:] if q[0] in R and q[0][:2]=='00'))
D=r('DESCRIPTIVE.tsv'); open(K+'DESCRIPTIVE.tsv','w').write('\n'.join('\t'.join(q) for i,q in enumerate(D) if i==0 or q[1] in R)+'\n')
leaf={a:n for a,o,n,t in H[1:] if t==a}; lab={q[0]:q[2] for q in r('LABELS.tsv')[1:]}; o=[]
for q in r('MANIFEST_RELABEL.tsv')[1:]:
    if q[0] in R: o.append('\t'.join((q[0],q[1],q[2],lab[q[0]]+'; the compiled name of the row is '+leaf[q[0]])))
for q in r('CATALOG_EDITS.tsv')[1:]:
    if q[0] in R and q[1] in('CompilerFlags','PassPattern'): o.append('\t'.join((q[0],{'CompilerFlags':'=flags','PassPattern':'=pattern'}[q[1]],q[2],q[3])))
open(L+'/k/%s.spec.tsv'%N,'w').write('\n'.join(sorted(o))+'\n')
G=Q+'g_'+k; F=[]
for l in open(L+'/k/C_%s.patch.all'%st):
    if l.startswith('diff --git '):
        p=l.split(' b/')[1].strip(); m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)
        if (m and m[1] in R) or (not m and hd): F.append(p)
subprocess.run(['rm','-rf',G]); os.makedirs(G); g=lambda *c:subprocess.run(['git','-C',G,*c],capture_output=True,text=True)
g('init','-q','.'); g('config','core.autocrlf','false')
def put(root,p):
    if os.path.exists(root+p): os.makedirs(os.path.dirname(G+'/'+p),exist_ok=True); open(G+'/'+p,'wb').write(open(root+p,'rb').read())
for p in F: put(Q+'orig/',p)
g('add','-A'); g('-c','user.name=x','-c','user.email=x@x','commit','-qm','a','--allow-empty')
O=['BANK_LISTS_1','ATMOS_1','EVENT_LISTS_1','ATMOS_2','BANK_CLASS_1','SYSTEM_LIST_1','REGISTRY_1','SYSTEM_INIT_1','ITEM_TABLE_3']
for p in F:   # a later step that is merged into blt already: its orig folder holds this step's text
    q=[s for s in O[O.index(st)+1:] if os.path.exists(L+'/v12/%s/orig/'%s+p)]; put(L+('/v12/%s/orig/'%q[0] if q else '/blt/'),p)
    if q: print('from',q[0],p)
g('add','-A'); d=subprocess.run(['git','-C',G,'diff','--cached','--binary'],capture_output=True).stdout; open(L+'/k/%s.patch'%N,'wb').write(d); subprocess.run(['rm','-rf',G])
print(N,'rows',len(R),'hand',len(out),'kit',len(T)-1,'patch files',d.count(b'\ndiff --git ')+1,'spec',len(o),'targets -:',[x for x in out if x[3]=='-' and '__eh' not in x[1]][:8])
