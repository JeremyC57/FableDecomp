"""c2own.py <va>... : which c2.dll functions (call targets) contain the given addresses (recursive descent from every call target)."""
import sys, os, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "c2", "c2.dll"), "rb").read()
B = 0x10700000; END = 0x10700000 + 0x160000
want = [int(a, 16) for a in sys.argv[1:]]
md = Cs(CS_ARCH_X86, CS_MODE_32)
ents = set()
for off in range(0x1000, 0x160000):
    if d[off] == 0xe8:
        t = off + 5 + struct.unpack_from('<i', d, off + 1)[0] + B
        if B + 0x1000 <= t < END: ents.add(t)
cache = {}
def ins(va):
    if va not in cache:
        try:
            a, size, m, o = next(md.disasm_lite(d[va - B: va - B + 16], va)); cache[va] = (size, m, o)
        except StopIteration: cache[va] = None
    return cache[va]
for e in sorted(ents):
    seen = set(); work = [e]
    while work:
        va = work.pop()
        while va not in seen and len(seen) < 6000:
            i = ins(va)
            if not i: break
            seen.add(va); size, m, o = i
            if m[0] == 'j' or m.startswith('loop'):
                if o.startswith('0x'): work.append(int(o, 16))
                if m == 'jmp': break
            elif m.startswith('ret') or m == 'int3': break
            va += size
    for w in want:
        if w in seen: print(hex(w), 'in function', hex(e), len(seen))
