#!/usr/bin/env python3
"""test_exe.py --work <folder outside every git tree> [--only <words of one mistake>] <the arguments of check_exe.py without --out>
Deliberate mistakes in copies of the linked exe: each must give an error of its own kind that the exe as it is does not give. A header field, the entry point, a
byte of a resource, an export directory, the start-up pointers exchanged, one of them doubled, a byte of a row, a call that ends at another function, the last letter of a text, a use of the variable next to the right one."""
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_exe as C
import gen_exe as X
import gen_vars as V
import lkcommon as L

argv = sys.argv[1:]
only = argv[argv.index("--only") + 1] if "--only" in argv else ""
argv = [x for i, x in enumerate(argv) if x != "--only" and (not i or argv[i - 1] != "--only")]
i = argv.index("--work")
work = argv[i + 1]
argv = argv[:i] + argv[i + 2:]
if not X.outside_git(work):
    sys.exit("refused: --work lies in a git tree")
os.makedirs(work, exist_ok=True)
val = lambda k: argv[argv.index(k) + 1]
base, fails = open(val("--built"), "rb").read(), 0


def errors(b=None):
    a = list(argv)
    if b is not None:
        open(work + "/changed.exe", "wb").write(b)
        a[a.index("--built") + 1] = work + "/changed.exe"
    found = []
    C.print = lambda *x: found.append(" ".join(map(str, x)))
    try:
        C.main(a + ["--out", work + "/check"])
    finally:
        del C.print
    n = int(re.search(r"(\d+) errors", found[-1]).group(1)) if "errors" in found[-1] else 0
    lists = {f: set(open(f"{work}/check/{f}.tsv", encoding="utf-8").read().splitlines()) for f in ("rows", "uses", "values")}
    return n, [x[9:] for x in found if x.startswith("  error:")], lists, found


def patch(va, b):
    o = pe.off(va)
    return base[:o] + b + base[o + len(b):]


def tell(what, b, hit):
    global fails
    if only not in what:
        return
    n, es, ls, found = errors(b)
    good = n > n0 and hit(es, ls, found)
    fails += not good
    print(("pass  " if good else "FAIL  ") + what + f": errors {n0} -> {n}")


pe = L.PE(val("--built"))
n0, e0, l0, f0 = errors()
print(f"the exe as it is: {n0} errors")
new = lambda ls, k: [x for x in ls[k] - l0[k]]
at = struct.unpack_from("<I", base, 0x3C)[0] + 24
head = lambda o, f, v: base[:at + o] + struct.pack(f, v) + base[at + o + struct.calcsize(f):]
first = lambda text: lambda es, ls, found: any(x.startswith(text) for x in es)
tell("the stack reserve doubled", head(72, "<I", 0x200000), first("header: stack_reserve"))
tell("the entry point four bytes further", head(16, "<I", struct.unpack_from("<I", base, at + 16)[0] + 4), lambda es, ls, found: any("map says" in x for x in es))
tell("an export directory", base[:at + 96] + struct.pack("<II", pe.secs[1][1] - pe.base, 40) + base[at + 104:], first("export directory: 40 bytes, retail 0"))
r = X.resources(pe)
d = max(r, key=lambda x: len(x[4]))[4]
k = base.index(d)
tell("a byte of a resource", base[:k + 5] + bytes([base[k + 5] ^ 1]) + base[k + 6:], first("resources: 1 of retail"))
t = next(s for s in pe.secs if s[0] == ".data")[1]
ps = V.startup(pe)
where = [a for a in range(t, t + 4 * len(ps) + 64, 4) if pe.u32(a) in ps]
a, b = where[1:3]
two = bytearray(base)
two[pe.off(a):pe.off(a) + 4], two[pe.off(b):pe.off(b) + 4] = base[pe.off(b):pe.off(b) + 4], base[pe.off(a):pe.off(a) + 4]
tell("two start-up pointers exchanged", bytes(two), lambda es, ls, found: any("order: no" in x for x in found))
tell("a start-up pointer doubled", patch(a, struct.pack("<I", pe.u32(b))), lambda es, ls, found: any("order: no" in x for x in found))
G = C.G                                                  # the next places come from what the check has read
paths = [p for p in open(val("--objs")).read().split() if os.path.basename(p) not in ("vft.obj", "data.obj")]
G["new"] = pe
row = call = text = var = None
for p in paths:
    o, rs, us, code, ds = C.follow(p)
    ok = [x for x in rs if x[2]]
    row = row or next((x for x in ok if pe.read(x[1], 1) in (b"\x55", b"\x56")), None)
    for u in us:
        k = next((c for c in code if c[0] and c[0] <= u.at < c[0] + c[2]), None)              # the function around it
        if not k or not u.build or pe.region(u.build) is None:
            continue
        if not call and any(int(r[0], 16) == u.retail for r in rs):
            call = u, k[1] + u.at - k[0]
        d = next((d for d in ds if d[0] == u.here == u.build), None)
        if not text and u.name.startswith("??_C@_0") and d and d[1] > 12:
            text = u, d
        if not var and d and d[4] and d[1] == 4 and u.name.startswith("?") and sum(x.retail == u.retail for x in us) > 1:
            var = u, k[1] + u.at - k[0]
    if row and call and text and var:
        break
tell(f"the first byte of row {row[0]}", patch(row[1], b"\x90"), lambda es, ls, found: any("other bytes" in x for x in new(ls, "rows")))
u, field = call
tell(f"the call at {u.at:08x} four bytes further", patch(field, struct.pack("<I", (pe.u32(field) + 4) & 0xFFFFFFFF)), lambda es, ls, found: any("%08x" % u.at in x for x in new(ls, "uses")))
u, d = text
tell(f"the last letter of the text for {u.retail:08x} ({d[1]} bytes)", patch(d[0] + d[1] - 2, bytes([pe.read(d[0] + d[1] - 2, 1)[0] ^ 1])), lambda es, ls, found: any(x.startswith("%08x" % u.retail) for x in new(ls, "values")))
u, field = var
tell(f"the variable that {u.at:08x} uses, moved by four bytes", patch(field, struct.pack("<I", pe.u32(field) + 4)), lambda es, ls, found: any("%08x" % u.at in x for x in new(ls, "uses")))
os.remove(work + "/changed.exe")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
