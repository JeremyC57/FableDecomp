# callers.py exe target_hex... : every E8/E9 rel32 to the target inside executable sections, with the catalog function that holds it
import sys,struct,bisect,csv,glob
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]
T={int(x,16) for x in sys.argv[2:]}
import re,os
A=sorted({int(m.group(1),16):p for p in glob.glob('/home/user/FableDecomp/rebuild/src/compiled/*/*/*.cpp') for m in [re.search(r'_([0-9a-f]{8})\.cpp$',p)] if m}.items()); K=[a for a,_ in A]
for i in range(n):
    o=pe+24+op+40*i; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); ch=struct.unpack_from('<I',d,o+36)[0]
    if not ch&0x20000000: continue
    b=d[rp:rp+rs]
    for j in range(len(b)-5):
        if b[j] in (0xe8,0xe9):
            s=0x400000+va+j; t=(s+5+struct.unpack_from('<i',b,j+1)[0])&0xffffffff
            if t in T:
                k=bisect.bisect_right(K,s)-1; print('%08x called at %08x near %08x %s'%(t,s,K[k],os.path.basename(A[k][1])))
