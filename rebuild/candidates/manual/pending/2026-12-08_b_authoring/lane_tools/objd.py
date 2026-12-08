# COFF obj: disassemble the section holding a symbol (substring), 3 per line (read-only helper)
import struct,sys
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
d=open(sys.argv[1],'rb').read(); sub=sys.argv[2]
nsec,_,symoff,nsym=struct.unpack_from("<HIII",d,2)
secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+40*i) for i in range(nsec)]
strt=symoff+18*nsym
def nm(o):
    b=d[o:o+8]
    if b[:4]==b'\0\0\0\0': k=struct.unpack_from('<I',b,4)[0]; e=d.index(b'\0',strt+k); return d[strt+k:e].decode()
    return b.rstrip(b'\0').decode(errors='replace')
syms={};i=0;target=None
while i<nsym:
    o=symoff+18*i; v,sec,t,cls,aux=struct.unpack_from('<IhHBB',d,o+8); n=nm(o); syms[i]=n
    if sub in n and sec>0 and cls==2 and target is None: target=(sec,v,n)
    i+=1+aux
sec,v,n=target; s=secs[sec-1]; raw=d[s[4]:s[4]+s[3]]
rel={}
for k in range(s[7]):
    va,si,ty=struct.unpack_from('<IIH',d,s[5]+10*k); rel[va]=syms.get(si,'?')
out=[]
for ins in Cs(CS_ARCH_X86,CS_MODE_32).disasm(raw[v:],0):
    t=f"{ins.address:x} {ins.mnemonic} {ins.op_str}".replace('dword ptr','d').replace('byte ptr','b')
    for a in range(ins.address,ins.address+ins.size):
        if a in rel: t+=' <'+rel[a][:40]+'>'
    out.append(t)
for j in range(0,len(out),3): print(' ; '.join(out[j:j+3]))
