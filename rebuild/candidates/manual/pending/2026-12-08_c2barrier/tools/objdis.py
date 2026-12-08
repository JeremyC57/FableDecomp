"""objdis.py <obj> <leaf> <base_va> <out.dis> : disassemble one function of an object (diagnostic; for what-if objects)."""
import sys, os
sys.path.insert(0, os.environ["FABLE_ROOT"] + "/tools/decomp_pipeline")
import verify_and_land as V
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
r = V.obj_text(sys.argv[1], sys.argv[2]); b = r[0] if isinstance(r, tuple) else r
md = Cs(CS_ARCH_X86, CS_MODE_32)
L = [f"{i.address:08x}  {i.bytes.hex():22} {i.mnemonic} {i.op_str}" for i in md.disasm(bytes(b), int(sys.argv[3], 16))]
open(sys.argv[4], "w").write("\n".join(L) + "\n"); print(len(b), "bytes"); print("\n".join(L[:8]))
