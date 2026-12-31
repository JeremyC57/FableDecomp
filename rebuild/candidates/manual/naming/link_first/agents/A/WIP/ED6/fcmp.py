"""fcmp.py OBJ1 OBJ2 : functions of two objects (selection, size), those that differ; fcmp.f(path) = name -> (selection,size,bytes,relocs)"""
import struct,sys
def f(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; se={}; d={}; S={}
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8); nm=nm.decode('latin1'); S[i]=nm
        if c==3 and a and v==0 and s>0 and nm[:1]=='.': se[s]=b[o+32] if struct.unpack_from('<I',b,20+oh+40*(s-1)+36)[0]&0x1000 else 0
        elif c==2 and s>0 and ty==0x20: d[nm]=s
        i+=1+a
    R={}
    for nm,s in d.items():
        z,rp,rl,_,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); R[nm]=(se.get(s,0),z,b[rp:rp+z],[(struct.unpack_from('<I',b,rl+10*k)[0],S[struct.unpack_from('<I',b,rl+10*k+4)[0]]) for k in range(nr)])
    return R
if __name__=='__main__':
    h,n=f(sys.argv[1]),f(sys.argv[2]); print('changed',[(k[:75],h.get(k,())[:2],n.get(k,())[:2]) for k in sorted(set(h)|set(n)) if h.get(k)!=n.get(k)])
