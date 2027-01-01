"""comp2.py STAGE|- OUT ROW.. : compile with the catalog's own flags ('-' = the tree's text)"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
print(A[2:],[flags(a) for a in A[2:]],comp(None if A[0]=='-' else A[0],A[2:],A[1]) or 'compiled')
