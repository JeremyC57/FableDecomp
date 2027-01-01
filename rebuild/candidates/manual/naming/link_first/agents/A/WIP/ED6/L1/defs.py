"""defs.py SUBSTR OBJ.. : symbols holding SUBSTR, defined or referenced"""
import sys,struct
w=sys.argv[1].encode()
for p in sys.argv[2:]:
    d=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=symp+nsym*18;i=0;out=[]
    while i<nsym:
        o=symp+i*18; v,sec,t,c,n=struct.unpack_from('<IhHBB',d,o+8); r=d[o:o+8]
        nm=d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r.rstrip(b'\0')
        if w in nm: out.append((nm.decode('latin1')[:70],'def' if sec>0 else 'ref'))
        i+=1+n
    print(p[-12:-4],out)
