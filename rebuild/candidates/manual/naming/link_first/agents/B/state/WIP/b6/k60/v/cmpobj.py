import sys,subprocess,hashlib,re
def d(p):
    b=open(p,'rb').read(); import struct
    n,ts,ps,ns=struct.unpack_from('<HIII',b,2); out=[]; so=20+struct.unpack_from('<H',b,16)[0]; str0=ps+ns*18
    def nm(i):
        r=b[ps+i*18:ps+i*18+8]
        if r[:4]==b'\0'*4: o=struct.unpack_from('<I',r,4)[0]; return b[str0+o:b.index(b'\0',str0+o)].decode()
        return r.rstrip(b'\0').decode()
    for k in range(n):
        h=b[so+k*40:so+k*40+40]; vs,va,sz,pr,prl,pl,nr,nl,fl=struct.unpack_from('<IIIIIIHHI',h,8); name=h[:8].rstrip(b'\0').decode()
        if name.startswith('.debug'): continue
        rl=[(struct.unpack_from('<IIH',b,prl+j*10)[0],nm(struct.unpack_from('<IIH',b,prl+j*10)[1]),struct.unpack_from('<IIH',b,prl+j*10)[2]) for j in range(nr)]
        out.append((name,fl,hashlib.sha256(b[pr:pr+sz] if pr else str(sz).encode()).hexdigest(),tuple((o,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s),t) for o,s,t in rl)))
    return out
a,b=d(sys.argv[1]),d(sys.argv[2]); print('sections',len(a),len(b),'relocations',sum(len(x[3]) for x in a),sum(len(x[3]) for x in b),'IDENTICAL' if a==b else 'DIFFERENT')
