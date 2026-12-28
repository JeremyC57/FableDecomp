"""refs.py FABLE_EXE ADDRESS...: every direct call, jump and stored address that Fable.exe has for each address ("none" = nothing). Run it before a text says that nothing refers to a function."""
import struct,sys,re
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
T={int(x,16):[] for x in sys.argv[2:]}
for i in range(n):
    nm=d[o+40*i:o+40*i+8].rstrip(b'\0'); vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8); va+=0x400000; b=d[rp:rp+rs]
    if nm==b'.text':
        for m in re.finditer(rb'[\xe8\xe9]',b):
            p=m.start()
            if p+5<=len(b):
                t=(va+p+5+struct.unpack_from('<i',b,p+1)[0])&0xffffffff
                if t in T: T[t].append(('call' if b[p]==0xe8 else 'jmp')+' %08x'%(va+p))
        for m in re.finditer(rb'\x0f[\x80-\x8f]',b):
            p=m.start()
            if p+6<=len(b):
                t=(va+p+6+struct.unpack_from('<i',b,p+2)[0])&0xffffffff
                if t in T: T[t].append('jcc %08x'%(va+p))
    for t in T:
        k=struct.pack('<I',t); p=b.find(k)
        while p>=0: T[t].append('dword %s %08x'%(nm.decode(),va+p)); p=b.find(k,p+1)
for t in T: print('%08x'%t, T[t] or 'none')
