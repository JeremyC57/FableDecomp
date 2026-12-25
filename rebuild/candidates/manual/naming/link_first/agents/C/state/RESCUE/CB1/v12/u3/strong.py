"""strong.py LST: strong functions beside the own one in obj/ROW.obj, and whether HEAD's object has them too; also the names that several rows define strongly"""
import os,sys,struct,collections
sys.path.insert(0,os.environ['L']+'/t')
D=os.environ['L']+'/v12/u3/'
def strong(o):
    d=open(o,'rb').read(); ns,_,sp,n=struct.unpack_from('<HIII',d,2); st=sp+18*n; out={}; sel={}; i=0; Y=[]
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; z,off=struct.unpack_from('<II',r,0); nm=(d[st+off:d.index(b'\0',st+off)] if z==0 else r[:8].rstrip(b'\0')).decode('latin-1')
        v,s,t,c,a=struct.unpack_from('<IhHBB',r,8)
        if c==3 and a and v==0 and s>0 and s not in sel: x=d[sp+18*(i+1):sp+18*(i+2)]; sel[s]=x[14]
        Y.append((nm,s,t,c)); i+=1+a
    H=[struct.unpack_from('<8sIIIIIIHHI',d,20+40*k) for k in range(ns)]
    return {nm for nm,s,t,c in Y if c==2 and s>0 and H[s-1][9]&0x20 and (not H[s-1][9]&0x1000 or sel.get(s)==1)}
A=collections.defaultdict(list)
for a in open(sys.argv[1]).read().split():
    lf=[l.split(':',1)[1].strip() for l in open(D+'src/%s.cpp'%a,encoding='latin-1') if l.startswith('// Leaf:')][0]
    n=strong(D+'obj/%s.obj'%a); o=strong(D+'obj_old/%s.obj'%a) if os.path.exists(D+'obj_old/%s.obj'%a) else set()
    for x in n:
        A[x].append(a)
        if x!=lf: print(a,'NEW ' if x not in o else 'old ',x)
for x,r in A.items():
    if len(r)>1: print('MULTI',x,*r)
