"""objcmp.py <obj> <tag> -- diagnostic: disassemble the leaf from an object made by a c2 what-if run and count differing lines vs retail (not a grade; the object is not a plain compile)."""
import sys, os, csv, difflib, re
csv.field_size_limit(10**8)
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline")
import verify_and_land as V
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
W=os.environ['W']; leaf='?InitialiseFromFileData@C3DMeshStats@@QAE_NABVCCharString@@ABVC3DMeshFile@@_NPAVCMovableResourceMemoryPool@@@Z'
r = V.obj_text(sys.argv[1], leaf)
b = r[0] if isinstance(r, tuple) else r
md = Cs(CS_ARCH_X86, CS_MODE_32)
ours=[f"{i.address:08x} {i.mnemonic} {i.op_str}" for i in md.disasm(bytes(b), 0xa2f740)]
open(W+'/c2/'+sys.argv[2]+'.txt','w').write("\n".join(ours)+"\n")
ret=[l[:9]+l[30:].rstrip() for l in open(W+'/dis_all.txt') if l[:8]>='00a2f740' and l[:8]<'00a3032b']
def norm(l, regs):
    s=l[9:]
    s=re.sub(r'0x[0-9a-f]{5,}','ADDR',s)
    s=re.sub(r'(call|j[a-z]+) \S+',r'\1 T',s)
    s=re.sub(r'esp \+ 0x[0-9a-f]+','esp+N',s)
    if regs: s=re.sub(r'\b(e?[abcd]x|e?[sd]i|e?bp|[abcd][lh])\b','R',s)
    return s
for regs in (False, True):
    A=[norm(l,regs) for l in ret]; B=[norm(l,regs) for l in ours]
    sm=difflib.SequenceMatcher(None,A,B,autojunk=False)
    d=sum(max(i2-i1,j2-j1) for t,i1,i2,j1,j2 in sm.get_opcodes() if t!='equal')
    print(sys.argv[2], 'bytes', len(b), 'retail lines', len(A), 'ours', len(B), ('struct' if regs else 'reg-level'), 'differing lines', d)
print('\n'.join(ours[:12]))
