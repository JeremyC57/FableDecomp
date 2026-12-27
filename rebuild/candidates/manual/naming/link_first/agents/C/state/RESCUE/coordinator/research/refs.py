import sys,struct,subprocess
p=subprocess.run("find /tmp/claude-0/s/912842151751/scratchpad/dl/game -name Fable.exe | head -1",shell=True,capture_output=True,text=True).stdout.strip()
d=open(p,'rb').read();pe=struct.unpack_from('<I',d,60)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
for a in sys.argv[1:]:
    t=int(a,16);c=[];q=[]
    for nm,vs,va,rs,ro in S:
        b=d[ro:ro+rs]
        for op in (b'\xe8',b'\xe9'):
            i=b.find(op)
            while i>=0:
                if i+5<=len(b) and 0x400000+va+i+5+struct.unpack_from('<i',b,i+1)[0]==t: c.append('%08x'%(0x400000+va+i))
                i=b.find(op,i+1)
        w=struct.pack('<I',t);i=b.find(w)
        while i>=0: q.append(nm+':%08x'%(0x400000+va+i));i=b.find(w,i+1)
    print(a,'calls/jumps',len(c),c[:5],'dwords',q[:5])
