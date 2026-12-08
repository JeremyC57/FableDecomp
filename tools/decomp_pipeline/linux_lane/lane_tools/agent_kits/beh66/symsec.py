# symsec.py <obj> <sym>: print sha1 of the section defining sym, its size, and its relocations (offset symbol)
import sys,struct,hashlib
d=open(sys.argv[1],'rb').read(); want=sys.argv[2]
ns=struct.unpack_from('<H',d,2)[0]; symp,nsym=struct.unpack_from('<II',d,8); oh=struct.unpack_from('<H',d,16)[0]
strt=symp+nsym*18
def nm(off):
    n=d[off:off+8]
    if n[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',n,4)[0]; e=d.index(b'\0',strt+o); return d[strt+o:e].decode()
    return n.rstrip(b'\0').decode()
syms=[];i=0
while i<nsym:
    o=symp+i*18; syms.append((nm(o),struct.unpack_from('<h',d,o+12)[0])); aux=d[o+17]
    syms+=[None]*aux; i+=1+aux
sec=[s for s in syms if s and s[0]==want][0][1]
so=20+oh+40*(sec-1); size,ptr,rel,_,nrel=struct.unpack_from('<IIIIH',d,so+16)
b=d[ptr:ptr+size]; rs=[(struct.unpack_from('<I',d,rel+10*k)[0],syms[struct.unpack_from('<I',d,rel+10*k+4)[0]][0]) for k in range(nrel)]
print(size,hashlib.sha1(b).hexdigest()[:12]); [print(' ',hex(o),s) for o,s in rs]
