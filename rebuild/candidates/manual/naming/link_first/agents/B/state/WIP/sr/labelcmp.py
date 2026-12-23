# labelcmp.py <symbol> a.obj b.obj : compare a COMDAT section; $L labels by (own section?, offset, class), all other relocation targets by name
import struct,sys
def rd(p,w):
    d=open(p,'rb').read(); _,ns,_,sp,n,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+n*18
    def nm(o):
        r=d[o:o+8]
        if r[:4]==b'\0\0\0\0':
            f=struct.unpack_from('<I',r,4)[0]; return d[st+f:d.index(b'\0',st+f)].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    S={};h=None;i=0;sel={}
    while i<n:
        o=sp+i*18; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); S[i]=(nm(o),v,s,c)
        if c==3 and a and v==0 and s>0 and nm(o).startswith('.'): sel.setdefault(s,d[o+32])
        if nm(o)==w and s>0 and c==2: h=s
        i+=1+a
    x=struct.unpack_from('<8sIIIIIIHHI',d,20+op+(h-1)*40); raw=d[x[4]:x[4]+x[3]]; out=[];lab=[]
    for k in range(x[7]):
        va,si,ty=struct.unpack_from('<IIH',d,x[5]+10*k); m,v,s,c=S[si]
        if m.startswith('$L'): lab.append((m,hex(v),s==h)); out.append((va,ty,'LABEL',s==h,v,c))
        else: out.append((va,ty,m))
    return sel.get(h),raw,out,lab
w,a,b=sys.argv[1:4]; A,B=rd(a,w),rd(b,w)
print('selection',A[0],B[0],'size',len(A[1]),len(B[1]),'bytes equal',A[1]==B[1],'relocs',len(A[2]),len(B[2]),'equal with labels by offset',A[2]==B[2]); print(A[3]); print(B[3])
