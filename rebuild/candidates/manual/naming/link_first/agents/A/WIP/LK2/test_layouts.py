#!/usr/bin/env python3
"""test_layouts.py --work <folder> <the arguments of gen_layouts.py without --out>
gen_layouts.py on the exe as it is, then on altered copies: every deliberate mistake must refuse exactly the names whose data it touches, directly or
through an address word, and leave all others as they were. Places are taken from the first run, so nothing here depends on one snapshot.
  value     one changed byte in a table that an address word leads to
  word      an address word that leads four bytes further
  function  an address word to a function that leads into it, where no landed row starts
  use       another address where a proven vendor function uses an interface id
  moved     an open name whose uses hold an address four bytes further"""
import os
import re
import shutil
import struct
import subprocess
import sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lkcommon as L

argv = sys.argv[1:]
i = argv.index("--work")
work, rest = argv[i + 1], argv[:i] + argv[i + 2:]
exe, alias = rest[rest.index("--exe") + 1], rest[rest.index("--alias") + 1]
fails = 0


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def run(tag, exe=exe, alias=alias):
    a = rest[:]
    a[a.index("--exe") + 1], a[a.index("--alias") + 1] = exe, alias
    out = f"{work}/{tag}.tsv"
    r = subprocess.run([sys.executable, HERE + "/gen_layouts.py", *a, "--out", out], capture_output=True, text=True)
    if r.returncode:
        return {}, {}, r.stdout + r.stderr
    rd = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    return {int(q[0], 16): (int(q[1]), [int(x, 16) for x in q[2].split(",") if x], q[3], q[4]) for q in rd(out)}, {q[0]: q[2] for q in rd(out + ".refused")}, r.stdout


shutil.rmtree(work, ignore_errors=True)
os.makedirs(work)
pe = L.PE(exe)
good, no, text = run("good")
if not good:
    sys.exit("no blocks: " + text[-900:])
n = re.search(r": (\d+) are data", text)
say(int(n.group(1)) > 0 and all(len(pe.read(t, b[0])) == b[0] for t, b in good.items()), text.split("\n")[0])
inside = lambda v: next((t for t in good if t <= v < t + good[t][0]), None)
lead = {t: {inside(pe.u32(t + w)) for w in b[1]} - {None} for t, b in good.items()}
top = lambda t: {t} | {y for x in lead if t in lead[x] for y in top(x)}              # the blocks from which t is reached


def altered(tag, at, value, t):
    """the exe with other bytes at the address `at` in block t: t and what leads to it must go, all else must stay"""
    b = bytearray(pe.b)
    o = pe.off(at)
    b[o:o + len(value)] = value
    open(f"{work}/{tag}.exe", "wb").write(b)
    now, ref, out = run(tag, exe=f"{work}/{tag}.exe")
    os.remove(f"{work}/{tag}.exe")
    gone, hit = set(good) - set(now), top(t)
    # what only the refused blocks led to goes with them
    keep = {x for x in good if not top(x) & hit}
    say(hit <= gone and keep <= set(now) and set(now) <= set(good) and len(ref) > len(no),
        f"{tag}: {good[t][2]} at {at:08x}: refused {', '.join(sorted(set(ref) - set(no)))[:160]}; {len(gone)} of {len(good)} blocks gone, reason: {next((r for x, r in ref.items() if x not in no), '-')[:110]}")


t = next(t for t in sorted(good) if not good[t][1] and good[t][3] == "vendor" and any(t in x for x in lead.values()) and good[t][0] > 16)
altered("value", t + good[t][0] // 2, bytes([pe.read(t + good[t][0] // 2, 1)[0] ^ 1]), t)
t, w = next((t, w) for t in sorted(good) for w in good[t][1] if inside(pe.u32(t + w)))
altered("word", t + w, struct.pack("<I", pe.u32(t + w) + 4), t)
t, w = next((t, w) for t in sorted(good) for w in good[t][1] if inside(pe.u32(t + w)) is None)
altered("function", t + w, struct.pack("<I", pe.u32(t + w) + 1), t)
ids = [t for t in good if good[t][3] == "guid"]
if ids:                                                  # the address in the code of a vendor function: all uses in the exe that hold it
    v, b, k = struct.pack("<I", ids[0]), bytearray(pe.b), 0
    lo = next(s for s in pe.secs if s[0] == ".text")
    p = b.find(v, lo[4])
    while 0 <= p < lo[4] + lo[3]:
        b[p:p + 4] = struct.pack("<I", ids[0] + 16)
        k, p = k + 1, b.find(v, p + 4)
    open(f"{work}/use.exe", "wb").write(b)
    now, ref, out = run("use", exe=f"{work}/use.exe")
    os.remove(f"{work}/use.exe")
    say(good[ids[0]][2] in ref and ids[0] not in now and set(good) - {ids[0]} <= set(now), f"use: {k} uses of {good[ids[0]][2]} moved: {ref.get(good[ids[0]][2], '-')}")
else:
    say(False, "use: no interface id among the blocks; give --vendor")
os.makedirs(f"{work}/alias")
rows = open(f"{alias}/names_alias.tsv", encoding="utf-8").read().splitlines()
opn = {l.split("\t")[0] for l in open(rest[rest.index("--open") + 1], encoding="utf-8").read().splitlines()[1:]}
own = {t: next((q[0] for q in (l.split("\t") for l in rows[1:]) if q[2] == "data" and q[0] in opn and int(q[3], 16) == t), None) for t in good if good[t][3] == "vendor"}
t = next(t for t in sorted(good) if own.get(t) and len(top(t)) == 1)
open(f"{work}/alias/names_alias.tsv", "w", encoding="utf-8").write("\n".join("\t".join(q[:3] + ["%08x" % (t + 4)] + q[4:]) if q[0] == own[t] else "\t".join(q) for q in (l.split("\t") for l in rows)) + "\n")
now, ref, out = run("moved", alias=f"{work}/alias")
say(own[t] in ref and t not in now, f"moved: {own[t]} taken four bytes further: {ref.get(own[t], '-')[:110]}")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
