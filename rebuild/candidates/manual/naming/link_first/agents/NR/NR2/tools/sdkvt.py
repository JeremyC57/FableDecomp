import re,struct,os
L='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib'
b=open(L,'rb').read(); p=8; VT={}; FN={}; long=b''
while p<len(b):
    h=b[p:p+60]; n=h[:16].decode().strip(); sz=int(h[48:58]); o=p+60; p=o+sz+(sz&1)
    if n=='//': long=b[o:o+sz]; continue
    if n in('/',): continue
    if n[0]=='/' : n=long[int(n[1:]):].split(b'\0')[0].decode()
    x=b[o:o+sz]
    if x[:2]!=b'\x4c\x01': continue
    ns=struct.unpack_from('<H',x,2)[0]; ps,nsym=struct.unpack_from('<II',x,8); so=20+struct.unpack_from('<H',x,16)[0]
    st=x[ps+18*nsym:]; sy=[];i=0
    while i<nsym:
        e=x[ps+18*i:ps+18*i+18]; nm=(st[struct.unpack('<I',e[4:8])[0]:].split(b'\0')[0] if e[:4]==b'\0\0\0\0' else e[:8].rstrip(b'\0')).decode('latin1')
        v,s,t,c,a=struct.unpack('<IhHBB',e[8:]); sy.append((nm,v,s,t,c)); sy+= [None]*a; i+=1+a
    S=[]
    for k in range(ns):
        q=so+40*k; rs,rp,rl,_,nr=struct.unpack_from('<IIIIH',x,q+16)
        S.append((x[rp:rp+rs],[(struct.unpack_from('<IIH',x,rl+10*j)) for j in range(nr)]))
    for s in sy:
        if s and s[2]>0:
            d,rl=S[s[2]-1]; R={r[0]-s[1]:(sy[r[1]][0],r[2]) for r in rl}
            if s[0].startswith('??_7'): VT.setdefault(s[0],(n,[R.get(4*k,('?',))[0] for k in range((len(d)-s[1])//4)]))
            elif s[3]==0x20: FN.setdefault(s[0],(n,d[s[1]:],R))
if __name__=='__main__':
    import sys
    if sys.argv[1]=='vt':
        for k in sorted(VT):
            if any(z in k for z in sys.argv[2:]): print(k,VT[k][0].split('\\')[-1],len(VT[k][1])); print('   ',' '.join(VT[k][1]))
    else:
        import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
        for k in sys.argv[2:]:
            n,d,R=FN[k]; print('##',k,n.split('\\')[-1],len(d))
            for i in md.disasm(d[:400],0):
                r=[R[z][0] for z in range(i.address,i.address+i.size) if z in R]; print('  %x %s %s %s'%(i.address,i.mnemonic,i.op_str,r or ''))
