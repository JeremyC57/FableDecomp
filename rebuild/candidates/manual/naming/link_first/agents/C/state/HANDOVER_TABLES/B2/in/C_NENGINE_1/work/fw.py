"""fw.py NAMESTART: full debug disassembly from FableWin.exe with call names"""
import sys
src=open('SCRATCH/lanes/CB3/gs/g3/calls.py').read().split('def name(t):')
sys.dont_write_bytecode=True
exec(src[0]); 
def name(t):
    for _ in range(3):
        if t in N: return N[t]
        k=off(t)
        if k and d[k]==0xe9: t=t+5+struct.unpack_from('<i',d,k+1)[0]
        else: break
    return N.get(t,hex(t))
for i in md.disasm(d[p:p+6000],a):
    s=i.op_str
    if i.mnemonic=='call' and s.startswith('0x'): s=name(int(s,16))[:110]
    print('%x %s %s'%(i.address,i.mnemonic,s))
    if i.mnemonic=='ret': break
