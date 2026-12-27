"""own.py ADDR...: own function of obj/ADDR.obj against Fable.exe: bytes with masked relocations, and every bound reference"""
import os,sys,re
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from neqx import read
import cmpx
t,u=bind(); D=os.environ['L']+'/v12/ct/try/own/'; SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); SS.setdefault(q[0],q[1])
for a in sys.argv[1:]:
    if not os.path.exists(D+"obj/%s.obj"%a): print(a,"NOOBJ"); continue
    o=D+'obj/%s.obj'%a; S,Y=read(o); c=[y for y in Y if y[2]>0 and y[3] in(2,3) and S[y[2]][0].startswith('.text') and not y[0].startswith(('.text','$'))]
    m=re.search(r'^// Leaf: *(\S+)',open(D+'src/%s.cpp'%a,encoding='latin-1').read(),re.M); lf=m[1] if m else SS.get(a,'?')
    e=[y for y in c if y[0]==lf] or [y for y in c if y[0]==SS.get(a)] or [y for y in c if y[0].startswith(lf)]
    if not e: print(a,'NOLEAF',lf); continue
    y=e[0]; x=cmpx.cmpr(a,o,y[0]); bad=[]
    for k,sn,ty in S[y[2]][2]:
        k-=y[1]
        if k<0: continue
        v=dw(int(a,16)+k); v=(v+int(a,16)+k+4)&0xffffffff if ty==20 else v
        if sn in t and '%08x'%v not in t[sn] and not sn.startswith(('??_C','$')): bad.append('%08x %s'%(v,sn[:90]))
    print(a,x,bad,y[0][:90])
