"""callers.py ADDR...: every place in Fable.exe that names the address: call / jmp rel32 (the instruction's address and the catalogue row it stands in), and 4-byte values (tables, push). A README sentence about callers takes its numbers from here."""
import sys,os,struct,re,bisect; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import lib
T={int(a,16) for a in sys.argv[1:]}; e=lib.exe(); d=e['d']; R=sorted(int(a,16) for a in lib.cat()); H={t:[] for t in T}
for i,(vs,v,rs,ro) in enumerate(e['s']):
    b=d[ro:ro+rs]; base=0x400000+v
    if i==0:
        for m in re.finditer(b'[\xe8\xe9]',b):
            k=m.start()
            if k+5>len(b): break
            t=(base+k+5+struct.unpack_from('<i',b,k+1)[0])&0xffffffff
            if t in T: q=R[bisect.bisect_right(R,base+k)-1]; H[t].append('%s 0x%08X in 0x%08X'%('call' if b[k]==0xe8 else 'jmp',base+k,q))
    for t in T:
        for m in re.finditer(re.escape(struct.pack('<I',t)),b): H[t].append('value at 0x%08X'%(base+m.start()))
for t in sorted(T): print('0x%08X'%t,len(H[t]),'; '.join(H[t]))
