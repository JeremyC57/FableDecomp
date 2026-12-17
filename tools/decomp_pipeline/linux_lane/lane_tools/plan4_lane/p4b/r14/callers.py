# callers.py ADDR... : retail E8/E9 rel32 call sites to each target, with the containing catalog row (start) if found
import struct, sys, bisect, glob, os
EXE='/tmp/claude-0/s/998039617953/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe'
d=open(EXE,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
secs=[]; o=pe+24+osz
for i in range(ns):
    name=d[o:o+8].rstrip(b'\0'); vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((name,va,vs,rp,rs)); o+=40
text=[s for s in secs if s[0]==b'.text'][0]; base=0x400000
_,va,vs,rp,rs=text
T=set(int(a,16) for a in sys.argv[1:])
# row starts from census cache file names
starts=sorted(set(int(os.path.basename(f)[:8],16) for f in glob.glob('/tmp/claude-0/s/998039617953/scratchpad/census/cache/*.tsv')))
for i in range(rp, rp+min(vs,rs)-5):
    op=d[i]
    if op in (0xE8,0xE9):
        tgt=base+va+(i-rp)+5+struct.unpack_from('<i',d,i+1)[0]
        if tgt in T:
            src=base+va+(i-rp); k=bisect.bisect_right(starts,src)-1
            print('%08x\t%08x\t%s\t%08x' % (tgt, src, 'call' if op==0xE8 else 'jmp', starts[k]))
