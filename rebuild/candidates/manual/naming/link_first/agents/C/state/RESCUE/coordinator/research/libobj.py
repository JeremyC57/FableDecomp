import struct,sys
def objs(p):
    d=open(p,'rb').read(); o=8; ln=b''
    while o+60<=len(d):
        n=d[o:o+16].decode('latin1').rstrip(); z=int(d[o+48:o+58]); b=d[o+60:o+60+z]
        if n=='//': ln=b
        elif n!='/':
            if n[0]=='/': k=int(n[1:]); n=ln[k:].split(b'\0')[0].decode('latin1')
            yield n,b
        o+=60+z+(z&1)
def funcs(b):
    m,ns,_,ps,nsym,oh,_=struct.unpack_from('<HHIIIHH',b); st=ps+18*nsym
    def nm(e): return b[e:e+8].rstrip(b'\0').decode('latin1') if b[e:e+4]!=b'\0'*4 else b[st+struct.unpack_from('<I',b,e+4)[0]:].split(b'\0')[0].decode('latin1')
    sec=[]
    for i in range(ns):
        q=20+oh+40*i; sec.append((b[q:q+8].rstrip(b'\0').decode(),struct.unpack_from('<I',b,q+16)[0],struct.unpack_from('<I',b,q+36)[0]))
    sel={}; out=[]; i=0
    while i<nsym:
        e=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,e+8); n=nm(e)
        if c==3 and a and s>0 and s not in sel: sel[s]=b[e+18+14]
        elif c in(2,3) and t==0x20 and s>0: out.append((s,v,n,c))
        i+=1+a
    return [(s,v,sec[s-1][0],sec[s-1][1],sel.get(s) if sec[s-1][2]&0x1000 else 'plain',n) for s,v,n,c in out]
for n,b in objs(sys.argv[1]):
    if sys.argv[2].lower() in n.lower():
        print('##',n)
        for r in sorted(funcs(b)): print(*r)
