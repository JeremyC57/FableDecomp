"""callsof.py ADDR LEN...: the e8/e9 targets in Fable.exe of [ADDR,ADDR+LEN) with their landed names"""
import sys,struct
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r'); import vt
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
for i in range(1,len(sys.argv),2):
    a,n=int(sys.argv[i],16),int(sys.argv[i+1]); b=b''.join(struct.pack('<I',vt.rd(a+4*k)) for k in range((n+7)//4)); out=[]
    for j in range(n-4):
        if b[j] in (0xe8,0xe9):
            t=(a+j+5+struct.unpack('<i',b[j+1:j+5])[0])&0xffffffff
            if 0x401000<=t<0x1230000: out.append(f'+{j:x} {t:08x} {H.get("%08x"%t,"-")}')
    print(sys.argv[i],out)
