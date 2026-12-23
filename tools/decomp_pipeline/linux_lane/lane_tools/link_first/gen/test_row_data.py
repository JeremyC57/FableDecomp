#!/usr/bin/env python3
"""test_row_data.py --objdir <objects of a probe folder> --rows rows.tsv --self self.tsv --exe Fable.exe --work <folder>
row_data.py on rows that it finds in the folder, first as they are (no difference), then with one deliberate mistake in a copy of the object; each must be reported at the
right place and with the right kind: the last letter of a narrow and of a wide text, a text that ends too early, a float and a double, a word of a table, `struct` for `class` in the
type of a throw, a base class left out, two texts exchanged, a label of a jump table. Then an address that is not the row's, and the time for one row."""
import argparse
import os
import struct
import subprocess
import sys
import time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import row_data as R

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
for x in ("objdir", "rows", "self", "exe", "work"):
    ap.add_argument("--" + x, required=True)
a = ap.parse_args()
os.makedirs(a.work, exist_ok=True)
fails, HERE = 0, os.path.dirname(os.path.abspath(__file__))
objs, covers = L.link_set(L.read_rows(a.rows), a.objdir, L.read_self(a.self))


def run(path, row):
    r = subprocess.run([sys.executable, HERE + "/row_data.py", path, row, a.exe], capture_output=True, text=True)
    if r.stderr:
        sys.exit(r.stderr[-600:])
    return r.returncode, r.stdout


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def spot(ob, s, i):
    """offset in the file of byte i of a symbol"""
    return ob.secs[s[1] - 1][4] + s[2] + i


def text(wide):
    def f(ob, d, uses):
        for ra, s in uses:
            n = len(ob.data(s[1]))
            if s[0].startswith("??_C@_1" if wide else "??_C@_0") and s[1] > 0 and n > 12:
                d[spot(ob, s, n - (4 if wide else 2))] ^= 1
                return ra, "string"
    return f


def early(ob, d, uses):
    for ra, s in uses:
        if s[0].startswith("??_C@_0") and s[1] > 0 and len(ob.data(s[1])) > 12:
            d[spot(ob, s, 5)] = 0
            return ra, "string"


def real(size):
    def f(ob, d, uses):
        for ra, s in uses:
            if s[0].startswith("__real@") and s[1] > 0 and len(ob.data(s[1])) == size:
                d[spot(ob, s, 0)] ^= 1
                return ra, "constant"
    return f


def table(ob, d, uses):
    for ra, s in uses:
        if R.kind_of(s[0]) == "data" and s[1] > 0 and not ob.secs[s[1] - 1][9] & 0x20 and min([x[2] for x in ob.syms.values() if x[1] == s[1] and x[2] > s[2]] + [len(ob.data(s[1]))]) - s[2] >= 16 and any(ob.data(s[1])[s[2] + 4:s[2] + 8]) and not ob.relocs(s[1]):
            d[spot(ob, s, 4)] ^= 1
            return ra, "data"


def record(change):
    def f(ob, d, uses):
        by = {s[0]: s for s in ob.syms.values() if s[1] > 0}
        for ra, s in uses:
            if s[0].startswith("__TI2") and s[0].replace("__TI2", "__CTA2") in by:
                if change == "base":
                    d[spot(ob, by[s[0].replace("__TI2", "__CTA2")], 0)] = 1
                else:
                    x = next((v for k, v in by.items() if k.startswith("??_R0?AV")), None)
                    if not x:
                        continue
                    d[spot(ob, x, 11)] = ord("U")
                return ra, "exception"
    return f


def swap(ob, d, uses):
    t = [(ra, s) for ra, s in uses if s[0].startswith("??_C@_0") and s[1] > 0]
    if len({s[0] for _, s in t}) > 1:
        (r1, s1), (r2, s2) = t[0], next(x for x in t if x[1][0] != t[0][1][0])
        sec = FN[2]
        for q in range(ob.secs[sec - 1][5], ob.secs[sec - 1][5] + 10 * ob.secs[sec - 1][7], 10):
            ra = struct.unpack_from("<I", d, q)[0] - FN[3]
            if ra in (r1, r2):
                struct.pack_into("<I", d, q + 4, next(i for i, s in ob.syms.items() if s == (s2 if ra == r1 else s1)))
        return r1, "string"


def label(ob, d, uses):
    for ra, s in uses:
        if s[1] == FN[2] and s[3] == 3 and not s[4] and s[2] > FN[3]:
            d[ob.secs[FN[2] - 1][4] + FN[3] + ra] ^= 4
            return ra, "jump table"


todo = {"the last letter of a text": text(False), "the last letter of a wide text": text(True), "a text that ends too early": early, "a float": real(4), "a double": real(8), "a word of a table": table,
        "`struct` for `class` in the type of a throw": record("type"), "a throw without the base class": record("base"), "two texts exchanged": swap, "a label of a jump table": label}
PE = R.PE = L.PE(a.exe)
for o in objs:
    if not todo:
        break
    if len(covers.get(o, ())) != 1:
        continue
    row, b = next(iter(covers[o])), open(f"{a.objdir}/{o}.obj", "rb").read()
    ob = L.Obj(b)
    r = R.Row(ob, PE)
    fs = r.functions(int(row, 16))
    if not fs or not fs[0][0] or r.row(int(row, 16))[0]:
        continue
    FN = fs[0]
    uses = [(ra - FN[3], ob.syms[si]) for ra, si, rt in r.relocs(FN[2]) if FN[3] <= ra < FN[3] + FN[1] and rt == 6]
    for what, make in list(todo.items()):
        d = bytearray(b)
        hit = make(ob, d, uses)
        if not hit:
            continue
        del todo[what]
        f = f"{a.work}/{o}.obj"
        open(f, "wb").write(d)
        rc, t = run(f"{a.objdir}/{o}.obj", row)
        rc1, t1 = run(f, row)
        place = "%08x" % (int(row, 16) + hit[0])
        got = [l.split("  ") for l in t1.splitlines()[:-1]]
        say(rc == 0 and " OK;" in t and rc1 == 1 and any(q[2] == place and q[3] == hit[1] for q in got), f"{what}: row {row}, use at {place}: " + (" ".join(got[0][3:])[:110] if got else "not noticed"))
        os.remove(f)
for what in todo:
    say(False, f"{what}: no row in this folder has one")
rc, t = run(f"{a.objdir}/{row}.obj", "%08x" % (int(row, 16) + 1))
say(rc == 2, "an address that is not the row's: " + t.strip())
t0 = time.time()
run(f"{a.objdir}/{row}.obj", row)
say(time.time() - t0 < 1, f"one row takes {time.time() - t0:.2f} s")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
