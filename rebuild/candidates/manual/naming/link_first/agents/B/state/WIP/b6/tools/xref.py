"""xref.py ADDR.. : every call/jmp rel32 to ADDR and every dword equal to ADDR in Fable.exe (raw scan)"""
import sys,os,struct
p=os.environ.get('FABLE_EXE','/opt/fable_lane/dl/game/Fable The Lost Chapters/Fable.exe'); d=open(p,'rb').read(); e=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
S=[(struct.unpack_from('<IIII',d,o+40*i+8)) for i in range(n)]
for a in sys.argv[1:]:
    A=int(a,16); r=[]
    for vs,va,rs,rp in S:
        b=d[rp:rp+rs]; B=0x400000+va; i=-1
        while 1:
            i=b.find(struct.pack('<I',A),i+1)
            if i<0: break
            r.append('dword@%08x'%(B+i))
        if B==0x401000 or va==S[0][1]:
            for op in (b'\xe8',b'\xe9'):
                i=-1
                while 1:
                    i=b.find(op,i+1)
                    if i<0 or i+5>len(b): break
                    if (B+i+5+struct.unpack_from('<i',b,i+1)[0])==A: r.append(('call' if op==b'\xe8' else 'jmp')+'@%08x'%(B+i))
    print(a,r)
