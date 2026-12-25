"""callsites.py ADDR.. : e8/e9 rel32 references to ADDR in Fable.exe .text, with the landed row in front (its length)."""
import struct,sys,glob,bisect
S='/tmp/claude-0/s/912842151751/scratchpad/'
b=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=struct.unpack_from('<H',b,pe+20)[0]
v,rva,rs,rp=struct.unpack_from('<IIII',b,pe+24+o+8); T=b[rp:rp+rs]; B=0x400000+rva
R=sorted(int(f[-12:-4],16) for f in glob.glob(S+'wt_cb2_g/rebuild/src/compiled/*/*/*.cpp'))
for a in sys.argv[1:]:
    t=int(a,16)
    for op in (0xe8,0xe9):
        i=T.find(bytes([op]))
        while i>=0:
            if i+5<=len(T) and (B+i+5+struct.unpack_from('<i',T,i+1)[0])&0xffffffff==t:
                r=R[bisect.bisect_right(R,B+i)-1]; e=T.find(b'\xcc\xcc',r-B); print(a,'%02x'%op,'at %08x'%(B+i),'row in front %08x +%x'%(r,B+i-r))
            i=T.find(bytes([op]),i+1)
