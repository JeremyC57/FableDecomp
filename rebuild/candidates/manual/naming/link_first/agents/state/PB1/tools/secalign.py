# secalign.py OBJ... : .text* sections: name, size, alignment, comdat symbol
import sys, struct
for fn in sys.argv[1:]:
    b=open(fn,'rb').read(); mach,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',b,0)
    strt=symp+nsym*18
    def nm(raw):
        if raw[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',raw,4)[0]; return b[strt+o:b.index(b'\0',strt+o)].decode()
        return raw.rstrip(b'\0').decode()
    secs=[]
    for i in range(nsec):
        o=20+opt+40*i; name=b[o:o+8]; size=struct.unpack_from('<I',b,o+16)[0]; ch=struct.unpack_from('<I',b,o+36)[0]
        secs.append((name.rstrip(b'\0').decode(),size,1<<(((ch>>20)&0xf)-1) if (ch>>20)&0xf else 0))
    # first function symbol per section
    syms={}
    i=0
    while i<nsym:
        o=symp+18*i; sec=struct.unpack_from('<h',b,o+12)[0]; typ=struct.unpack_from('<H',b,o+14)[0]; cl=b[o+16]; aux=b[o+17]
        if cl==2 and sec>0 and (sec not in syms): syms[sec]=nm(b[o:o+8])
        i+=1+aux
    for k,(n,s,a) in enumerate(secs):
        if n.startswith('.text'): print(fn.split('/')[-1], n, s, 'align', a, syms.get(k+1,''))
