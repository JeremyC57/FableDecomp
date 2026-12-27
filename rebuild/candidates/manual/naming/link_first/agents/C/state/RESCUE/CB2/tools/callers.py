"""callers.py ADDR..: call/jmp rel32 sites in Fable.exe to ADDR, with the landed row that holds each site (catalog start + size)"""
import struct,sys,os,re,subprocess,bisect
S='/tmp/claude-0/s/912842151751/scratchpad/'; b=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[(b[o+40*i:o+40*i+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]; t=[s for s in sec if s[0]==b'.text'][0]; va=0x400000+t[2]; d=b[t[4]:t[4]+t[3]]
rows=sorted(int(l[-12:-4],16) for l in subprocess.run(['git','-C',S+'wt_coord','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if re.search(r'_[0-9a-f]{8}\.cpp$',l))
T={int(a,16) for a in sys.argv[1:]}
for i in range(len(d)-5):
    if d[i] in (0xe8,0xe9):
        x=va+i+5+struct.unpack_from('<i',d,i+1)[0]
        if x in T: r=rows[bisect.bisect_right(rows,va+i)-1]; print('%08x %s %08x from row %08x +0x%x next row %08x'%(va+i,'call' if d[i]==0xe8 else 'jmp',x,r,va+i-r,rows[bisect.bisect_right(rows,va+i)]))
