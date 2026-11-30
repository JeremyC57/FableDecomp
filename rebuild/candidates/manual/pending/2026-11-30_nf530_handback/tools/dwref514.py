#!/usr/bin/env python3
"""dwref514.py <target hex...>: every 4-byte little-endian occurrence of the target VA in the retail image (any section), reported as
the containing section and VA, and for .text hits the containing function start (functions.tsv). Addresses only, no bytes."""
import struct, sys, os, csv, bisect
EXE = os.environ["FABLE_EXE"]; R = "/home/user/FableDecomp"; d = open(EXE, "rb").read()
pe = struct.unpack_from("<I", d, 0x3C)[0]; n = struct.unpack_from("<H", d, pe + 6)[0]; osz = struct.unpack_from("<H", d, pe + 20)[0]
opt = pe + 24; base = struct.unpack_from("<I", d, opt + 28)[0]
starts = sorted({int(r["address"], 16) for r in csv.DictReader(open(R + "/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t") if r.get("address")})
secs = []
for i in range(n):
    o = opt + osz + i * 40; secs.append((d[o:o + 8].rstrip(b"\0").decode(), *struct.unpack_from("<IIII", d, o + 8)))
for t in sys.argv[1:]:
    v = int(t, 16); pat = struct.pack("<I", v); hits = []
    for nm, vsz, va, rsz, raw in secs:
        blob = d[raw:raw + rsz]; k = blob.find(pat)
        while k >= 0:
            hv = base + va + k; fn = ""
            if nm == ".text":
                j = bisect.bisect_right(starts, hv) - 1; fn = " in %08x" % starts[j] if j >= 0 else ""
            hits.append("%s %08x%s" % (nm, hv, fn)); k = blob.find(pat, k + 1)
    print("%08x\t%d\t%s" % (v, len(hits), "; ".join(hits[:20])))
