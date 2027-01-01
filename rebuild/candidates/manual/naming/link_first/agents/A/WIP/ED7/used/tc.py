"""tc.py STAGE ROW[+flag..].. : compile trial sources of the stage to STAGE/on ; row+/Gr adds a flag"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
assert A and os.path.isdir(A[0]) and os.path.abspath(A[0])!='/', 'tc.py: first argument must be an existing stage folder'
fl={q.split('+')[0]:flags(q.split('+')[0])+q.split('+')[1:] for q in A[1:] if '+' in q}
print(comp(A[0],[q.split('+')[0] for q in A[1:]],A[0]+'/on',fl=fl) or 'compiled')
