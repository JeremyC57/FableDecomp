#!/usr/bin/env python3
"""callsites518.py <hexaddr...>: every E8 / E9 rel32 site in retail .text targeting each address, plus every 4-byte absolute
occurrence of the address in the image (data / push operands). Prints addresses only (no bytes)."""
import os, struct, sys
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]; so = pe + 24 + opt
secs = []
for i in range(nsec):
    n, vs, va, rs, ro = struct.unpack_from('<8sIIII', exe, so + 40 * i); secs.append((n.rstrip(b'\0').decode(), va, vs, ro, rs))
for t in [int(x, 16) for x in sys.argv[1:]]:
    print('# target %08x' % t)
    for n, va, vs, ro, rs in secs:
        d = exe[ro:ro + rs]
        if n == '.text':
            for i in range(len(d) - 5):
                if d[i] in (0xE8, 0xE9):
                    tgt = base + va + i + 5 + struct.unpack_from('<i', d, i + 1)[0]
                    if tgt == t: print('%s\t%08x\t%s' % ('call' if d[i] == 0xE8 else 'jmp', base + va + i, n))
        k = struct.pack('<I', t); j = d.find(k)
        while j >= 0:
            print('abs\t%08x\t%s' % (base + va + j, n)); j = d.find(k, j + 1)
