#!/usr/bin/env python3
"""test_reach.py --link link.exe --work <folder> --reach <folder of gen_reach.py> --data <folder of gen_data.py> --cut <folder of gen_cut.py> [--count N]
              -- <the common arguments of check_link.py>
1. The real linker on about N (60) objects in which gen_reach.py cut something, as they were before the cut, with /OPT:REF. A stand-in object
   of this test defines the names that come from outside the set. Every landed function is given as /INCLUDE. link.exe must keep
   exactly the functions and tables that reach.py reaches from the same start (plus the sections that are no COMDAT, which it always keeps).
2. The same objects after the cut: link.exe must keep the same functions, and a name that only the cut has made undefined must be one that an
   object outside the set supplies in the whole link.
3. check_link.py --reach on the whole link with deliberate mistakes, each of which must be reported in its object: a reached function taken
   out as if it were unreached, a use bound to the wrong row, a reached use that goes to the trap, a store of a table's address bound to
   the neighbour's table, a wrong slot in a table written from the exe, two tables of objects exchanged, a row's own function missing.
4. gen_reach.py --again with a reached function on the list of those left out: it must fail."""
import argparse
import collections
import multiprocessing as mp
import os
import re
import shutil
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_link as C
import coffedit
import lkcommon as L
import reach
import uses as U

HERE, G = os.path.dirname(os.path.abspath(__file__)), U.G
read = lambda p: open(p, "rb").read()
tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
load = lambda p: {os.path.basename(x)[:-4]: x for x in open(p).read().split()}


def needs(p):
    """(strong names an object defines, names it needs that have no default)"""
    ob = L.Obj(read(p))
    weak = set(ob.weak.values())
    return {n for n, strong, _ in C.scan(p)[0] if strong}, \
        {s[0] for s in ob.syms.values() if s[3] == 2 and s[1] == 0 and not s[2]} - weak, {s[0] for s in ob.syms.values() if s[3] == 2 and (s[1] > 0 or s[2])}


def main():
    argv = sys.argv[1:]
    rest = argv[argv.index("--") + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("link", "work", "reach", "data", "cut"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--count", type=int, default=60)
    a = ap.parse_args(argv[:argv.index("--")])
    opt = dict(zip(rest[::2], rest[1::2]))
    loose = [rest[i + 1] for i, x in enumerate(rest) if x == "--loose"]
    os.makedirs(a.work, exist_ok=True)
    U.setup(opt["--objdir"], opt["--rows"], opt["--self"], opt["--exe"], None)
    pe, covers, slf, fails = G["pe"], G["covers"], G["self"], 0
    before, after = load(f"{a.data}/objs.txt"), load(f"{a.reach}/objs.txt")
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)

    def say(ok, what, why=""):
        nonlocal fails
        fails += not ok
        print(("pass  " if ok else "FAIL  ") + what + (f": {why}" if why else ""))

    # ---- 1. and 2.: the real linker
    cutin = collections.Counter(q[0] for q in tsv(f"{a.reach}/unreached.tsv"))
    pick, have, known = [], set(), set()                 # have: names with a strong definition, known: all names defined
    for o in sorted(cutin, key=lambda o: (-min(cutin[o], 9), o))[::3 if a.count < 300 else 1]:
        d, _, every = needs(before[o]) if o in covers else (set(), 0, set())
        if every and not d & known and not every & have:  # else LNK2005: two definitions, and one of them is not pick-any
            pick.append(o)
            have |= d
            known |= every
        if len(pick) == a.count:
            break
    defs = [needs(before[o]) for o in pick]
    first = {}
    with mp.get_context("fork").Pool(2) as p:            # name -> the object that supplies it after the cut, `?` if several have it
        ends = load(f"{a.reach}/objs.txt")
        for o, (_, _, x) in zip(ends, p.imap(needs, ends.values(), chunksize=200)):
            for n in x:
                first[n] = o if n not in first else "?"
    outside = sorted(set().union(*(u for _, u, _ in defs)) - set().union(*(x for _, _, x in defs)))
    stand = a.work + "/standin.obj"

    def standin(names):
        open(stand, "wb").write(coffedit.image([(".data", 0xC0000040 | 0x300000, b"\0" * (4 * len(names) + 4), [])], [(n, 0, 4 * i) for i, n in enumerate(names)]))
    standin(outside)
    rows = {}
    for o in pick:
        ext = {L.own_row(s[0]) or L.blank(s[0]): s[0] for s in L.Obj(read(before[o])).syms.values() if s[1] > 0 and s[3] == 2}
        rows.update({ext.get(r) or ext.get(L.blank(slf[r])): o for r in covers[o] if r in slf and (r in ext or L.blank(slf[r]) in ext)})

    def link(tag, path):
        """(names in the map with their object, names unresolved)"""
        f = f"{a.work}/{tag}"
        open(f + ".rsp", "w").write("".join(f'"{win(p)}"\n' for p in [path[o] for o in pick] + [stand]) + "".join(f'"/INCLUDE:{n}"\n' for n in sorted(rows)))
        r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(f + ".map"), "/out:" + win(f + ".dll"),
                                   "@" + win(f + ".rsp")], capture_output=True, text=True, errors="replace", env={k: v for k, v in os.environ.items() if k != "LINK"})
        un = {m.group(1) or m.group(2) for l in r.stdout.splitlines() for m in [re.search(r'LNK20(?:01|19): unresolved external symbol (?:"[^"]*" \((\S+)\)|(\S+))', l)] if m}
        at = {}
        for l in open(f + ".map", encoding="latin-1") if os.path.exists(f + ".map") else ():
            m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +[0-9a-f]{8} (?:f| ) (?:i| ) (\S+)$", l.rstrip())
            if m:
                at.setdefault(m.group(1), m.group(2)[:-4].lower())
        other = [l for l in r.stdout.splitlines() if "error" in l and "LNK20" not in l and "LNK1120" not in l]
        print(f"  {tag}: {len(pick)} objects, rc {r.returncode}, names in the map {len(at)}, unresolved {len(un)}" + "".join("\n    " + x[:200] for x in other[:3]))
        for x in (".dll", ".lib", ".exp", ".map", ".rsp"):
            if os.path.exists(f + x):
                os.remove(f + x)
        return at, un

    def expect(path):
        """what reach.py says for these objects: ({function or table that it keeps: object}, all of them)"""
        g = reach.Graph(lambda f, ps: map(f, ps), [path[o] for o in pick] + [stand], set(), {o: () for o in pick}, slf, {}, set())
        start = {g.first[n] for n in rows if n in g.first}
        names, comdat = collections.defaultdict(set), {}
        for o in pick:
            ob = L.Obj(read(path[o]))
            comdat[o] = {k for k, s in enumerate(ob.secs, 1) if s[9] & coffedit.COMDAT}
            start |= {(o, k) for k in range(1, len(ob.secs) + 1) if k not in comdat[o] and (o, k) in g.edges}
        seen = g.walk(start)
        every = {n: x for n, x in g.first.items() if x[0] in comdat and x[1] in comdat[x[0]]}
        return {n: x[0] for n, x in every.items() if x in seen}, every
    if len(outside) + len(rows) == 0:
        sys.exit("no objects to test")
    at, un = link("before", before)
    keep, every = expect(before)
    kept = {n for n in every if n in at}
    say(not un and kept == set(keep), "link.exe /OPT:REF keeps what reach.py reaches",
        f"{len(every)} functions, tables and constants, reached {len(keep)}, kept {len(kept)}; only reach.py {len(set(keep) - kept)}, only link.exe {len(kept - set(keep))} " + " ".join(sorted(kept ^ set(keep))[:3])[:200])
    defs = [needs(after[o]) for o in pick]
    now = set().union(*(u for _, u, _ in defs)) - set().union(*(x for _, _, x in defs))
    late = now - set(outside)
    standin(sorted(set(outside) | late))
    at2, un2 = link("after", after)
    gone = (kept - set(at2)) | {n for n in late if n not in first}
    print(f"  names that only the cut made undefined here {len(late)}, all supplied by other objects of the link: {all(n in first for n in late)}")
    say(not un2 and not gone, "after the cut nothing is unresolved and the same functions stay", " ".join(sorted(un2 | gone)[:3])[:200])
    print(f"  names from outside that the cut objects do not ask for any more: {len(set(outside) - now)}")

    # ---- 3. mistakes in the whole link
    full = load(f"{a.reach}/objs.txt")
    home = {r: o for o, rs in covers.items() for r in rs}
    folder = a.work + "/m"
    os.makedirs(folder, exist_ok=True)
    new, want = {}, {}                                   # object -> changed file; what must be reported

    def put(o, b):
        new[o] = f"{folder}/{o}.obj"
        open(new[o], "wb").write(b)
    # the calls of landed rows in their own object, by what they reach
    wide = [o for o in sorted(covers) if o in full and len(covers[o]) == 1 and next(iter(covers[o])) in slf][5000::7]
    tables = {q[0]: int(q[1], 16) for q in tsv(f"{a.cut}/tables_written.tsv")}
    byplace = sorted((t, n) for n, t in tables.items())

    def own(o):
        """(object, section of its row, relocations of that section as (offset, name, type, storage class, section of the name))"""
        ob = L.Obj(read(full[o]))
        r = next(iter(covers[o]))
        k = next((s[1] for s in ob.syms.values() if s[1] > 0 and s[4] and (L.own_row(s[0]) == r or L.blank(s[0]) == L.blank(slf[r]))), 0)
        return ob, k, [(ra, ob.syms[si][0], rt, ob.syms[si][3], ob.syms[si][1]) for ra, si, rt in ob.relocs(k)] if k and ob.secs[k - 1][9] & coffedit.COMDAT else []
    for o in wide:
        if len(want) == 5:
            break
        ob, k, rel = own(o)
        calls = [x for x in rel if x[2] == 0x14 and x[3] == 2 and x[4] == 0 and L.blank(x[1]) in G["addrs"] and first.get(x[1], "?") not in ("?", o)]
        helper = [x for x in rel if x[2] == 0x14 and x[3] == 2 and x[4] > 0 and x[4] != k and first.get(x[1]) == o and ob.secs[x[4] - 1][9] & coffedit.COMDAT]
        store = [x for x in rel if x[2] == 6 and x[3] == 2 and x[1] in tables and not struct.unpack_from("<I", ob.data(k), x[0])[0]]
        if "cut" not in want and helper:
            put(o, coffedit.cut(read(full[o]), (), sections={helper[0][4]}))
            want["cut"] = o, f"a reached function taken out ({helper[0][1][:50]} of {o})", helper[0][1]
        elif "trap" not in want and calls:
            put(o, coffedit.edit(read(full[o]), moves={(k, calls[0][0]): "__lk_unreached"}))
            want["trap"] = o, f"a reached use that goes to the trap (in {o})", o
        elif "row" not in want and len({x[1] for x in calls}) > 1:
            y = next(x for x in calls if x[1] != calls[0][1])
            put(o, coffedit.edit(read(full[o]), moves={(k, calls[0][0]): y[1]}))
            want["row"] = o, f"a use bound to the wrong row (in {o})", ("row", "other", y[1])
        elif "store" not in want and store:
            i = next(i for i, x in enumerate(byplace) if x[1] == store[0][1])
            z = next(x[1] for x in byplace[i + 1:] + byplace[:i] if x[0] != byplace[i][0])
            put(o, coffedit.edit(read(full[o]), moves={(k, store[0][0]): z}))
            want["store"] = o, f"a store of a table's address bound to the next table (in {o})", ("table store", "other", z)
        elif "lost" not in want and not calls and not store and not helper and len(ob.syms) > 4 and ob.secs[k - 1][9] & coffedit.COMDAT and first.get(slf[next(iter(covers[o]))], "") == o:
            put(o, coffedit.cut(read(full[o]), (), sections={k}))
            want["lost"] = o, f"a row's own function missing ({o})", o
    # two tables of objects exchanged: each gets the other's name
    right = [q for q in tsv(opt["--vft"]) if q[6] and " " not in q[1] and q[1] and q[6] in full and q[6] not in new]
    pair = None
    for q, w in zip(right[100:], right[101:]):
        if q[6] == w[6]:
            continue
        ok = [n in {s[0] for s in L.Obj(read(full[o])).syms.values() if s[1] > 0 and s[3] == 2} for n, o in ((q[0], q[6]), (w[0], w[6]))]
        if all(ok) and first.get(q[0]) == q[6] and first.get(w[0]) == w[6] and pe.read(int(q[1], 16), 4) != pe.read(int(w[1], 16), 4):
            pair = q, w
            break
    (q, w) = pair
    for x, y in ((q, w), (w, q)):
        put(x[6], coffedit.edit(read(full[x[6]]), rename={x[0]: y[0]}))
    want["tables"] = q[6], f"two tables of objects exchanged ({q[0][:40]}, {w[0][:40]})", ("table", "other", None)
    # one slot of a table written from the exe
    ob = L.Obj(read(full["vft"]))
    x = next(x for x in ob.relocs(1)[2000:] if ob.syms[x[1]][0] in first)
    y = next(z for z in ob.relocs(1)[2100:] if ob.syms[z[1]][0] != ob.syms[x[1]][0] and ob.syms[z[1]][1] == 0)
    os.makedirs(folder + "/t", exist_ok=True)
    new["vft"] = folder + "/t/vft.obj"
    open(new["vft"], "wb").write(coffedit.edit(read(full["vft"]), moves={(1, x[0]): ob.syms[y[1]][0]}))
    shutil.copy(f"{a.cut}/tables_written.tsv", folder + "/t/tables_written.tsv")
    want["slot"] = "vft", "a wrong slot in a table written from the exe", ("tables written", "other", ob.syms[y[1]][0])
    lst = folder + "/objs.txt"
    open(lst, "w").writelines(new.get(o, p) + "\n" for o, p in full.items())
    r = subprocess.run([sys.executable, f"{HERE}/check_link.py", *rest, "--objs", lst, "--alias", f"{a.data}/alias.rsp", "--reach", a.reach, "--out", folder + "/out"], capture_output=True, text=True)
    bad = tsv(folder + "/out/wrong.tsv") if os.path.exists(folder + "/out/wrong.tsv") else []
    if r.returncode != 1 or not bad:
        print(r.stdout[-600:], r.stderr[-600:])
    errors = [l for l in r.stdout.splitlines() if l.startswith("    error:")]
    for k in ("cut", "row", "trap", "store", "slot", "tables", "lost"):
        if k not in want:
            say(False, k, "no example found")
            continue
        o, what, sign = want[k]
        if isinstance(sign, tuple):
            hit = [q for q in bad if q[0] == o and q[3] == sign[0] and q[4] in (sign[1], "no_row", "same") and (sign[2] is None or sign[2] == q[5] or sign[2] in q[6])]
            say(bool(hit), what, " ".join(hit[0][2:6])[:150] if hit else "not reported")
        else:
            hit = [l for l in errors if sign in l]
            say(bool(hit) and r.returncode == 1, what, hit[0].strip()[:150] if hit else "not reported")
    # ---- 4. a reached function on the list of those left out
    o, n = next((o, s[0]) for o in wide if o not in new for s in L.Obj(read(before[o])).syms.values() if s[1] > 0 and s[4] and L.blank(s[0]) == L.blank(slf[next(iter(covers[o]))]))
    open(folder + "/again.tsv", "w").write(f"name\tobject\tfunction\n_x\t{o}\t{n}\n")
    keepargs = [y for x in ("--rows", "--self", "--objdir", "--libnames", "--dropped") for y in (x, opt[x])] + [y for x in loose for y in ("--loose", x)]
    trap = [p for p in open(f"{a.reach}/objs.txt").read().split() if p.endswith("lk_unreached.obj")]
    r = subprocess.run([sys.executable, f"{HERE}/gen_reach.py", *keepargs, "--objs", f"{a.data}/objs.txt", "--alias", f"{a.data}/alias.rsp", "--again", folder + "/again.tsv", "--trap", trap[0] if trap else "none",
                        "--out", folder + "/again"], capture_output=True, text=True)
    hit = [l for l in r.stdout.splitlines() if "ERROR" in l and o in l]
    say(r.returncode == 1 and bool(hit), "a reached function left out of the count of unreadable uses", hit[0].strip()[:150] if hit else r.stderr[-200:])
    shutil.rmtree(folder)
    os.remove(stand)
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
