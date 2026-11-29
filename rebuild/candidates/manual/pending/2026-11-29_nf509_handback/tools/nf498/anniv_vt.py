#!/usr/bin/env python3
"""NF498: slot functions of the RTTI-less TLC vftables that the Anniversary pass named (vt_confirmations.tsv + candidate_names.tsv),
read from the retail .rdata (a dword run of .text pointers from the vftable address). usage: anniv_vt.py <out.tsv>
columns: func_va  tlc_vtable  slot  anniversary_class  source(confirmation|candidate:<confidence>). Addresses and names only."""
import sys, os, re, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rtti498 as R
D = "/home/user/FableDecomp/rebuild/candidates/manual/naming/2026-11-04_anniversary/"
data, secs = R._load(); off = R._mk_off(secs); tlo, thi = R._range(secs, ".text")
vts = []
for l in open(D + "vt_confirmations.tsv").read().splitlines()[1:]:
    f = l.split("\t"); vts.append((f[0], f[1], "confirmation:" + ("string" if f[3].startswith("string") else "strict_order" if f[3].startswith("strict") else "loose_order")))
for l in open(D + "candidate_names.tsv").read().splitlines()[1:]:
    f = l.split("\t")
    m = re.search(r"vtable 0x([0-9A-Fa-f]{8})", f[2] if len(f) > 2 else "")
    if m: vts.append((m.group(1).lower(), f[0], "candidate:" + (f[3] if len(f) > 3 else "")))
rows = []
for vt, cls, src in vts:
    o = off(int(vt, 16))
    if o is None: continue
    i = 0
    while True:
        fn, = struct.unpack_from("<I", data, o + 4 * i)
        if not (tlo <= fn < thi): break
        rows.append(("%08x" % fn, vt, i, cls, src)); i += 1
with open(sys.argv[1], "w") as w:
    w.write("func_va\ttlc_vtable\tslot\tanniversary_class\tsource\n")
    for r in rows: w.write("%s\t%s\t%d\t%s\t%s\n" % r)
print(len(vts), "vtables", len(rows), "slots")
