#!/usr/bin/env python3
"""test_vendor.py --exe Fable.exe --root <source root> --stubs <list.tsv> --work <folder> [--cut <folder of gen_cut.py> --link link.exe]
gen_vendor_objs.py --stubs on landed vendor rows (first column: addresses, at least two, of one vendor, whose source is on disk; `Vendor-proof`
rows will do). The objects must define exactly the listed names; with one changed byte of one row in a copy of the exe no object may be written.
With --cut (made with these objects as --loose) the real linker joins them with vft.obj and the objects that lost a copy of one of the names: no
LNK2005, every name comes from the vendor object, and every slot and use of it holds its address.
As names of the link (--names) the same rows give an object, and none with `--not <their vendor>`."""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
for x in ("exe", "root", "stubs", "work"):
    ap.add_argument("--" + x, required=True)
ap.add_argument("--cut")
ap.add_argument("--link")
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
have = [n for b in objs.values() for n in {s[0] for s in L.Obj(b).syms.values() if s[1] > 0 and s[3] == 2 and not s[0].startswith(("??_C@", "__real@"))}]
say(all(x[3] == "MATCH" for x in log) and len(log) > 1, f"{len(log)} rows are a MATCH")
say(sorted(have) == sorted(want), f"{len(objs)} objects define exactly these names ({len(have)})")
t = int(log[0][1], 16)
c = L.library_claims(a.root)[t]
open(f"{a.work}/names.tsv", "w").write(f"symbol\tclass\tresult\thow_or_reason\n{log[0][2]}\tc_crt_lib\trefused\tno library here defines it; retail has {c['lib']}({c['member']}) at {t:08x}\n")
for more, n in ((), 1), (("--not", c["lib"]), 0):
    out = f"{a.work}/names"
    shutil.rmtree(out, ignore_errors=True)
    r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_vendor_objs.py"), "--exe", a.exe, "--root", a.root, "--names", f"{a.work}/names.tsv", *more, "--out", out],
                       capture_output=True, text=True)
    k = sum(f.endswith(".obj") for f in os.listdir(out))
    say(r.returncode == 0 and k == n, f"--names {' '.join(more)}: {k} objects")
if a.cut:
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    path = {os.path.basename(p)[:-4]: p for p in open(f"{a.cut}/objs.txt").read().split()}
    lost = {}
    for l in open(f"{a.cut}/cut.tsv", encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if q[1] in want and q[3] == "vendor object":
            lost.setdefault(q[0], set()).add(q[1])
    use, seen, got = {f"{a.work}/good/{f}": b for f, b in objs.items()}, set(), set()
    for o in sorted(lost, key=lambda o: (-len(lost[o]), o)):                       # some objects for every name; two rows can define one variable: not here
        ob = L.Obj(open(path[o], "rb").read())
        d = {s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and not ob.secs[s[1] - 1][9] & 0x1000}
        if not d & seen and lost[o] - got:
            use[path[o]] = ob.b
            seen |= d
            got |= lost[o]
    use[path["vft"]] = open(path["vft"], "rb").read()
    f = f"{a.work}/link"
    open(f + ".rsp", "w").write("".join(f'"{win(p)}"\n' for p in use))
    r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE:UNRESOLVED", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(f + ".map"),
                               "/out:" + win(f + ".dll"), "@" + win(f + ".rsp"), "@" + win(f"{a.cut}/alias.rsp")], capture_output=True, text=True, errors="replace",
                       env={k: v for k, v in os.environ.items() if k != "LINK"})
    at = {}
    for l in open(f + ".map", encoding="latin-1"):
        m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) (?:f| ) (?:i| ) (\S+)$", l.rstrip())
        if m:
            at.setdefault(m.group(1), (int(m.group(2), 16), m.group(3).lower()))
    say("LNK2005" not in r.stdout and all(at.get(x[2], (0, ""))[1] == x[0].lower() for x in log), f"real linker: {len(use) - len(objs) - 1} objects that lost {len(got)} of the names, vft.obj and the vendor objects: every name comes from its vendor object, once")
    im, n, bad = L.PE(f + ".dll"), {}, 0
    for p, b in use.items():
        ob, own = L.Obj(b), os.path.basename(p).lower()
        for s in ob.syms.values():
            if s[1] > 0 and s[3] == 2 and at.get(s[0], (0, ""))[1] == own:
                e = min([x[2] for x in ob.syms.values() if x[1] == s[1] and x[2] > s[2] and x[3] == 2] + [len(ob.data(s[1]))])
                for ra, i, rt in ob.relocs(s[1]):
                    if s[2] <= ra < e and ob.syms[i][0] in want and rt in (6, 0x14):
                        u = at[s[0]][0] + ra - s[2]
                        k = "slots of vft.obj" if own == "vft.obj" else "uses of the others"
                        n[k] = n.get(k, 0) + 1
                        bad += (im.u32(u) + (u + 4 if rt == 0x14 else 0) - struct.unpack_from("<I", ob.data(s[1]), ra)[0] - at[ob.syms[i][0]][0]) & 0xFFFFFFFF != 0
    say(not bad and n.get("slots of vft.obj", 0) > 0, "they hold the address of the vendor function: " + ", ".join(f"{y} {x}" for x, y in n.items()) + f"; {bad} do not")
    for x in ("dll", "map", "rsp", "lib", "exp"):
        if os.path.exists(f"{f}.{x}"):
            os.remove(f"{f}.{x}")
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
