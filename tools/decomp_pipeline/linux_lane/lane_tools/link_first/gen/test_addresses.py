#!/usr/bin/env python3
"""test_addresses.py [--count N] <the arguments of find_addresses.py without --out>
Deliberate mistakes for find_addresses.py: in N (60) objects one relocation is taken away and retail's address written in its place as a number, as a row
with a plain address has it: calls of the four-byte absolute kind, stores of class tables, variables, words of data. Each must be reported at its place,
with its value, and nothing new anywhere else. An address that stands across two instructions must not be reported."""
import collections
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import find_addresses as F
import lkcommon as L
import uses as U

G, fails = U.G, 0
argv = sys.argv[1:]
count = 60
if "--count" in argv:
    i = argv.index("--count")
    count = int(argv[i + 1])
    del argv[i:i + 2]
a = F.arguments(argv + ["--out", os.devnull])


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def spoil(p, kinds):
    """(object, changed bytes, (section, offset), value) with one relocation of a kind that is still wanted turned into a number, else None"""
    o = os.path.basename(p)[:-4]
    b = open(p, "rb").read()
    ob = L.Obj(b)
    got, rel = U.places(o, ob)
    for (sec, off), ps in sorted(got.items()):
        code, d = ob.secs[sec - 1][9] & 0x20, ob.data(sec)
        for end, va, _, _, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                if not off <= ra < end or rt != 6 or ob.syms[si][0].startswith("$"):
                    continue
                t = U.target(G["pe"], d, ra, rt, va + ra - off)
                if t is None or t not in known or not t & 0xFFFF:
                    continue
                kind = ("code: " if code else "data: ") + known[t][0]
                if kinds[kind] >= count // 4:
                    continue
                s = ob.secs[sec - 1]
                table, n = s[5], s[7]
                c = bytearray(b)
                k = next(k for k in range(n) if struct.unpack_from("<I", b, table + 10 * k)[0] == ra + s[2])
                c[table + 10 * k:table + 10 * n] = c[table + 10 * (k + 1):table + 10 * n] + bytes(10)
                struct.pack_into("<H", c, 20 + struct.unpack_from("<H", b, 16)[0] + 40 * (sec - 1) + 32, n - 1)
                struct.pack_into("<I", c, s[4] + ra, t)
                kinds[kind] += 1
                return o, bytes(c), (o, sec, ra), t
    return None


paths, known, seen, ctx = F.prepare(a)
kinds, made = collections.Counter(), []
for p in paths:
    if len(made) < count and (x := spoil(p, kinds)):
        made.append(x)
say(len(made) >= min(count, 20), f"relocations turned into numbers: {len(made)} (" + ", ".join(f"{k} {n}" for k, n in sorted(kinds.items())) + ")")
path = {os.path.basename(p)[:-4]: p for p in paths}
before = {(x[0], x[1]) for x in F.search([(m[0], open(path[m[0]], "rb").read()) for m in made], known, ctx, a.jobs) if x[4] != "unknown"}
after = {(x[0], x[1]) for x in F.search([(m[0], m[1]) for m in made], known, ctx, a.jobs) if x[4] != "unknown"}
want = {(m[2], m[3]) for m in made}
say(want <= after, f"reported {len(want & after)} of {len(want)}" + "".join("\n      missing " + str(x) for x in sorted(want - after)[:5]))
say(after - before <= want, f"other new reports: {len(after - before - want)}")
t = next(t for t in sorted(known) if known[t][0] == "variable" and t & 0xFFFF)
v = struct.pack("<I", t)


def image(code):
    """an object with one function of these bytes"""
    return coffedit.image([(".text", 0x60000020, code, [])], [("_f", 0, 0)])


G["lo"], G["hi"] = G["pe"].base + 0x1000, 0x7FFFFFFF
whole = b"\xb8" + v + b"\xc3"                             # mov eax, address
split = b"\x68\x00\x00" + v[:2] + b"\x68" + v[2:] + b"\x00\x00\xc3"
say([x[3] for x in F.words(("t", image(whole)))] == [t], "an address in one operand is read")
say(t not in [x[3] for x in F.words(("t", image(split)))], "the same bytes spread over two operands are not")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
