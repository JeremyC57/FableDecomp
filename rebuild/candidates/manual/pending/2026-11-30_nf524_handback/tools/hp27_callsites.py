#!/usr/bin/env python3
"""callsites.py <target-hex>...: every `call rel32` / `jmp rel32` in Fable.exe's code sections whose target is a given address, with the
containing landed / catalogued function (rebuild/oracles/auto-re-candidates.tsv starts). Prints addresses only (no bytes)."""
import os, sys, struct, bisect, csv
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; oh = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]; so = pe + 24 + oh
secs = []
for i in range(ns):
    o = so + 40 * i; vs, va, rs, rp, ch = struct.unpack_from('<IIII', exe, o + 8) + (struct.unpack_from('<I', exe, o + 36)[0],)
    if ch & 0x20: secs.append((base + va, exe[rp:rp + min(vs, rs)]))
starts = []
for ln in open('/home/user/FableDecomp/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace'):
    f = ln.split('\t')
    try: starts.append((int(f[0], 16), f[1] if len(f) > 1 else ''))
    except Exception: pass
starts.sort(); keys = [s for s, _ in starts]
for t in sys.argv[1:]:
    T = int(t, 16); n = 0
    for va, b in secs:
        for i in range(len(b) - 5):
            if b[i] in (0xE8, 0xE9) and va + i + 5 + struct.unpack_from('<i', b, i + 1)[0] == T:
                s = va + i; k = bisect.bisect_right(keys, s) - 1
                print('%08x\t%s\t%08x\tin %08x %s' % (T, 'call' if b[i] == 0xE8 else 'jmp', s, starts[k][0] if k >= 0 else 0, starts[k][1][:80] if k >= 0 else '')); n += 1
    print('# %08x: %d sites' % (T, n))
