#!/usr/bin/env python3
"""pk503.py <obj> <symbol> <address>: grade one COMDAT copy an object defines against the retail function at <address> (catalog bytes,
masked at relocation fields; size and bytes), printing EQ / SIZE / BYTES_DIFF and the relocation -> retail target list (RHP5-9 pk)."""
import sys, os, struct
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, W + "/tools"); import nf
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline"); import reloc_identity as RI
obj, sym, t = sys.argv[1:4]
b = bytes.fromhex(nf.catalog()[t]["bytes"])
while b and b[-1] in (0xCC, 0x90): b = b[:-1]
secs, sl = nf.coff(obj)
hit = [(v, s_) for i, n, v, s_, typ, scl in sl if n == sym and s_ > 0]
v, s_ = hit[0]; sec = secs[s_ - 1]; fn = sec["data"][v:]
while fn and fn[-1] in (0xCC, 0x90) and len(fn) > len(b): fn = fn[:-1]
if len(fn) != len(b): print("SIZE %dv%d" % (len(fn), len(b))); sys.exit()
mask = bytearray(len(b)); rel = []
for off, s2, typ in sec["rel"]:
    o = off - v
    for k in range(4): mask[o + k] = 1
    rel.append((o, s2, "%08x" % RI.retail_target(int(t, 16), o, "DISP32" if typ == 0x14 else "dir32", b, fn)))
print("EQ" if all(mask[i] or fn[i] == b[i] for i in range(len(b))) else "BYTES_DIFF", rel)
