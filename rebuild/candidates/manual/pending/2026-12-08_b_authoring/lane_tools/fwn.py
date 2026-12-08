# FableWin disassembly with call targets resolved through ILT thunks to PDB names (read-only helper)
import struct,sys
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
exe=open(sys.argv[1],'rb').read(); va=int(sys.argv[2],16); n=int(sys.argv[3],16)
names={}
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_pdb_names.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2:
        try: names[int(p[0],16)]=p[1]
        except: pass
pe=struct.unpack_from('<I',exe,0x3c)[0]; nsec=struct.unpack_from('<H',exe,pe+6)[0]; opt=struct.unpack_from('<H',exe,pe+20)[0]
base=struct.unpack_from('<I',exe,pe+24+28)[0]
secs=[]
for i in range(nsec):
    o=pe+24+opt+40*i; vs,rva,rs,ro=struct.unpack_from('<IIII',exe,o+8); secs.append((base+rva,max(vs,rs),ro))
def rd(a,k):
    for s,sz,ro in secs:
        if s<=a<s+sz: return exe[ro+a-s:ro+a-s+k]
    return b''
def res(t):
    b=rd(t,5)
    if b[:1]==b'\xe9': t=t+5+struct.unpack('<i',b[1:5])[0]
    return names.get(t,hex(t))
md=Cs(CS_ARCH_X86,CS_MODE_32)
only=len(sys.argv)>4
for ins in md.disasm(rd(va,n),va):
    s=f"{ins.address:08x} {ins.mnemonic} {ins.op_str}"
    if ins.mnemonic=='call' and ins.op_str.startswith('0x'): s+='  ; '+res(int(ins.op_str,16))
    if only and not (ins.mnemonic=='call' or ins.mnemonic.startswith('j') or 'push 0x' in s): continue
    print(s)
