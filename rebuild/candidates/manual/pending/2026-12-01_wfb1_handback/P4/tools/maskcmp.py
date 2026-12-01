#!/usr/bin/env python3
"""maskcmp.py <head.obj> <new.obj> <head leaf> <new leaf>: the baked-address form of the leaf comparison (wfb1). The leaf text sections
HEAD v new must be byte-equal outside the relocation fields of the NEW object; every HEAD relocation must reappear at the same offset and
type (symbol renames listed); each relocation only the new object has is printed with its symbol, type and the 32-bit value HEAD's bytes
hold at that offset (the baked address). No bytes are printed. Verdict MASKED_EQUAL / MASKED_DIFF."""
import sys, struct, os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'objcmp569.py')).read().split("h, n, hl, nl = sys.argv[1:5]")[0]
exec(src)
h, n, hl, nl = sys.argv[1:5]
hn, hs = leafsec(h, hl); nn, ns = leafsec(n, nl)
print('head leaf', hn, len(hs['data']) if hs else None); print('new  leaf', nn, len(ns['data']) if ns else None)
if not hs or not ns or len(hs['data']) != len(ns['data']): print('MASKED_DIFF length'); sys.exit()
hr = {a: (s, t) for a, s, t in hs['rel']}; nr = {a: (s, t) for a, s, t in ns['rel']}
mask = set()
for a in nr: mask.update(range(a, a + 4))
diff = [i for i in range(len(hs['data'])) if hs['data'][i] != ns['data'][i] and i not in mask]
ok = not diff
for a, (s, t) in sorted(hr.items()):
    if a not in nr or nr[a][1] != t: print('HEAD_RELOC_LOST', hex(a), s); ok = False
    elif nr[a][0] != s: print('RENAME', hex(a), s, '->', nr[a][0])
for a, (s, t) in sorted(nr.items()):
    if a not in hr:
        v = struct.unpack_from('<I', hs['data'], a)[0]; z = struct.unpack_from('<I', ns['data'], a)[0]
        print('NEW_RELOC off=%s type=%s sym=%s head_immediate=0x%08X new_addend=%d' % (hex(a), {6: 'DIR32', 0x14: 'REL32'}.get(t, hex(t)), s, v, z))
print('MASKED_EQUAL' if ok else 'MASKED_DIFF', 'unmasked_diff_bytes=%d' % len(diff), 'relocs head=%d new=%d' % (len(hr), len(nr)))
