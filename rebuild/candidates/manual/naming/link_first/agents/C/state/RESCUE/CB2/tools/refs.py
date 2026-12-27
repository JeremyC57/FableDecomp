"""refs.py OBJ PATTERN : every function or data section of OBJ that refers to a symbol with PATTERN in its name; and the definition's kind (selection, size)"""
import sys,struct
d=open(sys.argv[1],'rb').read(); P=sys.argv[2]; _,ns,_,sp,ny,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+ny*18; nm={}; own={}; sel={}; i=0
ch=[struct.unpack_from('<8sIIIIIIHHI',d,20+op+k*40) for k in range(ns)]
while i<ny:
    o=sp+i*18; r=d[o:o+8]; v,sec,typ,cls,na=struct.unpack_from('<IhHBB',d,o+8); n=d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r.rstrip(b'\0'); nm[i]=n.decode('latin1')
    if cls==3 and na and sec>0 and v==0: sel.setdefault(sec,d[o+18+14])
    if cls==2 and sec>0: own.setdefault(sec,[]).append(nm[i])
    i+=1+na
for k in range(ns):
    for n in own.get(k+1,()):
        if P in n: print('DEF',n,'size',ch[k][3],'comdat' if ch[k][9]&0x1000 else 'plain','sel',sel.get(k+1))
    if ch[k][0].startswith(b'.debug'): continue
    for j in range(ch[k][7]):
        x,y=struct.unpack_from('<II',d,ch[k][5]+10*j)
        if P in nm.get(y,'') : print('  ref from',(own.get(k+1) or ['?'])[0][:110],'+%x'%x,'->',nm[y][:110])
