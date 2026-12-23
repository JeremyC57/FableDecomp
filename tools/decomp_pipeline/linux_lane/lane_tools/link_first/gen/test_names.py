#!/usr/bin/env python3
"""test_names.py --cut <folder of gen_cut.py> --link link.exe --work <folder> -- <the arguments of check_link.py without --objs, --alias, --out>
The shared names and the private functions of gen_cut.py, with the real linker on small sets of its objects, then deliberate mistakes.
  shared    objects that use shared names, with the homes of these rows: every use must hold the address of the row it goes to. Today no object
            means two rows by one name; so one is made: in the exe (in memory) one of two uses of a name points at another of its rows
  private   objects that have a private function each, with exception funclets of its own among them: no LNK2005, and every use holds the
            address of the object's own copy; also uses that cl wrote through a weak name with the private function as its default
  alike     two objects with equal copies of a function that cl marked `no duplicates`: they link; with the old mark the linker reports LNK2005 and
            check_link.py says `defined twice`
  library   an object that defines a function which an import library defines too, with an object that imports it and the libraries: with the function external the
            linker reports LNK2005 and check_link.py says `defined twice`; the cut object links
  binding   a use of a copy that was taken out, when a library has the name as well: it holds the address of the home row. Cut as gen_cut.py did it before, without the home's
            name in the use, the linker takes the library's function, and gen_cut.py's own reading and check_link.py both say so
  export    an object that orders an export: linked as cl made it the image has an export directory, after the cut none
  mistakes  one use bound to the wrong row; a shared name that keeps a definition; a private function that an object without a copy needs"""
import argparse
import collections
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import gen_cut as GC
import lkcommon as L
import uses as U

HERE = os.path.dirname(os.path.abspath(__file__))
fails = []


def say(ok, what):
    if not ok:
        fails.append(what)
    print(("pass  " if ok else "FAIL  ") + what)


def main():
    argv = sys.argv[1:]
    rest = argv[argv.index("--") + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("cut", "link", "work"):
        ap.add_argument("--" + x, required=True)
    a = ap.parse_args(argv[:argv.index("--")])
    os.makedirs(a.work, exist_ok=True)
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    tsv = lambda f: [l.split("\t") for l in open(f"{a.cut}/{f}", encoding="utf-8").read().splitlines()[1:]]
    path = {os.path.basename(p)[:-4]: p for p in open(f"{a.cut}/objs.txt").read().split()}
    obj = lambda o: L.Obj(open(path[o], "rb").read())

    def link(tag, objs, libs=()):
        """({code: count}, {name: address} of the external names, the image, unresolved names)"""
        f = f"{a.work}/{tag}"
        open(f + ".rsp", "w").write("".join(f'"{win(p)}"\n' for p in [*objs, *libs]))
        r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE:UNRESOLVED", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(f + ".map"),
                                   "/out:" + win(f + ".dll"), "@" + win(f + ".rsp"), "@" + win(f"{a.cut}/alias.rsp")], capture_output=True, text=True, errors="replace",
                           env={k: v for k, v in os.environ.items() if k != "LINK"})
        codes = collections.Counter(re.findall(r"LNK\d{4}", r.stdout))
        at = {}
        for l in open(f + ".map", encoding="latin-1") if os.path.exists(f + ".map") else ():
            m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) (?:f| ) (?:i| ) (\S+)$", l.rstrip())
            if m:
                at.setdefault((m.group(3)[:-4].lower(), m.group(1)), int(m.group(2), 16))
        im = L.PE(f + ".dll") if os.path.exists(f + ".dll") else None
        un = {x or y for x, y in re.findall(r'unresolved external symbol (?:"[^\n]*?" \((\S+)\)|(\S+))', r.stdout)}
        for x in (".dll", ".lib", ".exp"):
            if os.path.exists(f + x):
                os.remove(f + x)
        return codes, at, im, un

    def check(tag, objs):
        """output lines and the lists of check_link.py for these objects"""
        lst = f"{a.work}/{tag}.txt"
        open(lst, "w").write("".join(p + "\n" for p in objs))
        r = subprocess.run([sys.executable, f"{HERE}/check_link.py", *rest, "--objs", lst, "--alias", f"{a.cut}/alias.rsp", "--out", f"{a.work}/{tag}_check"], capture_output=True, text=True)
        if r.stderr:                                        # 1 is an answer here: the mistakes give errors
            sys.exit(r.stderr[-800:])
        rd = lambda f: [l.split("\t") for l in open(f"{a.work}/{tag}_check/{f}", encoding="utf-8").read().splitlines()[1:]]
        return r.stdout, rd("open.tsv"), rd("wrong.tsv")

    def field(o, k, ra, at, im):
        """the address the linked use holds, from the function or table of the section that holds it"""
        ob = obj(o)
        lead = next((s for s in ob.syms.values() if s[1] == k and s[3] in (2, 3) and (s[4] and not s[2] or s[0].startswith("??_7")) and (o, s[0]) in at), None)
        if not lead:
            return None
        rt = next(t for r, _, t in ob.relocs(k) if r == ra)
        add = struct.unpack_from("<i", ob.data(k), ra)[0]
        u = at[(o, lead[0])] - lead[2] + ra
        return (im.u32(u) - add + (u + 4 if rt == 0x14 else 0)) & 0xFFFFFFFF
    # shared names
    moved, by = tsv("moved.tsv"), collections.defaultdict(lambda: collections.defaultdict(list))
    stays = {}                                           # object -> the uses that are left after the cut
    for o, k, ra, to, n, t, why in moved:
        if L.own_row(to) and o not in stays:
            ob = obj(o)
            lead = {s[1] for s in ob.syms.values() if s[1] > 0 and s[2] == 0 and s[3] == 2}
            stays[o] = {(j, x) for j in range(1, len(ob.secs) + 1) if j in lead for x, _, _ in ob.relocs(j)}
        if L.own_row(to) and (int(k), int(ra, 16)) in stays[o]:
            by[(o, n)][to].append((int(k), int(ra, 16)))
    opt = dict(zip(rest[::2], rest[1::2]))
    U.setup(opt["--objdir"], opt["--rows"], opt["--self"], opt["--exe"], None)
    G, pe = U.G, U.G["pe"]
    rowsof = {q[0]: q[1].split() for q in tsv("shared.tsv")}
    G.update(shared={n: set(v) for n, v in rowsof.items()}, to={r: L.own_name(r) for v in rowsof.values() for r in v}, code=set(rowsof), vaddr={}, split=set(), home=set(rowsof), alias={})
    homeof = {r: o for o, rs in G["covers"].items() for r in rs}
    # the made case: an object with two uses of one name that has only two rows
    o, nm = next(k for k, v in sorted(by.items()) if len(rowsof[k[1]]) == 2 and sum(map(len, v.values())) > 1 and "/obj/" in path[k[0]] and k[0] not in map(homeof.get, rowsof[k[1]]))
    orig = L.Obj(open(f"{opt['--objdir']}/{o}.obj", "rb").read())
    (t1, us), = by[(o, nm)].items()
    t2 = next(L.own_name(r) for r in rowsof[nm] if L.own_name(r) != t1)
    got, _ = U.places(o, orig)
    k, ra = us[1]
    u = next(va + ra - off for (sec, off), ps in got.items() if sec == k for end, va, _, _, dif in ps if off <= ra < end and dif is None)
    good, b = pe.b, bytearray(pe.b)
    struct.pack_into("<I", b, pe.off(u), (pe.u32(u) + int(L.own_row(t2), 16) - int(L.own_row(t1), 16)) & 0xFFFFFFFF)
    pe.b = bytes(b)
    mv = GC.moves(o, orig)
    pe.b = good
    goes = {x[:2]: x[2] for x in mv if x[3] == nm}
    say(goes.get(us[0]) == t1 and goes.get(us[1]) == t2, f"{o} means two rows by {nm[:50]}: each use goes to its own")
    f2 = f"{a.work}/{o}.obj"
    open(f2, "wb").write(coffedit.cut(coffedit.edit(orig.b, moves={x[:2]: x[2] for x in mv}), {q[1] for q in tsv("cut.tsv") if q[0] == o}))
    path[o] = f2
    by[(o, nm)] = {t1: [x for x in us if goes[x] == t1], t2: [x for x in us if goes[x] == t2]}
    made = o
    two = [(o, nm)] + sorted(k for k in by if k[0] != o)[::60]
    want = {to for k in two for to in by[k]} | {t2}
    home = {to: homeof[L.own_row(to)] for to in want}
    pick = sorted({o for o, _ in two} | set(home.values()))
    codes, at, im, un = link("shared", [path[o] for o in pick])
    n = bad = 0
    for o, x in two:
        for to, places in by[(o, x)].items():
            for k, ra in places:
                v = field(o, k, ra, at, im)
                if v is not None:
                    n += 1
                    bad += v != at.get((home[to], to))
    say(n > 30 and not bad and "LNK2005" not in codes, f"shared names: {len(two)} objects that use one, {len(pick)} objects linked, {n} uses hold the address of their row, {bad} do not")
    os.remove(f2)
    path[made] = next(p for p in open(f"{a.cut}/objs.txt").read().split() if p.endswith(f"/{made}.obj"))
    txt, op, wr = check("shared", [path[o] for o in pick])
    here = {L.own_row(to) for to in want}
    base = [x for x in wr if x[4] == "other" and x[7] in here]
    say(not base and "that still have a definition 0," in txt, "check_link.py agrees: none of these rows is missed, no shared name has a definition")
    # mistake: one use goes to another row of the same name
    o, nm = made, two[0][1]
    f = f"{a.work}/{o}.obj"
    open(f, "wb").write(coffedit.edit(open(path[o], "rb").read(), moves={us[0]: t2}))
    _, _, wr = check("wrong", [f if x == o else path[x] for x in pick])
    hit = [x for x in wr if x[0] == o and x[4] == "other" and x[7] == L.own_row(t1)]
    say(bool(hit), f"one use in {o} bound to the wrong row: " + (" ".join(hit[0][4:]) if hit else "not noticed"))
    os.remove(f)
    # mistake: a shared name keeps its definition in two homes
    hs = [(home[t], t) for t in (t1, t2)]
    fs = {}
    for h, t in hs:
        fs[h] = f"{a.work}/{h}.obj"
        open(fs[h], "wb").write(coffedit.edit(open(path[h], "rb").read(), rename={t: nm}))
    txt, _, _ = check("left", [fs.get(x, path[x]) for x in pick])
    say("that still have a definition 0," not in txt and f"still defined: {nm}" in txt, f"{nm[:50]} keeps its definition in two objects")
    txt, _, _ = check("left1", [fs.get(x, path[x]) if x == hs[0][0] else path[x] for x in pick])
    say("that still have a definition 0," not in txt and f"still defined: {nm}" in txt, "the same in only one object")
    for x in fs.values():
        os.remove(x)
    # private functions
    priv = {q[0]: q for q in tsv("private.tsv")}
    have, eh, weak = collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list)
    for o in sorted(path):
        if "/obj/" not in path[o]:
            continue
        ob = obj(o)
        assoc = set()
        if b"??_E" in ob.b or b"??_G" in ob.b:
            ob0 = L.Obj(open(f"{opt['--objdir']}/{o}.obj", "rb").read())
            for i in ob0.weak:
                if ob0.syms[i][0] in priv:
                    weak[ob0.syms[i][0]].append(o)
        for i, s in ob.syms.items():
            if s[0] == ".text$x" and s[1] > 0 and s[3] == 3:
                sp = struct.unpack_from("<I", ob.b, 8)[0]
                assoc.add(struct.unpack_from("<H", ob.b, sp + 18 * (i + 1) + 12)[0])
        for s in ob.syms.values():
            if s[1] > 0 and s[3] == 3 and s[4] and s[0] in priv:
                have[s[0]].append(o)
                if s[1] in assoc:
                    eh[s[0]].append(o)
    names = [x for x in sorted(eh) if len(eh[x]) > 1][:15] + sorted(x for x in have if len(have[x]) > 1)[::60] + sorted(weak)
    pick = sorted({o for x in names for o in (eh.get(x) or weak.get(x) or have[x])[:6 if x in weak else 3]})
    seen, keep = set(), []                               # two rows can define one variable: such a pair is not for this test
    for o in pick:
        ob = obj(o)
        v = {s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and not ob.secs[s[1] - 1][9] & coffedit.COMDAT}
        if not v & seen:
            seen |= v
            keep.append(o)
    pick = keep
    codes, at, im, un = link("private", [path[o] for o in pick])
    n = bad = thru = 0
    places = collections.defaultdict(set)
    for o in pick:
        ob = obj(o)
        for k in range(1, len(ob.secs) + 1):
            for ra, si, rt in ob.relocs(k):
                s = ob.syms[si]
                if s[0] not in priv or not s[4] or s[1] <= 0:
                    continue
                v = field(o, k, ra, at, im)
                if v is None:
                    continue
                n += 1
                bad += v != at.get((o, s[0]))
                thru += o in weak[s[0]]
                places[s[0]].add((v, o))
    several = sum(len({v for v, _ in p}) > 1 for p in places.values())
    say(n > 20 and not bad and thru and several and "LNK2005" not in codes,
        f"private functions: {len(names)} names, {sum(x in eh for x in names)} with funclets, {len(pick)} objects linked, {n} uses hold the address of their object's own copy ({thru} of them once through a weak name), {bad} do not; {several} names at several addresses")
    gone = {L.Obj(open(f"{opt['--objdir']}/{o}.obj", "rb").read()) for o in pick if any(o in v for v in weak.values())}
    gone = {ob.weak[i] for ob in gone for i in ob.weak if ob.syms[i][0] in priv}
    say(bool(gone) and not gone & un, f"{len(gone)} weak names with a private default have no use left: {len(gone & un)} of them unresolved")
    say(any(x in eh and len({v for v, _ in places[x]}) > 1 for x in places), "among them a name with exception funclets, once per object")
    # mistake: an object without a copy needs a private function
    x, o = next((x, o) for x in sorted(places) for _, o in sorted(places[x]) if x not in {q[0] for q in op})
    ob = obj(o)
    k, ra = next((k, r) for k in range(1, len(ob.secs) + 1) if ob.secs[k - 1][9] & 0x20 for r, si, t in ob.relocs(k) if ob.syms[si][0] == x)
    f = f"{a.work}/{o}.obj"
    b = bytearray(coffedit.edit(ob.b, moves={(k, ra): "$outside"}))                  # the use names the function, but no copy is seen: as in an object without one
    ob2 = L.Obj(bytes(b))
    i = next(i for i, s in ob2.syms.items() if s[0] == "$outside")
    sp, ns = struct.unpack_from("<II", b, 8)
    st = len(b) - (sp + 18 * ns)
    struct.pack_into("<II", b, sp + 18 * i, 0, st)
    b += x.encode("latin-1") + b"\0"
    struct.pack_into("<I", b, sp + 18 * ns, st + len(x) + 1)
    open(f, "wb").write(b)
    objs = [f if y == o else path[y] for y in pick]
    _, op, _ = check("needed", objs)
    _, _, _, un = link("needed", objs)
    say(x in {q[0] for q in op} and x in un, f"{x[:60]} needed from outside: open in check_link.py {x in {q[0] for q in op}}, unresolved in the linker {x in un}")
    os.remove(f)
    # equal copies marked `no duplicates`
    twice = None
    for x, _, os_ in tsv("duplicates.tsv"):
        os_ = [o for o in os_.split() if o in path]
        v = [{s[0] for s in obj(o).syms.values() if s[1] > 0 and s[3] == 2 and not obj(o).secs[s[1] - 1][9] & coffedit.COMDAT} for o in os_[:2]]
        if len(v) == 2 and not v[0] & v[1]:
            twice = x, os_[:2]
            break
    say(bool(twice), "a function with equal copies marked `no duplicates` in two objects")
    if twice:
        x, os_ = twice
        codes, _, im, _ = link("alike", [path[o] for o in os_])
        txt, _, _ = check("alike", [path[o] for o in os_])
        say(im is not None and "LNK2005" not in codes and "defined twice" not in txt, f"{x[:60]} in {' '.join(os_)}: linked")
        old = []
        for o in os_:
            old.append(f"{a.work}/{o}.obj")
            open(old[-1], "wb").write(coffedit.edit(open(path[o], "rb").read(), select={x: 1}))
        codes, _, _, _ = link("alike1", old)
        txt, _, _ = check("alike1", old)
        say(codes["LNK2005"] > 0 and f"defined twice (LNK2005): {x}" in txt, f"with the old mark: LNK2005 {codes['LNK2005']} from the linker, `defined twice` in check_link.py {'defined twice' in txt}")
        for f in old:
            os.remove(f)
    # a function of an import library that an object defines too
    first = lambda o: f"{opt['--objdir']}/{o}.obj"
    libs = open(os.path.dirname(os.path.abspath(a.cut)) + "/libs/imports.rsp").read().split()
    both = [(x, have[x][0]) for x in sorted(priv) if "import library" in "\t".join(priv[x]) and have[x]]
    say(bool(both), f"functions that an object and an import library define: {len(both)}")
    for x, o in both:
        user = next((u for u in sorted(path) if u != o and f"__imp_{x}\0".encode("latin-1") in open(path[u], "rb").read()), None)
        if not user:
            say(False, f"no object imports {x[:60]}")
            continue
        codes, _, im, _ = link("library", [path[o], path[user]], libs)
        txt, _, _ = check("library", [path[o], path[user]])
        say(im is not None and "LNK2005" not in codes and "defined twice" not in txt, f"{x[:60]} in {o}, imported by {user}: linked")
        codes, _, _, _ = link("library1", [first(o), path[user]], libs)
        txt, _, _ = check("library1", [first(o), path[user]])
        say(codes["LNK2005"] > 0 and f"defined twice (LNK2005): {x}" in txt, f"as cl made it: LNK2005 {codes['LNK2005']} from the linker, `defined twice` in check_link.py {f'defined twice (LNK2005): {x}' in txt}")
    # a use of a copy that was taken out must end at the home, also when a library has the name
    given = {q[0] for q in (l.split("\t") for l in open(opt["--libnames"], encoding="utf-8").read().splitlines()[1:]) if q[2] == "resolved"}
    offered = L.lib_index(opt["--libs"]) - given
    one = next((q for q in tsv("cut.tsv") if q[2] == "alias" and q[1] in offered), None)
    say(bool(one), "a copy taken out whose name a library has: " + (f"{one[1][:60]} in {one[0]}" if one else "none"))
    if one:
        o, x, _, to = one
        home = next(h for h in sorted(path) if to.encode("latin-1") in open(path[h], "rb").read() and any(s[0] == to and s[1] > 0 and s[3] == 2 for s in obj(h).syms.values()))
        f = f"{a.work}/{o}.obj"
        open(f, "wb").write(coffedit.cut(open(first(o), "rb").read(), {q[1] for q in tsv("cut.tsv") if q[0] == o and q[2] != "table"}))
        ends = {}
        for tag, p in (("binding", path[o]), ("binding1", f)):
            GC.G.update(objdir=opt["--objdir"], now={o: p}, cuts={o: {x: ("alias", to)}}, offered=offered, given=given, at={to: home}, alias={x: to}, shared={}, went={})
            ends[tag] = sorted({q[2] for q in GC.followed(o)[1]})
            _, at, im, _ = link(tag, [p, path[home]], libs)
            txt, _, _ = check(tag, [p, path[home]])
            ends[tag] += ["library" if any(n == x for (_, n) in at if at[(_, n)] and _ not in (o, home)) or (im and any(v[1] == x for v in im.iat.values())) else "home", f"\n   {x}" in txt]
        say(ends["binding"] == ["home", "home", False], f"its uses end at {to[:50]} in {home}: gen_cut.py {ends['binding'][:-2]}, linker {ends['binding'][-2]}")
        say(ends["binding1"] == ["library", "library", True], f"without the home's name: gen_cut.py {ends['binding1'][:-2]}, linker {ends['binding1'][-2]}, check_link.py reports it {ends['binding1'][-1]}")
        os.remove(f)
    # an object that orders an export
    out = sorted({q[0] for q in tsv("exports.tsv")})
    say(bool(out), f"objects that order an export: {len(out)}")
    for o in out:
        _, _, im0, _ = link("export0", [first(o)])
        _, _, im1, _ = link("export1", [path[o]])
        say(im0.dirs[0][1] > 0 and im1.dirs[0][1] == 0, f"{o}: export directory {im0.dirs[0][1]} bytes as cl made it, {im1.dirs[0][1]} after the cut")
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
