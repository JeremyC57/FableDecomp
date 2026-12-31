"""ehconf.py KIT FOLDER [write]: HAND lines of a parent row that say another new name than one of its unwind rows for one old name (leafeq --eh reads both: 'two new names').
Where the parent's own section does not refer to the old name in HEAD's object (it stands in its unwind code only), the parent's line goes (write)."""
import os,sys,re,glob,subprocess
L=os.environ['L']; W=os.environ['W']; KT=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.path[:0]=[KT,os.path.dirname(KT)]
import leafeq_eh as E
from objeq_rename import N
K,F=sys.argv[1:3]; p=L+'/k/%s/HAND.tsv'%K; ls=open(p).read().splitlines(); H=glob.glob(L+'/v12/one03/kt/head_*')[0]+'/rebuild/'
Q={}
for l in ls[1:]:
    q=l.split('\t')
    if len(q)>3 and q[1]!=q[2]: Q.setdefault(q[0],{})[q[1]]=(q[2],q[3],l)
selfs={q[0]:q[1] for q in (l.split('\t') for l in open(H+'oracles/self_symbols.tsv',encoding='utf-8')) if len(q)>1}
drop=set()
for u in [x for x in Q if x.startswith('01')]:
    t=open(glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(u[:2],u[2:4],u))[0],encoding='latin-1').read(); m=re.findall(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t); P=m[-1]
    for x,(y,tg,l) in Q[u].items():
        if x in Q.get(P,{}) and Q[P][x][0]!=y:
            o=L+'/v12/%s/obj_old/%s.obj'%(F,P); hl=next((q.split('\t')[1] for q in ls if q.split('\t')[0]==P and q.split('\t')[3:4]==[P]),'') or selfs.get(P,'')
            s=E.Side(o,N(hl),{},set()); own=[n for b in getattr(s,'body',[]) if b[0]!='.text$x' for _,_,n in b[4]]; use=N(x) in own or bool(s.bad)
            print(u,'parent',P,x[:50],'| parent ->',Q[P][x][0][:70],Q[P][x][1],'| row ->',y[:70],tg,'| in the own section' if use else '| unwind code only',s.bad[:1])
            if not use and Q[P][x][1]=='-': drop.add(Q[P][x][2])
print(K,'lines to drop',len(drop))
if sys.argv[3:]==['write'] and drop:
    open(L+'/pm/%s.HAND.conf'%K,'w').write('\n'.join(ls)+'\n'); open(p,'w').write('\n'.join(l for l in ls if l not in drop)+'\n')
