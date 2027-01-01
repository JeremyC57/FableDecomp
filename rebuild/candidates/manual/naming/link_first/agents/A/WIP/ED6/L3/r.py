"""r.py DIR SYMSUBSTR : functions of DIR's objects that refer to or define SYMSUBSTR"""
import os,sys,glob
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
for p in sorted(glob.glob(A[1]+'/on/obj/*.obj')):
    F=funcs(p)
    for k,v in F.items():
        if A[2] in k: print(p[-12:-4],'DEF',v[0],len(v[1]),k[:150])
        for o,r in v[2]:
            if A[2] in r: print(p[-12:-4],'sel%d'%v[0],k[:70],hex(o),r[:150])
