# objdiff.py HEAD.obj KIT.obj : function COMDATs / code symbols that differ (strong = selection 1 or no COMDAT); undefined externals that differ
import struct,sys,re
def rd(p):
    d=open(p,'rb').read(); ns,_,so,n,os_=struct.unpack_from('<HIIIH',d,2); st=so+n*18
    nm=lambda b:(d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0] if b[:4]==b'\0'*4 else b.rstrip(b'\0')).decode()
    S=[]
    for i in range(ns):
        o=20+os_+40*i; sz,rp,ro=struct.unpack_from('<III',d,o+16); nr=struct.unpack_from('<H',d,o+32)[0]; fl=struct.unpack_from('<I',d,o+36)[0]; S.append((sz,rp,ro,nr,fl))
    Y=[];i=0
    while i<n:
        b=d[so+18*i:so+18*i+18]; v,sec,ty,cl,ax=struct.unpack('<IhHBB',b[8:]); Y.append((nm(b[:8]),v,sec,ty,cl,d[so+18*(i+1):so+18*(i+1)+18] if ax else b'')); Y+= [None]*ax; i+=1+ax
    sel={}
    for y in Y:
        if y and y[4]==3 and y[5] and y[2]>0 and y[1]==0 and y[2] not in sel: sel[y[2]]=y[5][14]
    F={};U=set()
    for y in Y:
        if not y: continue
        if y[4]==2 and y[2]==0: U.add(y[0])
        if y[2]>0 and y[4] in(2,3) and y[3]==0x20 and S[y[2]-1][4]&0x20:
            sz,rp,ro,nr,fl=S[y[2]-1]; r=[struct.unpack_from('<IIH',d,ro+10*k) for k in range(nr)]
            rel=tuple((a,re.sub(r'\$S?G?L?\d+','$',Y[s][0]),t) for a,s,t in r); F[y[0]]=(sel.get(y[2],0) if fl&0x1000 else 0,d[rp:rp+sz],rel)
    return F,U
(a,ua),(b,ub)=rd(sys.argv[1]),rd(sys.argv[2])
st=lambda x:'strong' if x[0] in(0,1) else 'pickany'
for s in sorted(set(b)-set(a)): print('  NEW ',st(b[s]),len(b[s][1]),s[:150])
for s in sorted(set(a)-set(b)): print('  GONE',st(a[s]),len(a[s][1]),s[:150])
for s in sorted(set(a)&set(b)):
    if a[s][0]!=b[s][0]: print('  SEL ',a[s][0],b[s][0],s[:150])
    if a[s][1]!=b[s][1]: print('  BYTES',len(a[s][1]),len(b[s][1]),s[:150])
    elif a[s][2]!=b[s][2]: print('  REL ',s[:90],[(x[1][:110],y[1][:110]) for x,y in zip(a[s][2],b[s][2]) if x!=y])
for s in sorted(ub-ua): print('  UND+',s[:150])
for s in sorted(ua-ub): print('  UND-',s[:150])
