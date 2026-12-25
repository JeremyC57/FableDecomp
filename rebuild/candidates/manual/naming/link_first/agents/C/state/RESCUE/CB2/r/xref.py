"""xref.py FILE : for each address (first column) the dword references and rel32 call/jmp in Fable.exe"""
import os,struct,sys,re
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
A={int(l.split()[0],16):l.split() for l in open(sys.argv[1]) if l.strip()}; R={a:[[],[]] for a in A}
for nm,vs,va,rs,rp in S:
    b=d[rp:rp+rs]; base=0x400000+va
    for a in A:
        k=struct.pack('<I',a); i=b.find(k)
        while i>=0: R[a][0].append(base+i); i=b.find(k,i+1)
    if nm=='.text':
        for m in re.finditer(rb'[\xe8\xe9]',b):
            i=m.start()
            if i+5<=len(b):
                t=(base+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
                if t in R: R[t][1].append(base+i)
for a,q in A.items(): print(' '.join(q[:2]),'data',['%08x'%x for x in R[a][0]],'calls',['%08x'%x for x in R[a][1]])
