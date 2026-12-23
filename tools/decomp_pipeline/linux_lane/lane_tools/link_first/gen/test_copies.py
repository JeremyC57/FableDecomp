#!/usr/bin/env python3
"""test_copies.py --work <folder> <the arguments of check_copies.py without --out>
Deliberate mistakes in the inputs of check_copies.py, all in one second run. Each must appear as a new line in the list it belongs to, and nothing else may:
  private.tsv   one byte of a private copy that reached code uses and that equals retail
  callers.tsv   the same byte, from the calls; a use that moved.tsv sends to its row, sent to another row; one byte of a copy with retail's bytes that the linker takes; a settled use that
                check_link.py calls wrong
  startup.tsv   an object with a start-up pointer that is none of retail's, as it was before gen_vars.py cut the pointer
The altered objects are written to --work only."""
import os
import shutil
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_copies as K
import lkcommon as L

G, fails = K.G, 0
argv = sys.argv[1:]
i = argv.index("--work")
work = argv[i + 1]
argv = argv[:i] + argv[i + 2:]
val = lambda x: argv[argv.index(x) + 1]
read = lambda p: open(p, "rb").read()
shutil.rmtree(work + "/copies", ignore_errors=True)
work += "/copies"
for x in ("obj", "cut", "link", "first", "second"):
    os.makedirs(f"{work}/{x}")


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def spoil(o, name):
    """object o with one byte of its function `name` changed that is no part of a relocation"""
    q = f"{work}/obj/{o}.obj"
    b = bytearray(read(q if os.path.exists(q) else G["path"][o]))
    ob = L.Obj(bytes(b))
    s = next(s for s in ob.syms.values() if s[0] == name and s[1] > 0 and s[4])
    busy = {ra + n for ra, _, rt in ob.relocs(s[1]) for n in range(L.REL_SIZE.get(rt, 4))}
    at = next(n for n in range(s[2], len(ob.data(s[1]))) if n not in busy)
    b[ob.secs[s[1] - 1][4] + at] ^= 1
    open(q, "wb").write(b)


def incode(q):
    """is the place of a line of moved.tsv in code (not a slot of a class table)?"""
    return bool(L.Obj(read(f"{val('--objdir')}/{q[0]}.obj")).secs[int(q[1]) - 1][9] & 0x20)


def table(folder, name):
    return {tuple(q) for q in K.tsv(f"{folder}/{name}.tsv")}


K.main(argv + ["--out", work + "/first"])
paths = [p for p in open(val("--objs")).read().split() if os.path.basename(p) not in ("vft.obj", "data.obj")]
mistakes = []                                            # (what, list, test of a line)
moved = K.tsv(val("--cut") + "/moved.tsv")
bad = {(q[0], q[5]) for q in table(work + "/first", "callers")}
# a private copy
x = next((x for p in paths for x in K.private_uses(p) if x[6] and x[7] and x[0] not in {q[1] for q in table(work + "/first", "private")}), None)
if x:
    spoil(x[0], x[1])
    mistakes.append((f"a byte of the private {x[1][:60]} in {x[0]}", "private", lambda q, x=x: q[:3] == (x[1], x[0], "differs")))
    mistakes.append(("the same byte, seen from a caller", "callers", lambda q, x=x: q[0] == x[0] and q[4] == x[1] and q[6] == "fault"))
# a use sent to another row
m = next((k for k, q in enumerate(moved) if q[3] and not q[3].startswith("??_7") and G["moved"].get((q[0], int(q[1]), int(q[2], 16))) == q[3] and
          G["pe"].region(int(q[5], 16)) == ".text" and (q[0], q[5]) not in bad and incode(q)), None)
if m is not None:
    q = moved[m]
    q[3] = next(n for t, n in sorted(G["self"].items()) if t != q[5] and L.blank(n) != L.blank(q[3]))
    mistakes.append((f"the use of {q[5]} at {q[0]} {q[1]}:{q[2]} sent to {q[3][:50]}", "callers", lambda l, q=q: l[0] == q[0] and l[5] == q[5] and l[6] == "fault" and l[7].startswith("moved to")))
# a copy that the linker takes, and a use that check_link.py calls wrong
taken = use = None
for p in paths:
    o = os.path.basename(p)[:-4]
    if o not in G["covers"] or taken and use:
        continue
    K.TAKEN.clear()
    n, out, _ = K.callers(o)
    good = [k for k, v in K.TAKEN.items() if v and k[0] == o and k[1] not in G["private"] and k[1] in G["defined"] and k[1] != (x or (0, 0))[1] and
            not any(l[4] == k[1] for l in table(work + "/first", "callers"))]
    if good and not taken:
        taken = good[0]
    elif not use and not out and n:
        ob = L.Obj(read(f"{val('--objdir')}/{o}.obj"))
        got, _ = K.U.places(o, ob)
        w = next((v[1] for ps in got.values() for v in ps if v[4] is None and v[2] == "row"), None)
        use = w and (o, "%08x" % w)
if taken:
    spoil(taken[0], taken[1])
    mistakes.append((f"a byte of {taken[1][:60]} in {taken[0]}, which the linker takes", "callers", lambda l: l[4] == taken[1] and l[5] == "%08x" % taken[2] and l[6] == "fault"))
if use:
    mistakes.append((f"check_link.py calls the settled use at {use[1]} in {use[0]} wrong", "callers", lambda l: l[0] == use[0] and l[3] == use[1] and l[6] == "against"))
# a start-up pointer
s = next((q for q in K.tsv(work + "/first/startup.tsv") if q[3] == "cut" and q[0] in G["path"] and not os.path.exists(f"{work}/obj/{q[0]}.obj")), None)
if s:
    shutil.copyfile(f"{val('--objdir')}/{s[0]}.obj", f"{work}/obj/{s[0]}.obj")
    mistakes.append((f"the start-up pointer to {s[1]} back in {s[0]}", "startup", lambda q, s=s: q[:2] == (s[0], s[1]) and q[3] == "stays"))
say(len(mistakes) == 6, f"places found for {len(mistakes)} of 6 mistakes")
with open(work + "/objs.txt", "w") as f:
    f.writelines((q if os.path.exists(q := f"{work}/obj/{os.path.basename(p)}") else p) + "\n" for p in open(val("--objs")).read().split())
for x in ("cut", "link"):
    for y in os.listdir(val("--" + x)):
        if y.endswith(".tsv"):
            shutil.copyfile(f'{val("--" + x)}/{y}', f"{work}/{x}/{y}")
head = open(val("--cut") + "/moved.tsv", encoding="utf-8").readline()
open(work + "/cut/moved.tsv", "w", encoding="utf-8").write(head + "".join("\t".join(q) + "\n" for q in moved))
if use:
    open(work + "/link/wrong.tsv", "a", encoding="utf-8").write("\t".join((use[0], "test", use[1], "row", "other", "test", "test", "00000000")) + "\n")
for x, y in (("--objs", work + "/objs.txt"), ("--cut", work + "/cut"), ("--link", work + "/link")):
    argv[argv.index(x) + 1] = y
K.TAKEN.clear()
say(K.main(argv + ["--out", work + "/second"]), "the second run ends with an error")
seen = {k: table(work + "/second", k) - table(work + "/first", k) for k in ("private", "callers", "startup", "tables")}
for what, k, hit in mistakes:
    ls = [q for q in seen[k] if hit(q)]
    say(bool(ls), f"{what}: " + ("reported in " + k + ".tsv" if ls else "not noticed"))
    seen[k] -= set(ls)
rest = [(k,) + q for k, v in seen.items() for q in v if k != "startup"]
say(not rest, f"other new lines: {len(rest)}" + "".join("\n      " + " ".join(q)[:200] for q in rest[:4]))
shutil.rmtree(work + "/obj")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
