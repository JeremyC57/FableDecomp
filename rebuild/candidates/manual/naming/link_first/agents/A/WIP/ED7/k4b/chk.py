"""chk.py OBJ ADDR=REGEX ... : the functions of an object; each that matches REGEX is compared with Fable.exe at ADDR"""
import os,sys,re; A=sys.argv[1:]; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
import copies7 as Z7; from lib7 import funcs
F=funcs(A[0])
for n,v in F.items():
    r=[a for a in A[1:] if re.search(a.split('=',1)[1],n)]
    print(' ','pick-any' if v[0]==2 else 'strong  ',len(v[1]),n[:110],*('| %s %s'%(a[:8],Z7.eq(v[1],v[2],int(a[:8],16)) or 'EQUAL') for a in r))
