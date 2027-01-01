"""headuse.py OUT ADDR.. -- ROW.. : compiles the rows from the tree as it stands into OUT (1 job; kept objects are reused) and prints what their own functions call each address; '(self)' = the row defines it"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
o=sys.argv[1]; i=sys.argv.index('--'); A={int(x,16):x for x in sys.argv[2:i]}; rows=sys.argv[i+1:]; os.makedirs(o,exist_ok=True)
comp(None,[a for a in rows if not os.path.exists(o+'/%s.obj'%a)],o,1)
for a in rows:
    p=o+'/%s.obj'%a
    if not os.path.exists(p): continue
    w=own(p,a); r=sorted({(A[q[2]],q[1]) for x in w for q in x[3] if q[2] in A}|{(A[int(a,16)],x[0]+' (self)') for x in w if int(a,16) in A})
    print(a,'NOT EQUAL' if not w else '',*['%s %s'%x for x in r],sep='  ')
