import struct,sys
# who refers to symbols matching a text, per section, in COFF objects
pat=sys.argv[1]
for p in sys.argv[2:]:
    b=open(p,'rb').read(); m,n,ts,sp,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns
    def nm(r):
        if r[:4]==b'\0\0\0\0':
            o=st+struct.unpack('<I',r[4:])[0]; return b[o:b.index(b'\0',o)].decode()
        return r.rstrip(b'\0').decode()
    syms={}; i=0; first={}
    while i<ns:
        e=b[sp+18*i:sp+18*i+18]; v,s,t,c,a=struct.unpack_from('<IhHBB',e,8); syms[i]=(nm(e[:8]),v,s,c)
        if s>0 and c in(2,3) and not syms[i][0].startswith('.'): first.setdefault(s,syms[i][0])
        i+=1+a
    print('==',p.split('/')[-1])
    for k,(x,v,s,c) in syms.items():
        if pat in x: print('  SYM',x[:90],'section',s,'class',c)
    for j in range(n):
        h=b[20+oh+40*j:60+oh+40*j]; vs,va,rs,ro,rr,lr,nr,nl,fl=struct.unpack('<IIIIIIHHI',h[8:])
        if h[:8].startswith(b'.debug'): continue
        for q in range(nr):
            a,si,ty=struct.unpack_from('<IIH',b,rr+10*q)
            if pat in syms[si][0]: print('  REF from',h[:8].rstrip(b'\0').decode(),j+1,first.get(j+1),'+%x'%a,'->',syms[si][0][:80])
        f=first.get(j+1,'')
        if pat in f: print('  BODY',f[:80],b[ro:ro+min(rs,32)].hex())
