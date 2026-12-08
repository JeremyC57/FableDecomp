# comdatsel.py <obj> [symbol-substring]: external defined symbols with their section's COMDAT selection (1 nodup/strong, 2 any, ...)
import sys,struct
p=sys.argv[1]; flt=sys.argv[2] if len(sys.argv)>2 else ""
d=open(p,'rb').read(); nsec=struct.unpack_from('<H',d,2)[0]; psym,nsym=struct.unpack_from('<II',d,8); opt=struct.unpack_from('<H',d,16)[0]
strt=psym+18*nsym
def name(o):
    if d[o:o+4]==b'\0\0\0\0':
        off=struct.unpack_from('<I',d,o+4)[0]; e=d.index(b'\0',strt+off); return d[strt+off:e].decode()
    return d[o:o+8].rstrip(b'\0').decode()
sel={}; syms=[]; i=0
while i<nsym:
    o=psym+18*i; v,sec,t,scl,na=struct.unpack_from('<IhHBB',d,o+8)
    if scl==3 and v==0 and na==1 and sec>0 and sec not in sel: sel[sec]=d[o+18+14]
    if scl==2 and sec>0: syms.append((name(o),sec))
    i+=1+na
for n,s in syms:
    if flt in n: print(f"{n}\tsec{s}\tsel={sel.get(s,'-')}")
