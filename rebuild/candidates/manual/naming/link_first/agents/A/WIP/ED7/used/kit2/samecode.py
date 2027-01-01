"""samecode.py A.obj B.obj : 0 if every code section has the same bytes (the variant changed nothing)"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
f=lambda p: (lambda o: sorted((n,bytes(o.code(n)[0])) for n in o.fn))(Ob(p)); sys.exit(f(A[0])!=f(A[1]))
