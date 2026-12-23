#!/usr/bin/env python3
"""test_lists.py --work <folder> --data <folder of gen_data.py> [--built build.exe --map build.map --cut <folder of gen_cut.py>] <the arguments of find_addresses.py>
gap_words.py on four words whose answer is known: in a class table that an object brings, in a type descriptor, eight bytes behind a variable of data.obj that reached code
uses, and the first word of that variable's section. exe_size.py (with --built): when one more name counts as private, exactly its bytes change their kind."""
import os
import re
import shutil
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import find_addresses as F
import gap_words as W
import lkcommon as L
import rtti
import uses as U

HERE, G, fails = os.path.dirname(os.path.abspath(__file__)), U.G, 0
argv, opt = sys.argv[1:], {}
for x in ("--work", "--data", "--built", "--map", "--cut"):
    if x in argv:
        i = argv.index(x)
        opt[x] = argv[i + 1]
        del argv[i:i + 2]
work = opt["--work"] + "/lists"
shutil.rmtree(work, ignore_errors=True)
os.makedirs(work)


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def run(script, *args):
    r = subprocess.run([sys.executable, f"{HERE}/{script}.py", *args, *argv, "--out", work + "/out.tsv"], capture_output=True, text=True)
    if r.returncode:
        sys.exit(f"FAIL  {script}: {r.stderr[-600:]}")
    return [l.split("\t") for l in open(work + "/out.tsv", encoding="utf-8").read().splitlines()[1:]]


a = F.arguments(argv + ["--out", os.devnull])
paths, known, seen, ctx = F.prepare(a)
pe = G["pe"]
G["seen"] = {}
for o, k in seen:
    G["seen"].setdefault(o, set()).add(k)
with ctx.Pool(a.jobs) as p:
    used = set().union(*p.imap(W.starts, paths, chunksize=200))
names = [l.split("\t") for l in open(opt["--data"] + "/names.tsv", encoding="utf-8").read().splitlines()[1:]]
made = {int(q[2], 16): (int(q[4]), q[0]) for q in names if q[1] == "made"}
start = {t for t, _, _ in used} | set(made) | rtti.descriptors(pe) | rtti.stored(pe) | {t - 4 for t in rtti.tables(pe)[1]}
free = lambda t, n: not any(t < x <= t + n for x in start)
table = next(t for t, n, live in sorted(used) if live and n.startswith("??_7") and t not in made and free(t, 4))
kind = next(t for t in sorted(rtti.descriptors(pe)) if free(t, 4))
var = next(t for t, n, live in sorted(used) if live and t in made and not t & 3 and not made[t][0] & 3 and free(t, made[t][0] + 8))
want = {table + 4: ("other copy", "yes"), kind + 4: ("type info", "no"), var + made[var][0] + 8: ("behind", "yes")}
shutil.copyfile(opt["--data"] + "/names.tsv", work + "/names.tsv")
open(work + "/gaps.tsv", "w").write("address\twords\tname_before\tname_after\n" + "".join(f"{w:08x}\t1\t\t\n" for w in sorted(want)))
got = {int(q[0], 16): q for q in run("gap_words", "--data", work)}
for w, (k, live) in want.items():
    say(w in got and (got[w][2], got[w][5]) == (k, live), f"{w:08x}: {k}, start reached {live}" + ("" if w in got and (got[w][2], got[w][5]) == (k, live) else f", but the list says {got.get(w)}"))
say(got[var + made[var][0] + 8][6] == "8", f"offset behind the end of {made[var][1][:50]}")
if "--built" in opt:
    more = ("--built", opt["--built"], "--map", opt["--map"])
    first = {(q[0], q[1]): int(q[3]) for q in run("exe_size", *more, "--cut", opt["--cut"])}
    import check_exe as C
    at = C.read_map(opt["--map"])[0]
    have = {l.split("\t")[0] for l in open(opt["--cut"] + "/private.tsv", encoding="utf-8").read().splitlines()[1:]}
    size = lone = None
    for p in paths:                                      # a static function without a row that nobody else has, alone in its section
        o = os.path.basename(p)[:-4]
        ob = L.Obj(open(p, "rb").read())
        for s in ob.syms.values():
            if s[1] > 0 and s[3] == 3 and s[4] and s[2] == 0 and s[0] not in have and at.get((s[0], o.lower())) and sum(k[0] == s[0] for k in at) == 1 and \
                    ob.secs[s[1] - 1][9] & 0x20 and not any(k[0] == s[1] for k in U.places(o, ob)[0]):
                lone, size, live = s[0], ob.secs[s[1] - 1][3], "yes" if s[1] in G["seen"].get(o, ()) else "no"
                break
        if lone:
            break
    if lone:
        shutil.copyfile(opt["--cut"] + "/private.tsv", work + "/private.tsv")
        open(work + "/private.tsv", "a", encoding="utf-8").write(f"{lone}\t2\ttest\t\n")
        then = {(q[0], q[1]): int(q[3]) for q in run("exe_size", *more, "--cut", work)}
        moved = {k: then.get(k, 0) - first.get(k, 0) for k in set(first) | set(then) if then.get(k, 0) != first.get(k, 0)}
        say(moved == {("private copies", live): size, ("other copies", live): -size}, f"{lone[:50]} counted as private: {size} bytes change their kind")
    else:
        say(False, "no static function for the test of exe_size.py")
shutil.rmtree(work)
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
