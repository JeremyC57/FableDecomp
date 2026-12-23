import sys; sys.argv=sys.argv[:1]
from iptr2 import *
import pickle,difflib,time
PF=ME+'/work/proven_iptr.pkl'; Q={}
P=plan(); os.makedirs(ME+'/patches',exist_ok=True)
for n,a in enumerate(sorted(P)):
    if who(a).startswith('B:') or a in HOT: Q[a]=('B','',{},[]); continue
    try: r=check2(a,P[a],'iptr')
    except (KeyError,OSError,ValueError) as e: r=('hand','%s %s'%(type(e).__name__,e),{},[])
    # retail compare of the row's own function
    own=''
    if r[0]=='auto':
        o=L.Obj(open(ME+'/work/cc/iptr/%s.obj'%a,'rb').read()); import copies; copies._o['new']=o
        nn=selfn[a] if func(o,selfn[a]) else r[2].get(selfn[a],selfn[a]); own=copies.cmp('new',nn,int(a,16))[0]
        T=open(src[a],encoding='utf-8').read(); t=slots(make(a,P[a]))
        open(ME+'/patches/%s.iptr.diff'%a,'w').write(''.join(difflib.unified_diff(T.splitlines(1),t.splitlines(1),'a/'+os.path.relpath(src[a],W),'b/'+os.path.relpath(src[a],W))))
    Q[a]=r+(own,)
    if n%20==0: pickle.dump(Q,open(PF,'wb'))
pickle.dump(Q,open(PF,'wb')); print(collections.Counter(v[0] for v in Q.values()),collections.Counter((v[4] if len(v)>4 else '')[:9] for v in Q.values()))
