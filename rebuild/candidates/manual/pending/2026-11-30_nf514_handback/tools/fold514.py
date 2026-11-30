#!/usr/bin/env python3
"""fold514.py (NF514: fold512 with bodies cut at the first int3 padding run to a 16-byte boundary). fold512.py <target hex> [more targets...]: NF514 item 3 (R511-1) fold test, counts and hashes only (no bytes printed or written).
For every function start in rebuild/manifest/functions.tsv the body is the retail bytes up to the next start with trailing int3
(0xCC) padding stripped. For each target it reports the code length, its raw sha1 and a relocation-masked sha1 (the PE .reloc DIR32
slots, or with no .reloc every 4-byte image address in an operand, and every rel32 operand of call / jmp / jcc zeroed, decoded with capstone), and lists every OTHER start whose body has the same
length and the same raw / masked hash. Retail has no ICF (R486-3): a fold needs an equal masked hash."""
import hashlib, struct, sys, csv, os
import capstone

EXE = os.environ["FABLE_EXE"]
ROOT = "/home/user/FableDecomp"
data = open(EXE, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, pe + 6)[0]
optsz = struct.unpack_from("<H", data, pe + 20)[0]
opt = pe + 24
base = struct.unpack_from("<I", data, opt + 28)[0]
reloc_rva, reloc_sz = struct.unpack_from("<II", data, opt + 96 + 5 * 8)
secs = []
for i in range(nsec):
    o = opt + optsz + i * 40
    name = data[o:o + 8].rstrip(b"\0").decode()
    vsz, va, rsz, raw = struct.unpack_from("<IIII", data, o + 8)
    secs.append((name, va, vsz, raw, rsz))

def off(rva):
    for n, va, vsz, raw, rsz in secs:
        if va <= rva < va + max(vsz, rsz):
            return raw + rva - va
    return None

imgsz = struct.unpack_from("<I", data, opt + 56)[0]
relocs = set()
p = off(reloc_rva) if reloc_rva else None
end = p + reloc_sz if p is not None else 0
while p is not None and p < end:
    page, blk = struct.unpack_from("<II", data, p)
    if blk < 8: break
    for k in range((blk - 8) // 2):
        e = struct.unpack_from("<H", data, p + 8 + 2 * k)[0]
        if e >> 12 == 3: relocs.add(base + page + (e & 0xFFF))
    p += blk

starts = sorted({int(r["address"], 16) for r in csv.DictReader(open(ROOT + "/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t") if r.get("address")})
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

def body(va, nxt):
    # NF514: functions.tsv misses some starts (0x008E5FF0 / 0x008E6010 after 0x008E5FB0), so a body ends at the FIRST int3 run that
    # reaches a 16-byte boundary (VC7.1 pads between functions with 0xCC to 16), not only at the next listed start.
    o = off(va - base); b = bytearray(data[o:o + (nxt - va)])
    i = 0
    while i < len(b):
        if b[i] == 0xCC:
            j = i
            while j < len(b) and b[j] == 0xCC: j += 1
            if (va + j) % 16 == 0 or j == len(b): return b[:i]
            i = j
        else: i += 1
    return b

def masked(va, b):
    m = bytearray(b)
    for i in range(len(m)):
        if va + i in relocs: m[i:i + 4] = b"\0\0\0\0"
    for ins in md.disasm(bytes(b), va):
        if not relocs:   # no .reloc in the EXE: mask every 4-byte immediate / displacement that is an image address (DIR32 slots)
            for k in range(ins.size - 3):
                v = struct.unpack_from("<I", ins.bytes, k)[0]
                if base <= v < base + imgsz:
                    s0 = ins.address - va + k; m[s0:s0 + 4] = b"\0\0\0\0"
        if ins.mnemonic == "call" or ins.mnemonic.startswith("j"):
            if ins.size >= 5 and ins.bytes[0] in (0xE8, 0xE9) or (ins.size == 6 and ins.bytes[0] == 0x0F):
                s = ins.address - va + ins.size - 4; m[s:s + 4] = b"\0\0\0\0"
    return m

h = lambda x: hashlib.sha1(bytes(x)).hexdigest()
nxt = {starts[i]: starts[i + 1] for i in range(len(starts) - 1)}
cache = {}
for t in [int(x, 16) for x in sys.argv[1:]]:
    tb = body(t, nxt[t]); tl = len(tb); th, tm = h(tb), h(masked(t, tb))
    same_len = []; raw_eq = []; mask_eq = []
    for s in starts[:-1]:
        if s == t: continue
        b = cache.get(s)
        if b is None: b = cache[s] = body(s, nxt[s])
        if len(b) != tl: continue
        same_len.append(s)
        if h(b) == th: raw_eq.append(s)
        if h(masked(s, b)) == tm: mask_eq.append(s)
    print(f"{t:08x}\tlen={tl}\traw_sha1={th}\tmasked_sha1={tm}\tsame_len={len(same_len)}\traw_eq={len(raw_eq)}\tmasked_eq={len(mask_eq)}"
          f"\traw_eq_at={','.join('%08x' % x for x in raw_eq) or '-'}\tmasked_eq_at={','.join('%08x' % x for x in mask_eq) or '-'}")
