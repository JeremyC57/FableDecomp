# class tables an object writes, slot by slot against Fable.exe: vt.py OBJ [CLASS]
import sys,os; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
b=open(A[0],'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; Y={}; V=[]; i=0
while i<nn:
    q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8); x=b[q:q+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); Y[i]=n
    if n.startswith('??_7') and sc>0: V.append((n,sc,v))
    i+=1+ax
for n,sc,v in V:
    if len(A)>1 and A[1] not in n: continue
    h=20+oh+40*(sc-1); sz,_,rp,_,nr=struct.unpack_from('<IIIIH',b,h+16); R=sorted((struct.unpack_from('<I',b,rp+10*k)[0],Y[struct.unpack_from('<I',b,rp+10*k+4)[0]]) for k in range(nr))
    H=sorted(T.get(ah(n),())); print(n,'slots',(sz-v)//4,'home',H)
    for a in H[:1]:
        D=rd(int(a,16),sz-v)
        for o,f in R:
            if o<v: continue
            r='%08x'%struct.unpack_from('<I',D,o-v)[0]; h2=T.get(ah(f),()); ok=r in h2
            if not ok: print('  slot',(o-v)//4,f[:80],sorted(h2),'exe',r)
