#!/usr/bin/env python3
"""test_blocks.py --work <folder> <the arguments of check_data.py, with --layouts>
Deliberate mistakes in what data.obj holds without a name (blocks of gen_layouts.py) and in its sections of their own (_PDATA, data that retail keeps in
.text): check_data.py must report each under its own heading, and none in the object as it is. Places come from the object, so any snapshot will do."""
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_data as K
import coffedit
import test_data as T
import uses as U

argv = sys.argv[1:]
i = argv.index("--work")
work = argv[i + 1]
a = K.arguments(argv[:i] + argv[i + 2:])
os.makedirs(work, exist_ok=True)
state, fails, G = K.collect(a), 0, U.G
pe, lay = G["pe"], G["lay"]
parts, names = T.load(a.data)
used = {}
for x, w, add, t, u, o, _ in state[2]:
    used.setdefault(x, t)
base = {k: used[n] - v for n, k, v in names if n in used}
sec = {}
for k, p in enumerate(parts):                            # a section without a used name: from an address word that leads there
    for o, to, add in p[3]:
        if isinstance(to, int) and to not in base and k in base:
            base[to] = pe.u32(base[k] + o) - add


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def wrong(what, kind, p, n=names):
    f = work + "/data.obj"
    open(f, "wb").write(coffedit.image([tuple(x) for x in p], n))
    e = K.judge(state, f, a.alias)[0]
    os.remove(f)
    hit = [x for x in e if x[0] == kind]
    say(bool(hit), f"{what}: " + (" ".join(hit[0])[:150] + f" ({len(e)} errors)" if hit else f"not noticed under `{kind}` ({len(e)} errors: {e[:2]})"))


def patch(k, off, value=None, rel=None):
    q = [list(x) for x in parts]
    d = bytearray(q[k][2])
    if value is not None:
        struct.pack_into("<I", d, off, value)
    q[k][2], q[k][3] = bytes(d), [r for r in q[k][3] if r[0] != off] + ([(off,) + rel] if rel else [])
    return q


e = K.judge(state, a.data, a.alias)[0]
say(not e, f"the object as generated ({len(e)} errors)")
where = lambda t: next(((k, t - b) for k, b in base.items() if not isinstance(parts[k][2], int) and b <= t < b + len(parts[k][2])), None)
rels = {(k, r[0]): r for k, p in enumerate(parts) for r in p[3]}
led = {base[r[1]] + r[2] for r in rels.values() if isinstance(r[1], int) and r[1] in base}
blocks = [(t, where(t)) for t in sorted(lay.at) if t in led and where(t)]
say(len(blocks) > 0, f"blocks without a name in the object: {len(blocks)}")
t, (k, off) = next(x for x in blocks if not lay.at[x[0]][1] and lay.at[x[0]][0] >= 8)
v = struct.unpack_from("<I", parts[k][2], off)[0]
wrong(f"a value of {lay.at[t][2]} changed", "words", patch(k, off, v ^ 1))
t, (k, off), w = next((t, p, w) for t, p in blocks for w in sorted(lay.at[t][1]) if (p[0], p[1] + w) in rels)
wrong(f"an address of {lay.at[t][2]} written as a number", "words", patch(k, off + w, pe.u32(t + w)))
r = rels[(k, off + w)]
wrong(f"an address of {lay.at[t][2]} that ends four bytes further", "bytes", patch(k, off + w, rel=(r[1], r[2] + 4)))
named = {n[1] for n in names}                            # the section of the data in .text has no names: address words lead to it, so its place is still known
t, (k, off) = max(blocks, key=lambda x: (x[1][0] not in named, x[1][1]))
q = [list(x) for x in parts]
q[k][2], q[k][3] = q[k][2][:off + (lay.at[t][0] // 8 * 4)], [r for r in q[k][3] if r[0] < off + (lay.at[t][0] // 8 * 4)]
wrong(f"half of {lay.at[t][2]} missing at the end of its section", "bytes", q, [n for n in names if n[1] != k or n[2] < len(q[k][2])])
own = [n for n in names if parts[n[1]][0] == "_PDATA" and n[0] in used]
if own:
    n = own[0]
    wrong(f"{n[0][:50]} in _PDATA: another first value", "bytes", patch(n[1], n[2] + 4, struct.unpack_from("<I", parts[n[1]][2], n[2] + 4)[0] ^ 1))
else:
    print("not run  _PDATA: no name of this object lies there")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
