# xconf.py FOLDER LST: names of one row's unwind code that map to two different new names
import sys,os
sys.argv=[sys.argv[0]]+sys.argv[1:]
exec(open(os.environ['L']+'/t/xhand.py').read().split('O,N,H,LST')[0])
F,LST=sys.argv[1:3]
import re
for a in open(LST).read().split():
    try: so,o=load(F+'/obj_old/%s.obj'%a); sn,n=load(F+'/obj/%s.obj'%a)
    except FileNotFoundError: continue
    A={s:[x[0] for x in rel] for s,(na,rel) in enumerate(o) if na=='.text$x'}; B={s:[x[0] for x in rel] for s,(na,rel) in enumerate(n) if na=='.text$x'}
    m={}
    if [len(v) for v in A.values()]!=[len(v) for v in B.values()]: continue
    for x,y in zip(A.values(),B.values()):
        for p,q in zip(x,y):
            if not p.startswith(('__eh','$')): m.setdefault(p,set()).add(q)
    for p,q in m.items():
        if len(q)>1: print(a,p,sorted(q))
