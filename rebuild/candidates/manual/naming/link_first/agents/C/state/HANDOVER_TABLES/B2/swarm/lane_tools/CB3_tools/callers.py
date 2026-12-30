# callers.py ADDR...: every call/jmp rel32 and every 4-byte pointer to the address in Fable.exe
import os,struct,sys
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8s4I',d,o+40*i) for i in range(n)]
for T in [int(a,16) for a in sys.argv[1:]]:
    r=[]
    for nm,vs,va,rs,rp in S:
        b=d[rp:rp+rs]
        if nm.startswith(b'.text'):
            for op in (0xe8,0xe9):
                i=-1
                while (i:=b.find(bytes([op]),i+1))>=0 and i+5<=len(b):
                    if (0x400000+va+i+5+struct.unpack_from('<i',b,i+1)[0])==T: r.append(('rel',hex(0x400000+va+i)))
        i=-1
        while (i:=b.find(struct.pack('<I',T),i+1))>=0: r.append((nm.strip(b'\0').decode(),hex(0x400000+va+i)))
    print(hex(T),r)
