"""copy.py: every function body the draft objects bring besides their own, against its row's bytes in Fable.exe (relocations masked)"""
import os,sys,re,glob
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from neqx import read
import cmpx
t,u=bind(); D=os.environ['L']+'/v12/sh/'; R={}
for o in sorted(glob.glob(D+'obj/0*.obj')):
    S,Y=read(o)
    for y in Y:
        if y[2]>0 and y[3] in (2,3) and S[y[2]][0].startswith('.text') and not y[0].startswith(('.text','$')):
            a=sorted(t.get(y[0],()))
            if len(a)!=1: R.setdefault((y[0],','.join(a) or '-', 'no address'),[]).append(os.path.basename(o)[:8]); continue
            r=cmpx.cmpr(a[0],o,y[0]); R.setdefault((y[0],a[0],str(r)),[]).append(os.path.basename(o)[:8])
for k in sorted(R,key=lambda k:(k[2].startswith("('EQUAL"),k)): print(k[1],k[2],k[0][:120],len(R[k]),' '.join(R[k][:4]))
