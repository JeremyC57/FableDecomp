import sys
A=sys.argv[1:]; sys.argv=['x']; src=open('objmut.py').read().split("md=Cs(")[0]; exec(src)
r=A[0]; b=open(B+f'obj/n/{r}.obj','rb').read(); o,s,rel=find(b,NM[r]); lo,hi=int(A[1],16),int(A[2],16)
for z in Cs(CS_ARCH_X86,CS_MODE_32).disasm(b[o:o+s],0):
    if lo<=z.address<=hi: print('%x %s %s%s'%(z.address,z.mnemonic,z.op_str,' R' if any(z.address<=x<z.address+z.size for x in rel) else ''))
