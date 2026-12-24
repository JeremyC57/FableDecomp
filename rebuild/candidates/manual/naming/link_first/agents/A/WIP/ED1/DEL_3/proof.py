"""proof.py : README table: constructor -> class table it stores (RTTI name) -> slot 0 -> deleting destructor -> destructor; and the member offsets the destructor uses in Fable.exe"""
import os,re,struct,sys,subprocess
K=os.environ['KEEP']; sys.path.insert(0,K); from gdt import rd
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
md=Cs(CS_ARCH_X86,CS_MODE_32); u=lambda a:struct.unpack('<I',rd(a,4))[0]
def rtti(v):
    try:
        col=u(v-4); td=u(col+12); s=rd(td+8,80); return s.split(b'\0')[0].decode()
    except Exception as e: return '?'
HN={'0066c2f0','006ca760','007b2720','009005ec','0090190f','00903456'}
P=[l.split() for l in open(K+'/DEL_3/pairs.txt') if l.strip() and l[0]!='#']
print('| constructor | class table it stores (RTTI name) | slot 0 | which calls | offsets the destructor uses |\n|---|---|---|---|---|')
for a,s,p,d,m in P:
    c=re.search(r'_G(\w+)@@',s)[1]; n=int(p,16); T=[]
    for i in md.disasm(rd(n,0x200),n):
        q=re.search(r'dword ptr \[\w+\], (0x12[0-9a-f]{5})$',i.op_str)
        if i.mnemonic=='mov' and q: T.append(int(q[1],16))
        if i.mnemonic=='ret': break
    t=next((x for x in T if c in rtti(x)),T[0] if T else 0); s0=u(t) if t else 0
    call=next((i.op_str for i in md.disasm(rd(s0,40),s0) if i.mnemonic=='call'),'?')
    off=[]
    for i in md.disasm(rd(int(d,16),0x100),int(d,16)):
        q=re.search(r'\[(?:ecx|esi|ebx|edi) \+ (0x[0-9a-f]+|\d+)\]',i.op_str)
        if i.mnemonic in('lea','mov') and q: off.append('+'+q[1])
        if i.mnemonic in('jmp','ret') and i.op_str.startswith('0x') or i.mnemonic=='ret': off.append('then %s'%i.op_str); break
    ok=(s0==int(a,16) and int(call,16)==int(d,16))
    print('| 0x%s | 0x%08X `%s` | 0x%08X | 0x%08X%s | %s |'%(p.upper(),t,rtti(t),s0,int(call,16),'' if ok else ' MISMATCH',' '.join(off)))
