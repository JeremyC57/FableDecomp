# objsyms.py OBJ [substr] : external defined code symbols of a COFF obj
import sys,struct
d=open(sys.argv[1],'rb').read(); sub=sys.argv[2] if len(sys.argv)>2 else ''
ns=struct.unpack_from('<H',d,2)[0]; ps,nsym=struct.unpack_from('<II',d,8)
st=ps+18*nsym
i=0
while i<nsym:
    o=ps+18*i; nm=d[o:o+8]; val,sec,typ,cls,aux=struct.unpack_from('<IhHBB',d,o+8)
    if nm[:4]==b'\0\0\0\0':
        off=struct.unpack_from('<I',nm,4)[0]; e=d.index(b'\0',st+off); name=d[st+off:e].decode()
    else: name=nm.rstrip(b'\0').decode()
    if cls==2 and sec>0 and typ==0x20 and sub in name: print(name)
    i+=1+aux
