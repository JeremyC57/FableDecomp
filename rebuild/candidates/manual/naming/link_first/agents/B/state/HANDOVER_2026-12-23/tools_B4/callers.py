"""callers.py ADDR.. : E8/E9 rel32 sites in Fable.exe .text that target ADDR, with the containing landed row (from w2 file names)"""
import sys,struct,os,bisect,re,subprocess
d=open(os.environ.get('FABLE_EXE','/opt/fable_retail/Fable.exe'),'rb').read()
pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
t=next(s for s in secs if s[1]<=0x1000<s[1]+max(s[0],s[2])) if any(s[1]<=0x1000<s[1]+max(s[0],s[2]) for s in secs) else secs[0]
va=0x400000+t[1]; b=d[t[3]:t[3]+t[2]]
rows=sorted({int(m.group(1),16) for f in subprocess.run(['git','-C','LANEROOT/p9_b4/w2','--no-optional-locks','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if (m:=re.search(r'_([0-9a-f]{8})\.cpp$',f))})
T={int(a,16):[] for a in sys.argv[1:]}
for op in (b'\xe8',b'\xe9'):
    i=b.find(op)
    while i>=0 and i+5<=len(b):
        g=(va+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
        if g in T: T[g].append((va+i,'call' if op==b'\xe8' else 'jmp'))
        i=b.find(op,i+1)
for a,l in T.items():
    print('%08x: %d sites'%(a,len(l)),' '.join('%08x+%x:%s'%(r:=rows[bisect.bisect_right(rows,s)-1],s-r,k) for s,k in sorted(l)))
