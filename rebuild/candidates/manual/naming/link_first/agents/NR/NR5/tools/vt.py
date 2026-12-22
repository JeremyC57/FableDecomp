import sys,struct,dos
u=lambda v:(struct.unpack('<I',dos.rd(v,4))[0] if len(dos.rd(v,4))==4 else 0)
def cstr(v):
    b=dos.rd(v,300); return b[:b.index(b'\0')].decode('latin1') if b'\0' in b else ''
TX=(0x401000,0x401000+dos.secs[0][1])
def rtti(vt):
    c=u(vt-4)
    if not c or TX[0]<=c<TX[1]: return ''
    if u(c)!=0: return ''
    s=cstr(u(c+12)+8); return s if s.startswith('.?A') else ''
def slots(vt):
    r=[]; i=0
    while TX[0]<=u(vt+4*i)<TX[1] and (i==0 or (not dos.absx(vt+4*i) or 1)): 
        r.append(u(vt+4*i)); i+=1
        if i>400: break
    return r
def show(k,mx=14):
    a=int(k,16)
    for x in dos.absx(a):
        if x<0x122d000: print('  code ref %x in %x %s'%(x,dos.owner(x),dos.nm(dos.owner(x)))); continue
        st=[y for y in dos.absx(x)]
        print('  dataptr %x rtti[%s] refs %s'%(x,rtti(x),['%x in %x %s'%(y,dos.owner(y),dos.nm(dos.owner(y))[:150]) for y in st[:6]]))
        for i,s in enumerate(slots(x)[:mx]): print('     %d %x %s'%(i,s,dos.nm(s)[:170]))
if __name__=='__main__':
    for k in sys.argv[1:]: print('==',k); show(k)
