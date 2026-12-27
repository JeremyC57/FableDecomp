# cpdis.py OBJ WORD: disassemble every function of an object whose symbol holds WORD, with its relocations
import sys,struct,capstone
d=open(sys.argv[1],'rb').read(); _,ns,_,sp,n,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+18*n
def nm(o): r=d[o:o+8]; return (d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r.rstrip(b'\0')).decode('latin1')
i=0; Y={}
while i<n:
    o=sp+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',d,o+8); Y[i]=(nm(o),v,sc,ty,cl); i+=1+na
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for k,(s,v,sc,ty,cl) in Y.items():
    if sys.argv[2] in s and sc>0 and ty==0x20:
        h=struct.unpack_from('<8sIIIIIIHHI',d,20+op+40*(sc-1)); b=d[h[4]:h[4]+h[3]]; print(s,len(b),v)
        R={struct.unpack_from('<I',d,h[5]+10*j)[0]:Y[struct.unpack_from('<I',d,h[5]+10*j+4)[0]][0] for j in range(h[7])}
        for q in md.disasm(b[v:],v): print('  %x %s %s %s'%(q.address,q.mnemonic,q.op_str,' '.join(R[x] for x in R if q.address<=x<q.address+q.size)))
users=[ ]
