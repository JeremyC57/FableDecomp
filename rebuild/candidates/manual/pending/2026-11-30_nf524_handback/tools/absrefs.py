#!/usr/bin/env python3
"""absrefs.py <target-hex>...: every 4-byte little-endian absolute reference to a target VA in any Fable.exe section, with the containing
catalogued function start (auto-re-candidates.tsv) for code-section hits. Prints addresses only (no bytes)."""
import os, sys, struct, bisect
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; oh = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]; so = pe + 24 + oh
secs = []
for i in range(ns):
    o = so + 40 * i; name = exe[o:o+8].rstrip(b'\0').decode(); vs, va, rs, rp = struct.unpack_from('<IIII', exe, o + 8); ch = struct.unpack_from('<I', exe, o + 36)[0]
    secs.append((name, base + va, exe[rp:rp + min(vs, rs)], ch & 0x20))
starts = []
for ln in open('/home/user/FableDecomp/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace'):
    f = ln.split('\t')
    try: starts.append((int(f[0], 16), f[1] if len(f) > 1 else ''))
    except Exception: pass
starts.sort(); keys = [s for s, _ in starts]
for t in sys.argv[1:]:
    T = int(t, 16); pat = struct.pack('<I', T); n = 0
    for name, va, b, code in secs:
        i = b.find(pat)
        while i >= 0:
            s = va + i; ctx = ''
            if code:
                k = bisect.bisect_right(keys, s) - 1; ctx = 'in %08x %s' % (starts[k][0], starts[k][1][:80]) if k >= 0 else ''
            print('%08x\t%s\t%08x\t%s' % (T, name, s, ctx)); n += 1
            i = b.find(pat, i + 1)
    print('# %08x: %d refs' % (T, n))
