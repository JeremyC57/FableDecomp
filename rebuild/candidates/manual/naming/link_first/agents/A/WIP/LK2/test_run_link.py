#!/usr/bin/env python3
"""test_run_link.py --link link.exe --objs <objs_sorted.txt> --rsp <exe.rsp of gen_exe.py> --work <folder>
run_link.py gives the linker short names. Some objects (every n-th, about 400) are linked with their real paths and through run_link.py: the exe must be equal in every byte but the
four of the time stamp, the map below its title and the messages must name the same objects, and no short name may be left. /FORCE:UNRESOLVED, because the set is only a part.
Then two mistakes: two objects that change places must change the exe, and two objects of one name must be refused."""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import run_link as R

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
for x in ("link", "objs", "rsp", "work"):
    ap.add_argument("--" + x, required=True)
a = ap.parse_args()
work, fails = os.path.abspath(a.work) + "/run_link", 0
wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
win = lambda p: "Z:" + p.replace("/", "\\") if wine else p
shutil.rmtree(work, ignore_errors=True)
MORE = ["/VERBOSE:LIB", "/FORCE:UNRESOLVED"]


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def make(tag, objs):
    d = f"{work}/{tag}"
    os.makedirs(d)
    rest = [l for l in open(a.rsp, encoding="latin-1").read().splitlines() if not l.lower().endswith('.obj"') and not l.startswith(("/MAP", "/OUT"))]
    n = sum(l.startswith("/") and not l.startswith("/ALTERN") for l in rest)
    open(d + "/exe.rsp", "w", encoding="latin-1").write("\n".join(rest[:n] + [f'/MAP:"{win(d)}{os.sep if not wine else chr(92)}build.map"', f'/OUT:"{win(d)}{os.sep if not wine else chr(92)}build.exe"'] +
                                                                  [f'"{win(p)}"' for p in objs] + rest[n:]) + "\n")
    return d


def result(d):
    """(exe without its time stamp, lines of the map below the title, messages without the path of the exe)"""
    b = bytearray(open(d + "/build.exe", "rb").read())
    at = struct.unpack_from("<I", b, 0x3C)[0] + 8
    b[at:at + 4] = bytes(4)
    text = lambda f: open(f"{d}/{f}", encoding="latin-1").read().replace("\r", "").split("\n")
    m = text("build.map")
    return bytes(b), m[next(i for i, l in enumerate(m) if l.startswith(" Start ")):], sorted(l for l in text("link.log") if "LNK" in l and "build.exe" not in l)


def through(d):
    return subprocess.run([sys.executable, os.path.dirname(os.path.abspath(__file__)) + "/run_link.py", a.link, d + "/exe.rsp", d + "/link.log", "/FORCE:UNRESOLVED"], capture_output=True, text=True)


objs = open(a.objs).read().split()
some = [os.path.abspath(p) for p in objs[::max(1, len(objs) // 400)]]
d = make("paths", some)
env = {k: v for k, v in os.environ.items() if k not in ("LINK", "CL")}
open(d + "/link.log", "wb").write(subprocess.run(wine + [a.link, "@" + win(d + "/exe.rsp")] + MORE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env).stdout)
one = result(d)
d = make("short", some)
r = through(d)
two = result(d)
say(r.returncode == 0 and one[0] == two[0], f"{len(some)} objects, {len(one[0])} bytes: the exe is the same but for the time stamp")
say(one[1] == two[1] and len(one[1]) > len(some), f"the map names the same objects ({len(one[1])} lines)")
say(one[2] == two[2] and len(one[2]) > 0, f"the messages name the same objects ({len(one[2])} messages)")
t = [l.split("\t") for l in open(d + "/short_names.tsv", encoding="utf-8").read().splitlines()[1:]]
say([x[1] for x in t] == some and len({x[0] for x in t}) == len(t) and not os.path.exists(d + "/o"), "short_names.tsv lists every object in the order of the link; the links are gone")
say(not any(re.fullmatch("(com|lpt)[0-9]", x[0]) for x in t) and not set("aeioul") & set(R.LETTERS), "no short name is a DOS device")
i = next(i for i in range(len(some) - 1) if all(os.path.getsize(p) > 2000 for p in some[i:i + 2]))
d = make("mistake", some[:i] + [some[i + 1], some[i]] + some[i + 2:])
through(d)
say(result(d)[0] != one[0], "two objects that change places: another exe")
os.makedirs(work + "/twin")
shutil.copy(some[0], work + "/twin/")
d = make("double", some + [work + "/twin/" + os.path.basename(some[0])])
r = through(d)
say(r.returncode != 0 and "two objects of the link have one name" in r.stderr and not os.path.exists(d + "/build.exe"), "two objects of one name are refused")
shutil.rmtree(work)
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
