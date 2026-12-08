# xrefs.py <addr>...: retail references to each address: E8/E9 rel32 call/jmp sites in .text and DIR32 dword occurrences anywhere (address + kind)
import os,sys,struct
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8); SEC.append((E[q:q+8].rstrip(b'\0'),va_+0x400000,rs,rp))
for a in sys.argv[1:]:
    t=int(a,16); out=[]
    for n,v,rs,rp in SEC:
        b=E[rp:rp+rs]
        if n==b'.text':
            for i in range(len(b)-5):
                if b[i] in (0xE8,0xE9) and (v+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff==t: out.append('%08x:%s'%(v+i,'call' if b[i]==0xE8 else 'jmp'))
        k=struct.pack('<I',t); i=b.find(k)
        while i>=0: out.append('%08x:dword(%s)'%(v+i,n.decode())); i=b.find(k,i+1)
    print(a,len(out),' '.join(out[:12]))
