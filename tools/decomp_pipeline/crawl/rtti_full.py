#!/usr/bin/env python3
"""Every (vftable, slot) pair of the retail RTTI vftables, not only the first vftable per function (crawl/rtti.py keeps one row per
unique func_va via slots.setdefault, so a function in several vftables -- inherited slots, ICF-folded stubs -- shows one class only).
usage: FABLE_EXE=... rtti_full.py [out.tsv]  (default rebuild/manifest/rtti-vtables-full.tsv; NF498, R498-1)
   columns: class vtable_va slot func_va col_offset mangled_type n_vftables_of_func"""
import sys, os, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rtti as R
data, secs = R._load(); off = R._mk_off(secs)
slots, vtables, cols, typedesc = R.build()
tlo, thi = R._range(secs, ".text"); starts = R._starts()
rows = []
for name, sva, vsz, rp, rs in secs:
    if name not in (".data", ".rdata"): continue
    base = R.IMAGE_BASE + sva; blob = data[rp:rp + rs]; n = len(blob) - 4; o = 0
    while o < n:
        v, = struct.unpack_from("<I", blob, o)
        if v in cols:
            co = off(v); coloff = struct.unpack_from("<I", data, co + 4)[0] if co is not None else -1
            vt = base + o + 4; k = o + 4; idx = 0
            while k + 4 <= len(blob):
                fn, = struct.unpack_from("<I", blob, k)
                if not (tlo <= fn < thi) or R.ends_table(fn, struct.unpack_from("<I", blob, min(k + 4, n))[0], starts): break   # a string behind the table is no slot
                rows.append((R.demangle_class(cols[v]), vt, idx, fn, coloff, cols[v])); idx += 1; k += 4
            o = k; continue
        o += 4
cnt = collections.Counter(r[3] for r in rows)
out = sys.argv[1] if len(sys.argv) > 1 else str(R.Path(__file__).resolve().parents[3] / "rebuild/manifest/rtti-vtables-full.tsv")
with open(out, "w") as f:
    f.write("class\tvtable_va\tslot\tfunc_va\tcol_offset\ttype_descriptor\tn_slots_of_func\n")
    for c, vt, i, fn, co, td in sorted(rows, key=lambda r: (r[1], r[2])):
        f.write("%s\t%08x\t%d\t%08x\t%d\t%s\t%d\n" % (c, vt, i, fn, co, td, cnt[fn]))
print("slots", len(rows), "unique funcs", len(cnt), "funcs in >1 slot", sum(1 for x in cnt.values() if x > 1))
