"""callers_of.py ADDR...: every near call or jump in Fable.exe's code that reaches ADDR, with the landed row it stands in."""
import struct,re,os,bisect,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; exe=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
vs,va,rs,ro=struct.unpack_from('<IIII',exe,so+8); t=exe[ro:ro+rs]; base=0x400000+va; src={}
for r,d,fs in os.walk(S+'wt_cb2_g/rebuild/src/compiled'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m: src[int(m[1],16)]=f
rows=sorted(src); T={int(a,16) for a in sys.argv[1:]}
for i in range(len(t)-5):
    if t[i] in (0xE8,0xE9):
        d=(base+i+5+struct.unpack_from('<i',t,i+1)[0])&0xffffffff
        if d in T: r=rows[bisect.bisect_right(rows,base+i)-1]; print('%08x <- %08x row %08x %s'%(d,base+i,r,src[r][:90]))
