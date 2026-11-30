#!/usr/bin/env python3
"""binders512.py <target hex> <binder hex>...: NF513 item 3 (R511-1). For each binder, disassemble its retail body (functions.tsv start to the
next start, capstone) and report every call / jmp to <target>: the instruction kind (call or tail jmp), and the `this` the target receives,
as an offset from the binder's own `this` (ecx at entry), tracked through the register moves before the call (mov r,ecx / lea ecx,[r+N] /
mov ecx,r / add ecx,N); `--all`: every direct call, with its callee address. Prints mnemonics and offsets only (no bytes)."""
import struct, sys, csv, os
import capstone
EXE = os.environ["FABLE_EXE"]; ROOT = "/home/user/FableDecomp"
data = open(EXE, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]; nsec = struct.unpack_from("<H", data, pe + 6)[0]
optsz = struct.unpack_from("<H", data, pe + 20)[0]; opt = pe + 24; base = struct.unpack_from("<I", data, opt + 28)[0]
secs = []
for i in range(nsec):
    o = opt + optsz + i * 40; vsz, va, rsz, raw = struct.unpack_from("<IIII", data, o + 8); secs.append((va, vsz, raw, rsz))
def off(rva):
    for va, vsz, raw, rsz in secs:
        if va <= rva < va + max(vsz, rsz): return raw + rva - va
starts = sorted({int(r["address"], 16) for r in csv.DictReader(open(ROOT + "/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t") if r.get("address")})
nxt = {starts[i]: starts[i + 1] for i in range(len(starts) - 1)}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
ALL = "--all" in sys.argv; sys.argv = [x for x in sys.argv if x != "--all"]
tgt = int(sys.argv[1], 16)
for b in [int(x, 16) for x in sys.argv[2:]]:
    o = off(b - base); code = data[o:o + nxt[b] - b]
    reg = {"ecx": 0}          # register -> offset from the binder's this (None = unknown)
    hits = []
    for ins in md.disasm(code, b):
        m, ops = ins.mnemonic, ins.op_str
        if m in ("call", "jmp") and ops.startswith("0x") and (int(ops, 16) == tgt or (ALL and m == "call")):
            hits.append(f"{'tail-jmp' if m == 'jmp' else 'call'} {int(ops, 16):08x} at +0x{ins.address - b:x}: this+0x{reg.get('ecx'):x}" if reg.get("ecx") is not None else f"{m} at +0x{ins.address - b:x}: this unknown")
            if m == "call": reg = {k: v for k, v in reg.items() if k in ("esi", "edi", "ebx", "ebp")}
            continue
        if m == "ret" or m == "int3": break
        p = [x.strip() for x in ops.split(",")]
        if m == "mov" and len(p) == 2 and p[0] in ("ecx", "esi", "edi", "ebx", "eax", "edx") and p[1] in reg:
            reg[p[0]] = reg[p[1]]
        elif m == "lea" and len(p) == 2 and p[0] in ("ecx", "esi", "edi", "eax", "edx") and p[1].startswith("[") and p[1].endswith("]"):
            e = p[1][1:-1].replace(" ", ""); r, _, d = e.partition("+")
            if r in reg and reg[r] is not None and (not d or d.startswith("0x") or d.isdigit()):
                reg[p[0]] = reg[r] + (int(d, 0) if d else 0)
            else: reg[p[0]] = None
        elif m == "add" and len(p) == 2 and p[0] in reg and reg[p[0]] is not None and (p[1].startswith("0x") or p[1].isdigit()):
            reg[p[0]] += int(p[1], 0)
        elif m == "call":
            reg = {k: v for k, v in reg.items() if k in ("esi", "edi", "ebx", "ebp")}
        elif len(p) >= 1 and p[0] in reg and m not in ("push", "cmp", "test"):
            reg[p[0]] = None
    print(f"{b:08x}\tlen={nxt[b] - b}\t" + ("; ".join(hits) if hits else "NO_CALL_TO_TARGET"))
