import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
import show
def body(o,n):
    k=show.obj; show.obj=lambda a:o; r=show.dis('x',n); show.obj=k; return r
# copies with an address of their own in the trial objects, against the objects of their homes
for a in ('0066ccc0','00a148d0','00df5c90','00436fb0','007d2260','004f932c','00b67ec0'):
    B,_=syms(Q+a+'.obj'); old,_=syms(obj(a))
    for z,v in B.items():
        h=ADDR(z)
        if not h or z==H(S1.get(a,'')) or h==a or h not in CAT: continue
        G,_=syms(obj(h)); print(a,z[:95],h,'equal' if G.get(z)==v else 'not in the home object' if z not in G else 'DIFFERS','(as before)' if old.get(z)==v else '(new)')
n=next(x for x in OWN('00a148d0') if x.startswith('??0CAsync')); A,_=syms(obj('00a148d0')); B,_=syms(Q+'00a148d0.obj'); print('00a148d0 own',A[H(n)]==B[H(n)])
print('\n'.join(body(Q+'004f932c.obj',T['004f932c'][1])))
m='#pragma optimize("s", on)\n#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY\n#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX\n#define FABLE_RETAIL_STLP_MAP_COPY_CTOR_BODY\n#include "fable_compiler.h"\n#include "engine/NUISystem_CUIState.h"\n#include "stlport/fable_map.h"\n'
print(R('0053cef6')[-900:]); print([x[:200] for x in OWN('0053cef6') if x[0]=='?'])
