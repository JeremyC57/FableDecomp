#!/usr/bin/env python3
"""vtstore512.py <func hex>...: NF514 item 3: every `mov dword ptr [reg(+off)], imm32` in a retail function whose immediate is a vftable
address listed in rebuild/manifest/rtti-vtables-full.tsv; prints the store offset and the table's class (no bytes)."""
import struct, sys, csv, os
import capstone
EXE = os.environ["FABLE_EXE"]; ROOT = "/home/user/FableDecomp"; data = open(EXE, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]; nsec = struct.unpack_from("<H", data, pe + 6)[0]
optsz = struct.unpack_from("<H", data, pe + 20)[0]; opt = pe + 24; base = struct.unpack_from("<I", data, opt + 28)[0]
secs = [struct.unpack_from("<IIII", data, opt + optsz + i * 40 + 8) for i in range(nsec)]
def off(rva):
    for vsz, va, rsz, raw in secs:
        if va <= rva < va + max(vsz, rsz): return raw + rva - va
vt = {}
for r in csv.DictReader(open(ROOT + "/rebuild/manifest/rtti-vtables-full.tsv"), delimiter="\t"): vt.setdefault(int(r["vtable_va"], 16), r["class"])
starts = sorted({int(r["address"], 16) for r in csv.DictReader(open(ROOT + "/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t") if r.get("address")})
nxt = {starts[i]: starts[i + 1] for i in range(len(starts) - 1)}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
for f in [int(x, 16) for x in sys.argv[1:]]:
    o = off(f - base); out = []
    for ins in md.disasm(data[o:o + nxt[f] - f], f):
        if ins.mnemonic == "mov" and len(ins.operands) == 2 and ins.operands[0].type == capstone.x86.X86_OP_MEM and ins.operands[1].type == capstone.x86.X86_OP_IMM:
            v = ins.operands[1].imm & 0xFFFFFFFF
            if v in vt: out.append(f"+0x{ins.address - f:x}: [{ins.reg_name(ins.operands[0].mem.base)}+0x{ins.operands[0].mem.disp:x}] <- vftable {v:08x} ({vt[v]})")
    print(f"{f:08x}\t" + ("; ".join(out) or "NO_VFTABLE_STORE"))
