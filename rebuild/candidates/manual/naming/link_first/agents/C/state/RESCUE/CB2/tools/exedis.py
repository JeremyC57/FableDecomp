"""exedis.py EXE PDB(names file or -) VA [LEN]: disassembly of a donor function with call targets named from research/pdbnames."""
import sys,struct,re,os
from capstone import *
exe,names,va,n=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4]) if len(sys.argv)>4 else 400
b=open(exe,'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; os_=struct.unpack_from('<H',b,pe+20)[0]; ib=struct.unpack_from('<I',b,pe+52)[0]
sec=[struct.unpack_from('<IIII',b,pe+24+os_+40*i+8) for i in range(ns)]
print('base %x'%ib,['%x+%x'%(s[1],s[0]) for s in sec][:5])
def rd(v,k):
    r=v-ib
    for vs,rva,rs,rp in sec:
        if rva<=r<rva+max(vs,rs): return b[rp+r-rva:rp+r-rva+k]
N={}
if names!='-':
    for l in open(names,errors='replace'):
        m=re.search(r'([0-9a-fA-F]{8})\W+(\?\S+)',l)
        if m: N.setdefault(int(m[1],16),m[2])
def nm(t):
    if t in N: return N[t]
    c=rd(t,5)
    if c and c[0]==0xe9: t2=t+5+struct.unpack('<i',c[1:])[0]; return '-> %x %s'%(t2,N.get(t2,'?'))
    return '?'
for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(rd(va,n),va):
    s=''
    if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): s=nm(int(i.op_str,16))
    print('%x %s %s   %s'%(i.address,i.mnemonic,i.op_str,s))
    if i.mnemonic=='ret': break
