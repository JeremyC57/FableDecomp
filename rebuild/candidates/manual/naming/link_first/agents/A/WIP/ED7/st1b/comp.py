import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
print(comp(A[0],A[1:],A[0]+'/../on',fl={a:[] for a in A[1:]}) or 'compiled %d'%len(A[1:]))
