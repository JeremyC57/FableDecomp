# callers.py ADDR... : every call/jmp rel32 and every stored address in Fable.exe, whole image
import struct,sys,re
S='/tmp/claude-0/s/912842151751/scratchpad'; A=[int(x,16) for x in sys.argv[1:]]
exec(open(S+'/research/dis.py').read().split('for x in sys.argv')[0])
import os
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
R={a:([],[]) for a in A}
for k in range(n):
    nm=d[o+40*k:o+40*k+8].rstrip(b'\0').decode(); vs,va,rs,rp=struct.unpack_from('<4I',d,o+40*k+8); b=d[rp:rp+rs]; base=0x400000+va
    if nm=='.text':
        for m in re.finditer(b'(?=[\xe8\xe9])',b[:-5]):
            t=(base+m.start()+5+struct.unpack_from('<i',b,m.start()+1)[0])&0xffffffff
            if t in R: R[t][0].append('%08x'%(base+m.start()))
    for a in A:
        p=struct.pack('<I',a); i=b.find(p)
        while i>=0: R[a][1].append('%s:%08x'%(nm,base+i)); i=b.find(p,i+1)
for a,(c,s) in R.items(): print('%08x calls %s stored %s'%(a,c[:16],s[:8]))
