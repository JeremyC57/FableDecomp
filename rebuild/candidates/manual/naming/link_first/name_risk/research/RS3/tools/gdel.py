"""Shape of a retail scalar deleting destructor: gdel(addr) -> list of called names (operator delete left out), vftable stores, bytes"""
from slots import *
try:
    import capstone; _cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
except ImportError: _cs=None
DEL='00bfe9bc'
def gdel(a,maxn=400):
    calls=[];st=[];n=0;p=int(a,16); far=p
    for i in _cs.disasm(pe.read(p,maxn),p):
        n=i.address+i.size-p
        if i.mnemonic=='call': calls.append('%08x'%int(i.op_str,16) if i.op_str.startswith('0x') else i.op_str)
        if i.mnemonic[0]=='j' and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if i.mnemonic=='jmp' and not p<=t<p+maxn: calls.append('%08x'%t); break
            far=max(far,t)
        if i.mnemonic=='mov' and i.op_str.startswith('dword ptr [') and i.op_str.split(', ')[-1].startswith('0x12'): st.append(int(i.op_str.split(', ')[-1],16))
        if i.mnemonic.startswith('ret') and i.address>=far: break
    return [c for c in calls if c!=DEL],st,n
