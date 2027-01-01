"""rel.py OBJ SUB : calls of the functions whose name contains SUB"""
import os,sys
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
F=funcs(A[1])
for k,(s,b,R) in F.items():
    if all(x in k for x in A[2:]): print(len(b),k[:150]); [print('     %x'%o,n[:150]) for o,n in R]
