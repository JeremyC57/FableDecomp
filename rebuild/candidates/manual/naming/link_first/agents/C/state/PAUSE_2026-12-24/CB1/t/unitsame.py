# unitsame.py: every named code section of a thin row's object (kit) against the object of its unit at HEAD: same names, same bytes?
import sys,os,struct,hashlib
sys.path.insert(0,os.environ['L']+'/t'); from lib import *
def secs(p):
    b=open(p,'rb').read(); n,_,ps,ns,oh=struct.unpack_from('<HIIIH',b,2); st=ps+18*ns; S=[]
    for i in range(n):
        o=20+oh+40*i; sz,pr,rl=struct.unpack_from('<III',b,o+16); nr=struct.unpack_from('<H',b,o+32)[0]; ch=struct.unpack_from('<I',b,o+36)[0]
        S.append((sz,pr,rl,nr,ch))
    def nm(i):
        o=ps+18*i
        return b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0] if b[o:o+4]==b'\0'*4 else b[o:o+8].rstrip(b'\0')
    D={}; i=0
    while i<ns:
        o=ps+18*i; v,s,t,c,x=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and t==0x20 and S[s-1][4]&0x20:
            sz,pr,rl,nr,ch=S[s-1]; R=[(struct.unpack_from('<I',b,rl+10*k)[0],nm(struct.unpack_from('<I',b,rl+10*k+4)[0])) for k in range(nr)]
            sel=0
            D[nm(i).decode()]=(v,b[pr:pr+sz],tuple(R))
        i+=1+x
    return D
o=os.environ['L']+'/out/C_ATEXIT_1/_work/obj/'; U={}
for l in open(os.environ['L']+'/v10/unitobj/list'):
    a,u=l.split()
    if u not in U: p=os.environ['L']+'/v10/unitobj/%s.obj'%u; cc(src(u),p,flags(u)); U[u]=secs(p)
    n=secs(o+a+'.new.obj'); h=U[u]; print(a,u,'functions unit %d, row %d, only in one %d, other bytes or names %d'%(len(h),len(n),len(set(h)^set(n)),sum(h[k]!=n[k] for k in h if k in n)))
print(); seen=set()
for l in open(os.environ['L']+'/v10/unitobj/list'):
    a,u=l.split()
    if u in seen: continue
    seen.add(u); n=secs(o+a+'.new.obj'); h=U[u]
    for k in h:
        if h[k]!=n[k]: print(u,k[:50],'bytes',h[k][1]==n[k][1],[(x[1],y[1]) for x,y in zip(h[k][2],n[k][2]) if x!=y][:3])
