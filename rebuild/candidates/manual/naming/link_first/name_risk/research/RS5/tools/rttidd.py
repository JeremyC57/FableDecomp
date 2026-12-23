import sys; A_=sys.argv[1:]; sys.argv=sys.argv[:1]
from sharedprove import *
import cppname as P
for a,(n,e,k) in sorted(R.items()):
    if k!='DD' or 'RTTI' not in e or who(a).startswith('B:') or a in HOT: continue
    c=M.member(n)[2]; full=P.nm(c); base=c[0]; out=c[-1]
    H=[h for h in ('%s_%s.h'%(c[-1],c[0]) if len(c)>1 else '', c[0]+'.h', out+'.h') if h and os.path.exists(W+'/rebuild/include/engine/'+h)]
    d=calls(a)[0]; sib=[]
    # landed rows that build this class (their preamble knows the header's options)
    res=[]
    for h in H[:1]+['']:
        if not h: 
            continue
        for v,body in (('dtor','void E(%s* p) { p->%s::~%s(); }'%(full,full,base)),('copy','void E(void* w,const %s& o) { new (w) %s(o); }'%(full,full)),('default','void E(void* w) { new (w) %s; }'%full)):
            t='// Leaf: %s\n#include "engine/%s"\n#include <new>\nnamespace {\n%s\n}\n'%(n,h,body)
            r=finish(a,n,t,'RTTI','deleting destructor from the shared header'); res.append((v,r[:110]))
            if r.startswith('equal'): break
    print(a,n,H[:2],'calls',d,selfn.get(d,'')[:40],res)
proof.save()
