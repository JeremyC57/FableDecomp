import sys,struct,capstone
p,f,a,z=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4],16); b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; i=0; o=20+struct.unpack_from('<H',b,16)[0]
while i<n:
    q=b[ps+18*i:ps+18*i+18]; v,sec,ty,sc,aux=struct.unpack('<IhHBB',q[8:]); nm=q[:8]; nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    if ty==0x20 and sec>0 and nm==f: sz,rp=struct.unpack_from('<II',b,o+40*(sec-1)+16); c=b[rp+v:rp+sz]
    i+=1+aux
for x in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(c,0):
    if a<=x.address<=z: print('%x %s %s'%(x.address,x.mnemonic,x.op_str))
