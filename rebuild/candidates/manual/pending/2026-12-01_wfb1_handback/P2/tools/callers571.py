#!/usr/bin/env python3
"""callers571.py <hex target>...: retail E8/E9 rel32 sites in Fable.exe .text targeting each address, mapped to the landed catalog row
whose [start, start+len) holds the site (auto-re-candidates.tsv lengths when present, else the nearest lower landed row). Read only."""
import os, sys, struct, bisect, re
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; osz = struct.unpack_from('<H', exe, pe + 20)[0]
base = 0x400000; secs = []
for i in range(ns):
    o = pe + 24 + osz + 40 * i; name = exe[o:o+8].rstrip(b'\0'); vs, va, rs, rp = struct.unpack_from('<IIII', exe, o + 8)
    secs.append((name, va, vs, rp, rs))
ps = open('/home/user/FableDecomp/rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read()
landed = sorted({int(a, 16) for a in re.findall(r"Address = '([0-9a-fA-F]{8})'", ps)})
for t in [int(x, 16) for x in sys.argv[1:]]:
    hits = []
    for name, va, vs, rp, rs in secs:
        if name != b'.text': continue
        d = exe[rp:rp + rs]
        for i in range(len(d) - 5):
            if d[i] in (0xE8, 0xE9):
                rel = struct.unpack_from('<i', d, i + 1)[0]; src = base + va + i
                if src + 5 + rel == t: hits.append(src)
    for h in hits:
        k = bisect.bisect_right(landed, h) - 1
        print('%08x' % t, '%08x' % h, 'row %08x' % landed[k] if k >= 0 else '-')
