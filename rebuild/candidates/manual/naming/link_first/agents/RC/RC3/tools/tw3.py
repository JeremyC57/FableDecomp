# tw3.py ADDR.. : masked twins (all in-image dwords and rel32 wild) with self and callees
from lib3 import *
va,rs,ro=secs[0]; TXT=d[ro:ro+rs]
def pat(L):
    p=b''
    for i in L:
        b=bytes(i.bytes); m=[False]*len(b); e=i.encoding if hasattr(i,'encoding') else i
        if b[0] in(0xe8,0xe9) and len(b)==5: m[1:5]=[True]*4
        for off,sz in((i.disp_offset,i.disp_size),(i.imm_offset,i.imm_size)):
            if sz==4 and off:
                v=struct.unpack('<I',b[off:off+4])[0]
                if 0x401000<=v<0x1500000+0x400000: m[off:off+4]=[True]*4
        p+=b''.join(b'.' if x else re.escape(b[k:k+1]) for k,x in enumerate(m))
    return p
def ce(a): return [int(i.op_str,16) for i in body(a) if i.mnemonic in('call','jmp') and i.op_str.startswith('0x') and i.size==5]
def twins(a): return [va+m.start() for m in re.finditer(b'(?s)(?='+pat(body(a))+b')',TXT)]
if __name__=='__main__':
    lim=int(os.environ.get('LIM','14'))
    for x in sys.argv[1:]:
        a=int(x,16); L=twins(a); c=ce(a)
        same=[t for t in L if t!=a and ce(t)==c]
        print('##',x,len(L)-1,'twins; same callees:',['%08x'%t for t in same][:20])
        for t in (same or [t for t in L if t!=a])[:lim]: print('    %08x %s callers=%d'%(t,nm(t)[:200],len(callers(t))))
