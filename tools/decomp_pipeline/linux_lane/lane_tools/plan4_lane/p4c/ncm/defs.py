import sys,struct
# defs.py OBJ [prefix]: defined external symbols (section>0), with COMDAT selection
d=open(sys.argv[1],'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18; i=0
pre=sys.argv[2] if len(sys.argv)>2 else ''
sel={}
while i<nsym:
    o=symp+i*18; r=d[o:o+8]
    if r[:4]==b'\0\0\0\0':
        off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); n=d[strt+off:e].decode('latin1')
    else: n=r.rstrip(b'\0').decode('latin1')
    val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
    if cls==3 and naux==1 and val==0:
        sel[sec]=d[o+18+14]
    if cls==2 and sec>0 and n.startswith(pre): print(n, 'sel%d'%sel.get(sec,0))
    i+=1+naux
