import sys,struct,re
from capstone import *
S=sys.argv[1]; d=open(S+"/dl/game/Fable The Lost Chapters/Fable.exe","rb").read()
pe=struct.unpack_from("<I",d,0x3c)[0]; n=struct.unpack_from("<H",d,pe+6)[0]; o=pe+24+struct.unpack_from("<H",d,pe+20)[0]
secs=[struct.unpack_from("<8sIIII",d,o+40*i) for i in range(n)]
def rd(a,k):
    for s in secs:
        if s[2]<=a-0x400000<s[2]+max(s[1],s[3]): x=s[4]+a-0x400000-s[2]; return d[x:x+k]
md=Cs(CS_ARCH_X86,CS_MODE_32)
def dis(a,k=0x200):
    out=[]
    for i in md.disasm(rd(a,k),a):
        if i.mnemonic=='int3': break
        out.append((i.address,(i.mnemonic+' '+i.op_str).strip()))
    return out
tx=secs[0]; T=d[tx[4]:tx[4]+tx[3]]; B=0x400000+tx[2]
def refs(h):
    r=[]
    for m in re.finditer(rb"[\xe8\xe9]",T):
        i=m.start()
        if i+5<=len(T) and (B+i+5+struct.unpack_from("<i",T,i+1)[0])&0xffffffff==h: r.append(('call' if T[i]==0xe8 else 'jmp')+' %x'%(B+i))
    return r
Q=[(0xc19f00,0xc19d90),(0xc19f10,0xc19d90),(0xc2bf30,0xc2bcf0),(0xc2bf60,0xc2bd40),(0xc34780,0xc347b0),(0xc366d0,0xc36340),(0xc36760,0xc363e0),(0xc37ec0,0xc37bf0),(0xc31e80,0xc31e90)]
for h,u in Q:
    print('== home %x: %s'%(h,' | '.join(x for _,x in dis(h,64))),'| refs',refs(h))
    X=dis(u,0x260); print('   user %x (%d instr):'%(u,len(X)),' ; '.join(x for _,x in X)[-int(sys.argv[2]):])
