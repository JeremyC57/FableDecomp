# whoref.py OBJ SUBSTR : which COMDAT sections (by their defined symbol) hold relocations to symbols containing SUBSTR
import sys,struct
d=open(sys.argv[1],'rb').read(); sub=sys.argv[2]
ns,=struct.unpack_from('<H',d,2); ps,nsym=struct.unpack_from('<II',d,8); oh,=struct.unpack_from('<H',d,16)
st=ps+18*nsym
syms=[];i=0
while i<nsym:
    o=ps+18*i; nm=d[o:o+8]; val,sec,typ,cls,aux=struct.unpack_from('<IhHBB',d,o+8)
    name=(d[st+struct.unpack_from('<I',nm,4)[0]:d.index(b'\0',st+struct.unpack_from('<I',nm,4)[0])].decode() if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0').decode())
    syms.append((name,sec,cls,typ)); 
    for _ in range(aux): syms.append(None)
    i+=1+aux
secname={}
for s in syms:
    if s and s[2]==2 and s[1]>0 and s[3]==0x20: secname.setdefault(s[1],s[0])
for k in range(ns):
    o=20+oh+40*k; rp,=struct.unpack_from('<I',d,o+24); nr,=struct.unpack_from('<H',d,o+32)
    for r in range(nr):
        va,si,t=struct.unpack_from('<IIH',d,rp+10*r)
        s=syms[si]
        if s and sub in s[0]: print('sec %d (%s) -> %s'%(k+1,secname.get(k+1,'?')[:110],s[0][:80]))
