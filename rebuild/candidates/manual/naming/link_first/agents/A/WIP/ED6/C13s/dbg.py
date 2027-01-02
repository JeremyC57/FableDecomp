import sys,struct,capstone
p=sys.argv[1]; b=open(p,'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; oh=struct.unpack_from('<H',b,pe+20)[0]; ib=struct.unpack_from('<I',b,pe+52)[0]
S=[struct.unpack_from('<4I',b,pe+24+oh+40*i+8) for i in range(n)]
def rd(va,k):
    for vs,v,rs,ro in S:
        if v<=va-ib<v+max(vs,rs): return b[ro+va-ib-v:ro+va-ib-v+k]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); nm={}
for l in open(sys.argv[2],encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>6: nm[int(q[2],16) if q[2].strip('0123456789abcdefABCDEF')=='' else 0]=q[6]
def thunk(t):
    c=rd(t,5)
    return t+5+struct.unpack('<i',c[1:])[0] if c and c[0]==0xe9 else t
for a in sys.argv[3:]:
    va,k=a.split(':'); va=int(va,16)
    print('==',hex(va),nm.get(va,nm.get(va-ib)))
    for i in md.disasm(rd(va,int(k)),va):
        t=''
        if i.mnemonic=='call' and i.op_str.startswith('0x'): x=thunk(int(i.op_str,16)); t=nm.get(x,nm.get(x-ib,hex(x)))
        print('  %x %s %s %s'%(i.address,i.mnemonic,i.op_str,t[:90]))
