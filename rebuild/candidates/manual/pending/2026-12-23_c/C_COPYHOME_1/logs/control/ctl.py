"""control for the jump-only copy: emu_valid.py makes no mistake of its own in it (its one instruction is the jump), so two wrong copies are made here:
'ret' in place of the jump, and the jump to another function of the object's symbol table."""
import sys,struct
src,out,sym,other=sys.argv[1:5]
d=bytearray(open(src,'rb').read()); _,ns,_,sp,n,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+18*n
def nm(o):
    r=bytes(d[o:o+8]); return (bytes(d[st+struct.unpack_from('<I',r,4)[0]:]).split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r.rstrip(b'\0')).decode('latin1')
i=0; T={}
while i<n:
    o=sp+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',d,o+8); T.setdefault(nm(o),(i,sc,cl)); i+=1+na
k=T[sym][1]; h=20+op+40*(k-1); size,raw,rel=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]
print('section',k,'bytes',bytes(d[raw:raw+size]).hex(),'relocs',nr,[struct.unpack_from('<IIH',d,rel+10*j) for j in range(nr)])
if other=='ret': d[raw]=0xc3; 
else: struct.pack_into('<I',d,rel+4,T[other][0]); print('target now',other)
open(out,'wb').write(d)
