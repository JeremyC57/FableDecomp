import sys,os,struct
sys.path.insert(0,os.environ['S']+'/research/pe')
exec(open(os.environ['S']+'/research/pe/who.py').read().split('\nfor ')[0]) if 0 else None
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
d=open(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(n)]
def rd(va,k):
    r=va-0x400000
    for vs,v,rs,p in sec:
        if v<=r<v+max(vs,rs): return d[p+r-v:p+r-v+k]
    return b''
m=Cs(CS_ARCH_X86,CS_MODE_32)
for a in sys.argv[1:]:
    va=int(a,16); out=[]; n=0; calls=[]
    for i in m.disasm(rd(va,900),va):
        n+=1
        if i.mnemonic=='push' and i.op_str.startswith('0x') and int(i.op_str,16)>0x1200000:
            s=rd(int(i.op_str,16),90).split(b'\0')[0]
            if len(s)>4 and all(32<=c<127 for c in s): out.append(s.decode())
        if i.mnemonic.startswith('ret') and rd(i.address+i.size,1) in (b'\xcc',b'\x90'): break
        if i.mnemonic=='int3': break
    print(a,hex(i.address-va),sorted(set(out)))
