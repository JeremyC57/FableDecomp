#!/usr/bin/env python3
"""test_vars.py --link link.exe --work <folder> --cut <folder of gen_cut.py> --made <folder of gen_vars.py> <the arguments of check_data.py>
Tests of gen_vars.py. The real linker on the changed objects and the data object: every object with a section that holds a variable that went
and one that stays, every object whose variable had a section of its own with a start-up pointer attached, and every object of the addresses with
several storages. In the image each use must hold the address of its variable, a variable that went lies where retail has it, one that
stays keeps its place in its section, and the start-up pointers are retail's. The same with one object unchanged must fail. Then check_data.py on
deliberate mistakes, and gen_vars.py on two objects of one external name, one of them with another first value: none may go."""
import argparse
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_data as K
import coffedit
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G
rows = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().split("\n")[1:] if l]
load = lambda p: L.Obj(open(p, "rb").read())


def linked(a, path, before, objs, gone, start, tag):
    """[what is wrong] in the image of these objects. gone: {(object, section, value) of the original variable: (name, retail address)}"""
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    f = f"{a.work}/{tag}"
    open(f + ".rsp", "w").write("".join(f'"{win(path[o])}"\n' for o in objs) + f'"{win(a.data)}"\n')
    r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(f + ".map"), "/out:" + win(f + ".dll"),
                               "@" + win(f + ".rsp")], capture_output=True, text=True, errors="replace", env={k: v for k, v in os.environ.items() if k != "LINK"})
    if not os.path.exists(f + ".dll"):
        return ["no image: " + r.stdout[-300:]]
    ours = {s[0] for s in load(a.data).syms.values() if s[1] > 0 and s[3] == 2}
    bad = sorted({f"defined twice: {x}" for l in r.stdout.splitlines() if "LNK2005" in l or "LNK4006" in l for x in ours if f"({x})" in l or f" {x} " in l}) + [l for l in r.stdout.splitlines() if re.search(r"LNK(1|4078|2[1-9]|20[2-9])", l)]
    im, glob, priv, crt = L.PE(f + ".dll"), {}, collections.defaultdict(set), []
    heads = [int(l.split()[-1], 16) for l in open(f + ".map", encoding="latin-1") if "Preferred load address" in l]
    for l in open(f + ".map", encoding="latin-1"):
        m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) (?:f| ) (?:i| ) (\S+)$", l.rstrip())
        if m:
            glob.setdefault(m.group(1), int(m.group(2), 16))
            priv[(m.group(1), m.group(3)[:-4].lower())].add(int(m.group(2), 16))
        m = re.match(r"^ ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H \.CRT\$XC", l)
        if m:
            crt.append([int(m.group(i), 16) for i in (1, 2, 3)])
    n, base, want, rowsof = collections.Counter(), collections.Counter(), collections.Counter(), {}
    for o in objs:
        ob, old, got = load(path[o]), load(before[o]), None
        va = V.variables(ob)
        place = {}                                       # code section -> its address in the image
        for i, s in ob.syms.items():
            if s[1] > 0 and s[4] and ob.secs[s[1] - 1][9] & 0x20:
                x = priv.get((s[0], o))
                if x and len(x) == 1 and s[1] not in place:
                    place[s[1]] = next(iter(x)) - s[2]
        stay = {}
        for k in range(1, len(ob.secs) + 1):
            isptr = V.secname(ob, k).startswith(".CRT$XC")
            for ra, si, rt in ob.relocs(k):
                s = ob.syms[si]
                if isptr and s[1] in place:
                    want[place[s[1]] + s[2]] += 1
                    continue
                if k not in place or rt != 6:
                    continue
                v, add = im.u32(place[k] + ra), struct.unpack_from("<I", ob.data(k), ra)[0]
                x = (v - add) & 0xFFFFFFFF
                if s[3] == 2 and s[0] in ours:
                    n["uses of variables that went"] += 1
                    if x != glob.get(s[0]):
                        bad.append(f"{s[0][:50]} in {o}: a use does not hold its address")
                elif si in va and s[3] == 3:
                    n["uses of variables that stay"] += 1
                    stay.setdefault(si, set()).add(x)
        for si, xs in stay.items():
            s = ob.syms[si]
            w = V.D.width(ob, s)
            if ob.secs[s[1] - 1][9] & 0x40 and not any(s[2] <= q[0] < s[2] + w for q in ob.relocs(s[1])) and im.read(min(xs), w) != ob.data(s[1])[s[2]:s[2] + w]:
                bad.append(f"{s[0][:50]} in {o}: not its bytes where it is used")
            known = priv.get((s[0], o))
            if len(xs) != 1 or known and not xs <= known:
                bad.append(f"{s[0][:50]} in {o}: uses do not agree with the place of the variable")
            if not known:
                n["of them without a line in the map"] += 1
            if any(x in glob.values() and x not in (known or ()) for x in xs):
                bad.append(f"{s[0][:50]} in {o}: lies on another name")
            if not any(q[0] == s[0] and q[1:4] == s[1:4] for q in old.syms.values()):
                bad.append(f"{s[0][:50]} in {o}: another place in its section than before")
            rowsof.setdefault((o, s[1]), set()).update((next(iter(xs)) - s[2],))
        n["variables that went"] += sum(oo == o and any(s[3] == 2 and s[0] == x for s in ob.syms.values()) for (oo, _, _), (x, _) in gone.items())
    for x, t in set(gone.values()):                      # the three sections of data.obj are laid out like retail's: one distance for each
        if x not in glob:
            bad.append(f"{x}: not in the image")
        else:
            base[(x, glob[x] - t)] += 1
    for (o, sec), xs in rowsof.items():                  # two variables that stay in one section: one start of the section
        if len(xs) > 1:
            bad.append(f"section {sec} of {o}: the variables that stay moved against each other")
    sec_of = {s[0]: s[1] for s in load(a.data).syms.values() if s[1] > 0 and s[3] == 2}
    votes = collections.defaultdict(collections.Counter)
    for x, d in base:
        votes[sec_of[x]][d] += 1
    bad += [f"{x[:50]}: at another place than retail's" for x, d in sorted(base) if d != votes[sec_of[x]].most_common(1)[0][0]]
    n["names at retail's place"] = len(base)
    have = collections.Counter()
    for k, off, size in crt:
        sec = im.secs[k - 1]
        have.update(v for v in (im.u32(sec[1] + off + i) for i in range(0, size, 4)) if v)
    n["start-up pointers"] = sum(have.values())
    if have != want:
        bad.append(f"start-up pointers: {sum(have.values())} in the image, {sum(want.values())} in the objects")
    print(f"  {tag}: {len(objs)} objects, " + ", ".join(f"{k} {v}" for k, v in n.items()))
    for x in (".dll", ".lib", ".exp", ".map", ".rsp"):
        if os.path.exists(f + x):
            os.remove(f + x)
    return bad


def made(a, away=True):
    """[what is wrong]: cl compiles two objects; the first one's `went` and `wentz` go to the second one's"""
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    f = a.work + "/made"
    # each function returns an address; retail's kind of object: file-local and external variables in one section
    open(f + "1.cpp", "w").write("static int low = 0x11111111; int went = 0x22222222; static int high = 0x33333333;\nstatic int lowz; int wentz; static int highz;\n" + "".join(
        f'extern "C" int* at_{x}() {{ return &{x}; }}\nextern "C" void set_{x}(int v) {{ {x} = v; }}\n' for x in ("low", "went", "high", "lowz", "wentz", "highz")))
    open(f + "2.cpp", "w").write("int pad = 1; int went = 0x44444444; int wentz = 0x55555555;\n")
    env = {k: v for k, v in os.environ.items() if k not in ("LINK", "CL")}
    for i in "12":
        subprocess.run(wine + [os.path.join(os.path.dirname(a.link), "cl.exe"), "/nologo", "/c", "/O2", "/Gy", "/Fo" + win(f + i + ".obj"), win(f + i + ".cpp")], capture_output=True, env=env)
    b = open(f + "1.obj", "rb").read()
    ob = L.Obj(b)
    d = {s[0]: s for s in ob.syms.values()}
    away_ = {(x, d[x][1], d[x][2]): x for x in ("?went@@3HA", "?wentz@@3HA")}
    shared = d["?went@@3HA"][1] == d["_low" if "_low" in d else "?low@@3HA"][1]
    if away:
        open(f + "1.obj", "wb").write(coffedit.edit(b, away=away_))
    r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE", "/OPT:NOREF", "/OPT:NOICF", "/MAP:" + win(f + ".map"), "/out:" + win(f + ".dll"), win(f + "1.obj"), win(f + "2.obj")],
                       capture_output=True, text=True, errors="replace", env=env)
    bad = [l for l in r.stdout.splitlines() if "LNK" in l] + ([] if shared else ["not one section: the test tests nothing"])
    im, at = L.PE(f + ".dll"), {}
    for l in open(f + ".map", encoding="latin-1"):
        m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) ", l)
        if m:
            at[m.group(1)] = int(m.group(2), 16)
    use, ob = {}, L.Obj(open(f + "1.obj", "rb").read())
    for i, s in ob.syms.items():
        if s[0].startswith(("_at_", "_set_")) and s[1] > 0:
            use.setdefault(s[0].split("_")[2], set()).update(im.u32(at[s[0]] + ra - s[2]) for ra, _, rt in ob.relocs(s[1]) if rt == 6)
    word = {"low": 0x11111111, "high": 0x33333333, "went": 0x44444444, "wentz": 0x55555555, "lowz": 0, "highz": 0}
    for x, v in word.items():
        if len(use[x]) != 1 or (im.u32(min(use[x])) or 0) != v:
            bad.append(f"{x}: the uses do not lead to its value")
    if use["went"] != {at.get("?went@@3HA")} or use["wentz"] != {at.get("?wentz@@3HA")}:
        bad.append("the uses do not lead to the other object's variable")
    old = {x: next(s for n, s in d.items() if n.strip("?_").split("@")[0] == x) for x in ("low", "high", "lowz", "highz")}
    for x, y in (("low", "high"), ("lowz", "highz")):
        if min(use[y]) - min(use[x]) != old[y][2] - old[x][2]:
            bad.append(f"{x} and {y} moved against each other")
    for x in ("1.cpp", "2.cpp", "1.obj", "2.obj", ".dll", ".map", ".lib", ".exp"):
        if os.path.exists(f + x):
            os.remove(f + x)
    return bad


def main():
    argv, own = sys.argv[1:], {}
    for x in ("--link", "--work", "--cut", "--made"):
        i = argv.index(x)
        own[x[2:]] = argv[i + 1]
        del argv[i:i + 2]
    a = K.arguments(argv)
    for x, y in own.items():
        setattr(a, x, y)
    os.makedirs(a.work, exist_ok=True)
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    fails = 0

    def say(ok, what, why=""):
        nonlocal fails
        fails += not ok
        print(("pass  " if ok else "FAIL  ") + what + (f": {why}" if why else ""))
    name = lambda p: os.path.basename(p)[:-4]
    path, before = {name(p): p for p in open(a.objs).read().split()}, {name(p): p for p in open(a.cut + "/objs.txt").read().split()}
    vs, local, start = rows(a.made + "/vars.tsv"), rows(a.made + "/local.tsv"), set(V.startup(G["pe"]))
    gone = {(q[2], int(q[4]), int(q[5])): (q[0], int(q[1], 16)) for q in local}
    for q in vs:
        if L.var_name(int(q[1], 16)) != q[0]:
            for o in q[4].split():
                gone.update({(o, s[1], s[2]): (q[0], int(q[1], 16)) for s in load(before[o]).syms.values() if s[0] == q[0] and s[3] == 2 and (s[1] > 0 or s[2])})
    mixed, chained = set(), set()
    for o in {k[0] for k in gone}:
        ob = load(before[o])
        for i, v in V.variables(ob).items():
            flags = ob.secs[v[1] - 1][9] if v[1] else 0
            if v[1] and not flags & coffedit.COMDAT and (o, v[1], v[2]) not in gone and v[6] and any(k[:2] == (o, v[1]) for k in gone):
                mixed.add(o)
        if any(s[9] & coffedit.COMDAT and s[0].startswith(b".CRT") for s in ob.secs):
            chained.add(o)
    split = {x.rsplit("@", 1)[1] for q in rows(a.made + "/split.tsv") if q[1] == "yes" for x in q[2].split(" ")}
    split = {o for x in split for o in x.split(",")}
    for what, s in (("a section with one that went and one that stays", mixed), ("a start-up pointer attached to a variable that went", chained), ("addresses with several storages", split)):
        s = sorted(s & set(path))
        p = linked(a, path, before, s, gone, start, "linked")
        say(bool(s) and not p, f"the real linker, {what} ({len(s)} objects)", "; ".join(p[:3]))
    p = made(a)
    say(not p, "the real linker on a compiled object, one variable that goes between two that stay, in .data and in .bss", "; ".join(p[:3]))
    p = made(a, away=False)
    say(bool(p), "the same without the change", "; ".join(p[:3])[:160])
    ext = next(q for q in vs if L.var_name(int(q[1], 16)) != q[0] and len(q[4].split()) > 1 and all(x in path for x in q[4].split()))
    o = ext[4].split()[0]
    p = linked(a, {**path, o: before[o]}, before, ext[4].split(), gone, start, "mistake")
    say(any(ext[0][:50] in x for x in p), f"the real linker, one object keeps {ext[0][:40]}", p[0] if p else "")

    # check_data.py on a part of the link: these objects, right and with one mistake
    extra = next(q for q in rows(a.made + "/startup.tsv") if int(q[2]) and int(q[1]) > int(q[2]) and q[0] in path)[0]
    only = next(q for q in rows(a.made + "/startup.tsv") if q[1] == "1" and q[2] == "0" and q[0] in path)[0]
    two = [next(q for q in local if q[2] in path and int(x[1], 16) == int(q[1], 16)) for x in vs if x[0].startswith("__lkvar_")][:400]
    pair = next((x, y) for x in two for y in two if x[2] == y[2] and x[1] != y[1])
    some = sorted({extra, only, pair[0][2]} | set(ext[4].split()) | split | mixed)
    most = [p for o, p in path.items() if o not in some][::12]
    lay = collections.defaultdict(list)                  # check_data.py finds the place of each section of the data object by a use: some objects for the sections with few names
    for s in load(a.data).syms.values():
        if s[1] > 0 and s[3] == 2:
            lay[s[1]].append(s[0].encode("latin-1"))
    for ns in (v for v in lay.values() if len(v) < 20):
        most += [p for p in path.values() if any(x in open(p, "rb").read() for x in ns)][:3]
    most = [p for p in dict.fromkeys(most) if p not in {path[o] for o in some}]

    def judged(change, state=None):
        if state is None:
            q = {**{o: path[o] for o in some}, **change}
            open(a.work + "/objs.txt", "w").write("".join(p + "\n" for p in list(q.values()) + most))
            a.objs = a.work + "/objs.txt"
            state = K.collect(a)
        return {tuple(e) for e in K.judge(state, a.data, a.alias)[0]}, state
    good, state = judged({})

    def wrong(what, kind, change=None, st=None):
        e = judged(change or {}, st)[0] - good
        hit = sorted(x for x in e if x[0] == kind)
        say(bool(hit), what, (" ".join(hit[0]) + f" ({len(e)} errors)")[:180] if hit else f"not noticed under `{kind}` ({len(e)} errors)")
    f = a.work + "/changed/"
    os.makedirs(f, exist_ok=True)

    def changed(o, b):
        open(f + o + ".obj", "wb").write(b)
        return {o: f + o + ".obj"}
    wrong(f"an object keeps {ext[0][:40]}, that the data object defines", "double", {o: before[o]})
    wrong(f"an object keeps a file-local variable that has the one storage ({pair[0][3][:40]})", "double", {pair[0][2]: before[pair[0][2]]})
    x = next(q for q in vs if int(q[2]) >= 8)
    keep = G["local"]
    G["local"] = keep + [("some", "inside", 4, int(x[1], 16) + 4, 0)]
    wrong(f"a file-local variable inside {x[0][:40]}", "double", st=state)
    G["local"] = keep
    b = open(path[pair[0][2]], "rb").read()
    wrong(f"a use of {pair[0][0]} goes to {pair[1][0]}", "address", changed(pair[0][2], b.replace(pair[0][0].encode(), pair[1][0].encode())))
    wrong("a start-up pointer that retail does not have", "startup", {extra: before[extra]})
    ob = load(path[only])
    null = {(k, ra) for k in range(1, len(ob.secs) + 1) for ra, _, _ in ob.relocs(k) if V.secname(ob, k).startswith(".CRT$XC")}
    wrong("a start-up pointer lost", "startup", changed(only, coffedit.edit(open(path[only], "rb").read(), nulls=null)))
    keep = G["pointers"]
    G["pointers"] = keep + keep[:1]
    wrong("two start-up pointers to one function", "startup", st=state)
    G["pointers"] = keep
    say(L.var_name(int(pair[0][1], 16)) == pair[0][0] and all(L.var_name(int(q[1], 16)) == q[0] for q in local), "a generated name says its address")

    # gen_vars.py: all or nothing for an external name
    small = f + "cut"
    os.makedirs(small, exist_ok=True)
    # two file-local variables with stored bytes at one address, given one external name
    X = "?lk_test@@3HA"
    by = collections.defaultdict(list)
    for x in local:
        ob = load(before[x[2]])
        if ob.secs[int(x[4]) - 1][9] & 0x40 and any(ob.data(int(x[4]))[int(x[5]):int(x[5]) + 1]) and not any(ra <= int(x[5]) < ra + 4 for ra, _, _ in ob.relocs(int(x[4]))):
            by[x[1]].append(x)
    pairs = next(x for x in by.values() if len({y[2] for y in x}) > 1)[:2]
    d = [x[2] for x in pairs]
    off = load(before[d[0]]).secs[int(pairs[0][4]) - 1][4] + int(pairs[0][5])

    def run(change, d=d, whole=False):
        for y in pairs:
            open(f"{small}/{y[2]}.obj", "wb").write(coffedit.edit(open(before[y[2]], "rb").read(), public={(y[3], int(y[4]), int(y[5])): X}))
        for x in d if whole else ():
            shutil.copy(before[x], f"{small}/{x}.obj")
        if change:
            change()
        open(small + "/objs.txt", "w").write("".join(f"{small}/{x}.obj\n" for x in d))
        r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_vars.py"), "--exe", a.exe, "--root", a.root, "--rows", a.rows, "--self", a.self,
                            "--objdir", a.objdir, "--cut", small, *[x for p in a.pdb for x in ("--pdb", p)], "--out", f + "out", "--jobs", "1"], capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stderr[-600:])
        return {x[0] for x in rows(f + "out/vars.tsv")}, {x[0]: x[6] for x in rows(f + "out/left.tsv")}, {(x[0], x[1]) for x in rows(f + "out/values.tsv")}
    went, left, _ = run(None)
    say(X in went, "gen_vars.py on two objects that define one external name: it goes", left.get(X, ""))

    def other():
        b = bytearray(open(f"{small}/{d[0]}.obj", "rb").read())
        b[off] ^= 1
        open(f"{small}/{d[0]}.obj", "wb").write(b)
    went, left, values = run(other)
    say(X not in went and (d[0], X) in values, "the same with another first value in one of them: none goes, and it is on the list", left.get(X, ""))
    # another size: a variable that another object's name needs more of. Alone it goes, together with that object it stays
    done = False
    for q in rows(a.made + "/left.tsv"):
        who = re.search(r"offset \d+ in (\w+)", q[6])
        if who and "," not in q[1] and not done:
            went, left, _ = run(None, [q[1]], True)
            w2, l2, values = run(None, [q[1], who.group(1)], True)
            say(q[0] in went and q[0] not in w2 and (q[1], q[0]) in values, f"gen_vars.py on {q[0][:40]}: alone it goes, with an object that uses more there it stays", l2.get(q[0], left.get(q[0], "")))
            done = True
    if not done:
        say(False, "no variable on the list that is too small")
    shutil.rmtree(a.work + "/changed")
    os.remove(a.work + "/objs.txt")
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
