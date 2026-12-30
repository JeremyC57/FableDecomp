"""uref.py LO HI: each function start (after int3 padding, 16-aligned) of Fable.exe in LO..HI with the number of direct calls/jumps and dword references to it"""
import sys,struct,os,re
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; oh=struct.unpack_from('<H',b,pe+20)[0]
SE=[struct.unpack_from('<IIII',b,pe+24+oh+40*i+8) for i in range(n)]; vs,va,rs,ro=SE[0]; lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
C={}
for o in range(ro,ro+rs-5):
    if b[o] in(0xe8,0xe9):
        t=struct.unpack_from('<i',b,o+1)[0]+0x400000+va+o-ro+5
        if lo<=t<hi: C.setdefault(t,[]).append(0x400000+va+o-ro)
for a in range(lo,hi,16):
    o=a-0x400000-va+ro
    if b[o-1]==0xcc or a in C:
        p=struct.pack('<I',a); r=b.count(p); print('%08x'%a,'calls',len(C.get(a,[])),' '.join('%08x'%x for x in C.get(a,[])[:3]),'refs',r, b[o:o+6].hex())
