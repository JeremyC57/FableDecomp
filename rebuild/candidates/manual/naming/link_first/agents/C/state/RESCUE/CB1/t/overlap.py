"""overlap.py FOLDER: rows of v12/FOLDER/all.lst that a waiting kit of mine has too (folders in WAIT); prints only those"""
import os,sys
L=os.environ['L']+'/v12/'; WAIT=['m3','m5','tr','o7','o8','q2','tk']; r=lambda f:set(open(L+f+'/all.lst').read().split()); a=r(sys.argv[1])
for w in WAIT:
    if w!=sys.argv[1]:
        for x in sorted(a&r(w)): print(x,w)
