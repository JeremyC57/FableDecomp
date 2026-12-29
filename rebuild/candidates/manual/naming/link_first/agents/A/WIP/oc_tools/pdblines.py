"""pdblines.py PDB OBJECT-part : functions' source lines from the C11 line tables of a debug PDB (file, first line, last line per code offset)"""
import struct,sys
class P:
    def __init__(s,p):
        s.f=open(p,'rb'); h=s.f.read(60); assert h[:24]==b'Microsoft C/C++ MSF 7.00',h[:40]
        s.bs,_,s.n,s.dl,_,s.bm=struct.unpack_from('<6I',h,32)
        k=(s.dl+s.bs-1)//s.bs; m=(k*4+s.bs-1)//s.bs; pg=[]
        s.f.seek(s.bm*s.bs); pg=struct.unpack('<%dI'%k,s.f.read(k*4)); d=b''.join(s.pg(x) for x in pg)[:s.dl]
        c=struct.unpack_from('<I',d)[0]; z=struct.unpack_from('<%dI'%c,d,4); o=4+4*c; s.st=[]
        for q in z:
            if q==0xffffffff:q=0
            b=(q+s.bs-1)//s.bs; s.st.append((q,struct.unpack_from('<%dI'%b,d,o))); o+=4*b
    def pg(s,x): s.f.seek(x*s.bs); return s.f.read(s.bs)
    def stream(s,i): q,b=s.st[i]; return b''.join(s.pg(x) for x in b)[:q]
    def mods(s):
        d=s.stream(3); ms=struct.unpack_from('<I',d,24)[0]; o=64; e=64+ms
        while o<e:
            sn=struct.unpack_from('<H',d,o+34)[0]; sy,c11,c13=struct.unpack_from('<3I',d,o+36); q=o+64; z=d.index(b'\0',q); nm=d[q:z].decode('latin1'); z2=d.index(b'\0',z+1); o=(z2+4)&~3
            yield nm,sn,sy,c11,c13
def lines(b):
    cf,cs=struct.unpack_from('<2H',b); out=[]
    for bf in struct.unpack_from('<%dI'%cf,b,4):
        n,_=struct.unpack_from('<2H',b,bf); bl=struct.unpack_from('<%dI'%n,b,bf+4); q=bf+4+12*n; L=b[q]; nm=b[q+1:q+1+L].split(b'\0')[0].decode('latin1')
        for x in bl:
            sg,c=struct.unpack_from('<2H',b,x); of=struct.unpack_from('<%dI'%c,b,x+4); ln=struct.unpack_from('<%dH'%c,b,x+4+4*c); out+= [(sg,o,l,nm) for o,l in zip(of,ln)]
    return sorted(out)
if __name__=='__main__':
    p=P(sys.argv[1]); M=list(p.mods()); print(len(M),'modules, C11',sum(1 for m in M if m[3]),'C13',sum(1 for m in M if m[4]))
    for nm,sn,sy,a,c in M:
        if len(sys.argv)>2 and sys.argv[2].lower() in nm.lower(): print(nm,sn,sy,a,c); 
