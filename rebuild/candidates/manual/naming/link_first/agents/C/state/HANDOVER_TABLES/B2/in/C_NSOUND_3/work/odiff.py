"""odiff.py OBJ SYM ADDR LEN: disassembly of the own function against Fable.exe, differing lines"""
import sys,struct,difflib,capstone
src=open('SCRATCH/lanes/CD2/n3/objmut.py').read(); ns={}; exec(src[src.index('def find'):src.index('md=Cs')],{'struct':struct},ns)
b=open(sys.argv[1],'rb').read(); o,sz,rel=ns['find'](b,sys.argv[2]); a=int(sys.argv[3],16); n=int(sys.argv[4])
X=open('SCRATCH/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def d(q,base,sym):
    out=[]
    for z in c.disasm(q,0):
        s=z.op_str
        if z.mnemonic=='call' or z.mnemonic[0]=='j': s=s if z.mnemonic!='call' or not s.startswith('0x') else '#'
        if z.mnemonic[0]=='j': s='L'
        import re
        s=re.sub(r'0x(0?1[0-9a-f]{6}|[0-9a-f]{6,8})','#',s); out.append(('%s %s'%(z.mnemonic,s),z.address))
    return out
body=bytearray(b[o:o+sz])
for k in rel: body[k:k+4]=struct.pack('<I',0x1234567)
A=d(bytes(body),0,1); off=a-0x400000
pe=struct.unpack_from('<I',X,60)[0]; B=d(X[off:off+n],0,0)
for l in difflib.unified_diff([x[0] for x in B],[x[0] for x in A],'retail','ours',lineterm='',n=int(sys.argv[5]) if len(sys.argv)>5 else 2): print(l)
