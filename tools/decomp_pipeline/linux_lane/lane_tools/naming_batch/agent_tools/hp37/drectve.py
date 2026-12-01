#!/usr/bin/env python3
"""drectve.py <head.obj> <new.obj>...pairs: compares the .drectve section contents (linker directives) HEAD v new, per pair. Prints EQUAL / DIFF."""
import sys, struct
def drect(p):
    b = open(p, 'rb').read(); n = struct.unpack_from('<H', b, 2)[0]; oh = struct.unpack_from('<H', b, 16)[0]; out = []
    for i in range(n):
        o = 20 + oh + 40 * i; nm = b[o:o + 8].rstrip(b'\0'); sz, ptr = struct.unpack_from('<II', b, o + 16)
        if nm == b'.drectve': out.append(b[ptr:ptr + sz])
    return out
a = sys.argv[1:]
for i in range(0, len(a), 2):
    h, n = drect(a[i]), drect(a[i + 1]); print('EQUAL' if h == n else 'DIFF', a[i + 1].split('/')[-1], len(h), repr(h[0][:80]) if h else '')
