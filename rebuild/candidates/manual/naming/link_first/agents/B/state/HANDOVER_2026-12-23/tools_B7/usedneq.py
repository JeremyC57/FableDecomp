# usedneq.py OBJ ONE_OUT [SELF] : copies one.py reports as differing (NEQ), with who refers to them in the object (any function, not only the row)
import sys
src=open('LANEROOT/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
F,_=rd(sys.argv[1])
for l in open(sys.argv[2]):
    q=l.split()
    if len(q)>7 and q[1]=='NEQ':
        n=[x for x in F if x.startswith(q[-1])]
        for s in n:
            r=[m[:70] for m in F if m!=s and any(z[1]==s for z in F[m][2])]; print(q[2],q[4],q[5],q[6],q[7],s[:110],'<-',len(r),r[:4])
