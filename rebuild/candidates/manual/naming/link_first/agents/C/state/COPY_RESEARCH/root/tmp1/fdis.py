import sys,struct; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/t')
from capstone import *
d=open(sys.argv[1],'rb').read(); w=sys.argv[2]
_,ns,_,sp,n,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+n*18; Y=[]; i=0
while i<n:
    o=sp+i*18; nm=(d[st+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')).decode('latin1'); v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',d,o+8); Y.append((nm,v,sec,cl)); Y+=[None]*ax; i+=1+ax
for y in Y:
    if y and y[2]>0 and y[3]==2 and w in y[0] and y[0].startswith(sys.argv[3] if len(sys.argv)>3 else '?'):
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*(y[2]-1)); b=d[q[4]:q[4]+q[3]]; R={}
        for k in range(q[7]):
            va,si,t=struct.unpack_from('<IIH',d,q[5]+10*k); R[va]=Y[si][0]
        print('##',y[0][:150],len(b))
        for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(b,0):
            r=[R[a][:60] for a in range(x.address,x.address+x.size) if a in R]; print('  %03x %s %s %s'%(x.address,x.mnemonic,x.op_str,r or ''))
