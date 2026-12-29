import sys,struct
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32)
b=open(sys.argv[1],'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; N={};D={}
i=0
while i<n:
    o=ps+18*i; q=b[o:o+8]; v,s,ty,c,x=struct.unpack_from('<IhHBB',b,o+8)
    m=(b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0')).decode('latin1'); N[i]=m
    if s>0 and c in(2,3) and not m.startswith(('.','$')): D.setdefault(s,[]).append((v,m))
    i+=1+x
for s in sorted(D):
    h=20+struct.unpack_from('<H',b,16)[0]+40*(s-1); sz,raw,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16); fl=struct.unpack_from('<I',b,h+36)[0]
    R={}
    for k in range(nr):
        va,sy,ty=struct.unpack_from('<IIH',b,rl+10*k); R[va]=N[sy]
    print('--',D[s][0][1],'len',sz)
    if fl&0x20:
        for a,l,mn,op in md.disasm_lite(b[raw:raw+sz],0):
            r=[R[x] for x in range(a,a+l) if x in R]; print('   %02x %s %s %s'%(a,mn,op,r or ''))
    elif D[s][0][1].startswith('??_7'): print('   ',[R.get(x) for x in range(0,sz,4)])
