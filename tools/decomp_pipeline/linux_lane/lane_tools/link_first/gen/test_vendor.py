#!/usr/bin/env python3
"""test_vendor.py --exe Fable.exe --root <source root> --stubs <list.tsv> --work <folder>
gen_vendor_objs.py --stubs on landed vendor rows (first column: addresses, at least two, of one vendor, whose source is on disk; `Vendor-proof`
rows will do). The objects must define exactly the listed names; with one changed byte of one row in a copy of the exe no object may be written."""
import argparse
import os
import shutil
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
for x in ("exe", "root", "stubs", "work"):
    ap.add_argument("--" + x, required=True)
a = ap.parse_args()
fails = 0


def run(exe, tag):
    out = f"{a.work}/{tag}"
    shutil.rmtree(out, ignore_errors=True)
    r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_vendor_objs.py"), "--exe", exe, "--root", a.root, "--stubs", a.stubs, "--out", out],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stderr[-600:])
    log = [l.split("\t") for l in open(f"{out}/vendor.tsv", encoding="utf-8").read().splitlines()[1:]]
    return log, {f: open(f"{out}/{f}", "rb").read() for f in os.listdir(out) if f.endswith(".obj")}


def say(ok, what):
    global fails
    fails += not ok
    print(("pass  " if ok else "FAIL  ") + what)


os.makedirs(a.work, exist_ok=True)
log, objs = run(a.exe, "good")
want = {x[2] for x in log}
have = [s[0] for b in objs.values() for s in L.Obj(b).syms.values() if s[1] > 0 and s[3] == 2 and not s[0].startswith(("??_C@", "__real@"))]
say(all(x[3] == "MATCH" for x in log) and len(log) > 1, f"{len(log)} rows are a MATCH")
say(sorted(have) == sorted(want), f"{len(objs)} objects define exactly these names ({len(have)})")
pe = L.PE(a.exe)
b = bytearray(pe.b)
b[pe.off(int(log[-1][1], 16))] ^= 1
open(f"{a.work}/other.exe", "wb").write(b)
log, objs = run(f"{a.work}/other.exe", "bad")
say(not objs and any("differ" in x[4] for x in log), f"one changed byte in {log[-1][1]}: no object is written")
os.remove(f"{a.work}/other.exe")
for x in ("good", "bad"):
    shutil.rmtree(f"{a.work}/{x}")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(1 if fails else 0)
