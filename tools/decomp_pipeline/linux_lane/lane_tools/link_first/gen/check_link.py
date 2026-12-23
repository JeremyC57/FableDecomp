#!/usr/bin/env python3
"""check_link.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt> --alias <alias.rsp>
                --libnames names.tsv --libs imports.rsp [--lib <library> ...] [--loose <vendor .obj> ...] [--dropped dropped.tsv] [--map link.map] --out <folder> [--jobs N]
                [--vft vft_names.tsv] [--reach <folder of gen_reach.py>]
Plays the link of the objects in objs.txt (gen_cut.py) as link.exe 7.10 does it: the first definition of a name counts, an alias
is used for a name nobody defines, then the libraries. It reads the objects as they are on disk, not the lists of the generator. Then every call, pointer and table
slot at a place with a known retail address (uses.py) is followed to the function it ends at, and compared with the one retail has.
  right     the landed row (or library function) at retail's address, in the row's own object
  same      a function with retail's bytes that is no row's own (the row at that address has a name that cannot be used, or the object has a
            copy of its own)
  other     another landed row: a wrong use in the object, or a name that several rows share
  no_row    a function that is not a landed row (retail's bytes unknown)
  open      nobody defines the name
Uses of a function that is private to its object (storage class 3: the copies gen_cut.py makes private, and the rows' own static functions) are counted
apart. The vendor objects (--loose) are read as well: what they use, at the address of each of their landed stubs. A name that several rows claim must have no definition left (gen_cut.py names each by its address): the number is printed.
The address of a class table that verified code stores must be the table's own: the one it was written from (tables_written.tsv beside vft.obj),
or the one vft_census.py found for its name (--vft); `unknown` if neither has it. Each table that an object supplies to the link is read at that
address too, whether or not verified code of that object leads to it, and counted (tables.tsv: table, supplied by, address, reached, result):
  right     every slot ends at the row (or library function) of retail's slot, or at a function with its bytes
  wrong     a slot does not
  no address  nobody knows retail's address of the table: no verified code stores it
--reach checks what gen_reach.py took out, without its lists of what is reached: every landed row's function is still in its object; the
names nobody defines are the ones it left open, no other (a cut function that something still refers to would be a new one); and
nothing that the finished link reaches (reach.py, worked out again) uses `__lk_unreached`. Any of the three is an error.
A name that no object defines goes to a library that has it, even when it has an alias: if it is not one of the names that names.tsv lists, that is an error (a function of
the game with the name of a function of MSVCP71.dll).
An alias to a library's name works only if something else asks for that name (link.exe does not search the libraries for the default of a weak
name and gives no message): an object that uses it, or /INCLUDE in the alias file. Those that lack it are counted and are an error.
Writes open.tsv (names nobody defines, number of objects), double.tsv (names with several strong definitions: LNK2005) and
wrong.tsv (object, place, use, name, bound to, retail). --map: also compares with a map file of the real linker: the object that supplies each
name must be the one played here, and every name the map lacks is reported. Exit 1 when the map disagrees, a table store is wrong, a name with a
strong definition has another one (double.tsv, LNK2005; a variable only with --reach), an object and an import library define one name or --reach finds an error."""
import argparse
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import uses as U

G, SAME = U.G, {}


def scan(p):
    """(defined [(name, strong?, code or table?)], undefined names with a use, weak {name: default}, common, alias directives)"""
    b = open(p, "rb").read()
    ob = L.Obj(b)
    sp, ns = struct.unpack_from("<II", b, 8)
    sel, d, u, w, a = {}, [], set(), {}, []
    plain = {}
    st = sp + 18 * ns
    i = 0
    while i < ns:
        r, v, s, t, c, x = struct.unpack_from("<8sIhHBB", b, sp + 18 * i)
        nm = r.rstrip(b"\0").decode("latin-1")
        if r[:4] == b"\0\0\0\0":
            o = st + struct.unpack_from("<I", r, 4)[0]
            nm = b[o:b.index(b"\0", o)].decode("latin-1")
        plain[i] = (nm, v, s, c)
        if s > 0 and c == 3 and x and v == 0 and nm == ob.secs[s - 1][0].rstrip(b"\0").decode("latin-1"):
            sel[s] = b[sp + 18 * (i + 1) + 14]
        if c == 105 and x:
            w[nm] = struct.unpack_from("<I", b, sp + 18 * (i + 1))[0]
        i += 1 + x
    w = {k: plain[v][0] for k, v in w.items()}
    for nm, v, s, c in plain.values():
        if c == 2 and s > 0:
            f = ob.secs[s - 1][9]
            d.append((nm, not f & 0x1000 or sel.get(s, 1) == 1, bool(f & 0x20) or nm.startswith("??_7")))
        elif c == 2 and s == 0:
            (u.add(nm) if v == 0 else d.append((nm, False, False)))
    for k, s in enumerate(ob.secs, 1):
        if s[0].startswith(b".drectve"):
            a += re.findall(r"/alternatename:(\S+?)=(\S+)", ob.data(k).decode("latin-1"), re.I)
    return d, u - {x[0] for x in d}, w, a


def bind(n, weak=None):
    """(object that supplies the name or None, final name)"""
    for x in (n, (weak or {}).get(n), G["al"].get(n)):
        if x and x in G["first"]:
            return G["first"][x], x
        if x and (x in G["libs"] or x in G["vendor"]):
            return "library", x
        if x == n and x in G["offered"]:                 # before any alias
            return "library", x
    x = (weak or {}).get(n)
    if x and G["al"].get(x) in G["first"]:
        return G["first"][G["al"][x]], G["al"][x]
    return None, n


def same(o, n, t):
    """the function n of object o has retail's bytes at t outside its relocations"""
    if (o, n, t) not in SAME:
        ob = L.Obj(open(G["path"][o], "rb").read())
        s = next(s for s in ob.syms.values() if s[0] == n and s[1] > 0)
        d, m = ob.data(s[1])[s[2]:], set()
        for ra, _, rt in ob.relocs(s[1]):
            m.update(range(ra - s[2], ra - s[2] + L.REL_SIZE.get(rt, 4)))
        r = G["pe"].read(int(t, 16), len(d))
        SAME[(o, n, t)] = len(r) == len(d) and all(i in m or d[i] == r[i] for i in range(len(d)))
    return SAME[(o, n, t)]


def follow(p):
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    pe = G["pe"]
    if o == "vft":                                       # the tables written from the exe: their addresses are in the list beside the object
        at = {q[0]: (int(q[1], 16), int(q[2])) for q in (l.split("\t") for l in open(os.path.dirname(p) + "/tables_written.tsv").read().splitlines()[1:])}
        got = {(s[1], s[2]): [(s[2] + 4 * at[s[0]][1], at[s[0]][0], "written", s[0], None)] for s in ob.syms.values() if s[1] > 0}
        rel = {1: ob.relocs(1)}
        assert sum(m for _, m in at.values()) == len(rel[1]) and len(at) == len(got)
    elif p in G["loose"]:                                # a vendor object: each landed stub of it says where its function is
        at = {n: int(t, 16) for t, n in G["claims"].items()}
        ext = [s for s in ob.syms.values() if s[1] > 0 and s[4]]
        got = {(s[1], s[2]): [(min([x[2] for x in ext if x[1] == s[1] and x[2] > s[2]] + [len(ob.data(s[1]))]), at[s[0]], "vendor", s[0], None)]
               for s in ext if s[3] == 2 and s[0] in at}
        rel = {k: ob.relocs(k) for k in range(1, len(ob.secs) + 1)}
    else:
        got, rel = U.places(o, ob)
    weak = G["weak"].get(o, {})
    own = {(s[0], s[1]) for s in ob.syms.values() if s[3] == 3 and s[4] and s[1] > 0}
    c, bad = collections.Counter(), []
    for s in list(ob.syms.values()) if o != "vft" else ():         # the tables that this object supplies
        if s[1] > 0 and s[3] == 2 and s[0].startswith("??_7") and G["first"].get(s[0]) == o and s[0] in G["tables"] and \
                not any(x[4] is None and x[1] == G["tables"][s[0]] for x in got.get((s[1], s[2]), ())):
            m = s[2]
            fields = {x[0] for x in ob.relocs(s[1])}
            while m in fields:
                m += 4
            got[(s[1], s[2])] = [x for x in got.get((s[1], s[2]), ()) if x[4] is not None] + [(m, G["tables"][s[0]], "table", s[0], None)]
            rel.setdefault(s[1], ob.relocs(s[1]))
    for (sec, off), ps in got.items():
        code, data = ob.secs[sec - 1][9] & 0x20, ob.data(sec)
        for end, va, kind, nm, dif in ps:
            tab = nm.startswith("??_7")
            if dif is not None or not (code or tab):
                continue
            what = "tables written" if kind == "written" else "vendor objects" if kind == "vendor" else "table" if tab else "row" if kind == "row" else "other code"
            for ra, si, rt in rel[sec]:
                if not off <= ra < end or rt not in (6, 0x14):
                    continue
                s = ob.syms[si]
                t = U.target(pe, data, ra, rt, va + ra - off)
                if code and s[3] in (2, 105) and t is not None and pe.region(t) in (".rdata", ".data"):
                    d, x = bind(ob.weak.get(si, s[0]), weak)
                    if x.startswith(("??_7", "__lkvft_")):
                        w = G["tables"].get(x)
                        r = "open" if d is None else "unknown" if w is None else "right" if w == t else "other"
                        c[("stores in row" if what == "row" else "stores in other code", r)] += 1
                        if r != "right":
                            bad.append((o, nm, "%08x" % (va + ra - off), "table store", r, s[0], f"{x} in {d}", "%08x" % t))
                    continue
                # a weak name with a private default stays open: link.exe does not take a private function for it (tested)
                private = s[3] == 3 and (s[0], s[1]) in own
                if s[3] not in (2, 105) and not private or t is None or pe.region(t) != ".text":
                    continue
                t = "%08x" % t
                d, x = (o, s[0]) if private else bind(ob.weak.get(si, s[0]), weak)
                if d is None:
                    r = "open"
                elif d == "library" and x in G["same"].get(t, ()) or d == G["homeof"].get(t, "") and L.blank(x) == L.blank(G["self"].get(t, "")):
                    r = "right"
                elif d == o and x == s[0] and L.blank(x) in G["addrs"] and same(d, x, t):
                    r = "same"
                elif L.own_row(x):
                    r = "right" if L.own_row(x) == t and d == G["homeof"].get(t) and same(d, x, t) else "other"
                elif d == "library" or L.blank(x) in G["addrs"] and not private:
                    r = "other"
                elif same(d, x, t):
                    r = "same"
                else:
                    r = "no_row"
                c[("private" if private and x == s[0] else what, r)] += 1
                if r not in ("right", "same"):
                    bad.append((o, nm, "%08x" % (va + ra - off), what, r, s[0], f"{x} in {d}", t))
    return c, bad


def rows_there(p):
    """(object, landed rows whose own function is in this object no more)"""
    o = os.path.basename(p)[:-4]
    rs = [r for r in G["covers"].get(o, ()) if r in G["self"]]
    if not rs:
        return o, []
    ob = L.Obj(open(p, "rb").read())
    has = {L.own_row(s[0]) or L.blank(s[0]) for s in ob.syms.values() if s[1] > 0 and s[4]}
    return o, [r for r in rs if r not in has and L.blank(G["self"][r]) not in has]


def reached(a, paths, op, ctx):
    """the three questions of --reach; returns the number of errors and the names that the finished link reaches"""
    import gen_reach
    with ctx.Pool(a.jobs) as p:
        lost = [(o, r) for o, rs in p.imap(rows_there, paths, chunksize=200) for r in rs]
    left = {l.split("\t")[0] for l in open(f"{a.reach}/open.tsv", encoding="utf-8").read().splitlines()[1:]}
    g = gen_reach.graph(a, paths)
    seen = g.walk()
    trap = [x for x, v in g.edges.items() if x in seen and gen_reach.TRAP in v]
    new = sorted(op - left)
    print(f"  after gen_reach.py: rows without their function {len(lost)}, names nobody defines {len(op)}, of them not on its open list {len(new)}, "
          f"reached uses of {gen_reach.TRAP} {len(trap)}")
    print("  start set: " + ", ".join(f"{k} {v}" for k, v in g.start().items()) + f"; reached sections {len(seen)}")
    for x in lost[:5] + new[:5] + trap[:5]:
        print("    error:", x)
    return len(lost) + len(new) + len(trap), {n for n, x in g.first.items() if x in seen}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "objs", "alias", "libnames", "libs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--lib", action="append", default=[])
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--map")
    ap.add_argument("--dropped")
    ap.add_argument("--vft")
    ap.add_argument("--reach")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    paths, ctx = open(a.objs).read().split(), mp.get_context("fork")
    G["loose"] = a.loose
    G["path"] = {os.path.basename(p)[:-4]: p for p in paths + a.loose}
    G["tables"] = {q[0]: int(q[1], 16) for q in (l.split("\t") for l in open(a.vft, encoding="utf-8").read().splitlines()[1:]) if q[1] and " " not in q[1]} if a.vft else {}
    for p in paths:
        if os.path.basename(p) == "vft.obj":
            G["tables"].update((q[0], int(q[1], 16)) for q in (l.split("\t") for l in open(os.path.dirname(p) + "/tables_written.tsv").read().splitlines()[1:]))
    G["claims"] = {"%08x" % t: c["symbol"] for t, c in L.library_claims(a.root).items()}
    G["homeof"] = {r: o for o, rs in G["covers"].items() for r in rs}
    G["libs"] = {q[0] for q in (l.split("\t") for l in open(a.libnames, encoding="utf-8").read().splitlines()[1:]) if q[2] == "resolved"}
    G["vendor"], G["offered"] = L.loose_names(a.loose), set()
    if a.dropped:                                        # names whose objects were left out because a library member supplies them
        for q in (l.split("\t") for l in open(a.dropped, encoding="utf-8").read().splitlines()[1:]):
            if q[4] == "left out":
                G["libs"] |= {n for n in q[3].split() if "=" not in n}
    G["offered"] = L.lib_index(a.libs, a.lib) - G["libs"]
    G["same"] = collections.defaultdict(set)             # library names that mean one address (__alloca_probe and __chkstk)
    many = [n for n, k in collections.Counter(G["claims"].values()).items() if k > 1 and n in G["vendor"]]
    for t, n in G["claims"].items():
        G["same"][t] |= {n} | ({"__alloca_probe", "__chkstk"} if n in ("__alloca_probe", "__chkstk") else set())
    G["al"] = dict(l.strip()[15:].split("=", 1) for l in open(a.alias, encoding="utf-8") if l.startswith("/ALTERNATENAME:"))
    asked = {l.strip()[9:] for l in open(a.alias, encoding="utf-8") if l.startswith("/INCLUDE:")}
    G["first"], G["weak"], strong, need = {}, {}, collections.defaultdict(list), collections.defaultdict(set)
    count, isfunc = collections.Counter(), set()
    several, where_ = {n for n, v in G["addrs"].items() if len(v) > 1}, []
    with ctx.Pool(a.jobs) as p:
        for path, (d, u, w, al) in zip(paths, p.imap(scan, paths, chunksize=200)):
            o = os.path.basename(path)[:-4]
            for nm, st, f in d:
                G["first"].setdefault(nm, o)
                count[nm] += 1
                if f and L.blank(nm) in several:
                    where_.append((nm, o))
                if st:
                    strong[nm].append(o)
                if f:
                    isfunc.add(nm)
            for nm in u:
                need[nm].add(o)
            if w:
                G["weak"][o] = w
            for x, y in al:
                G["al"].setdefault(x, y)
    twice = sorted(G["vendor"] & {n for n in G["first"] if n in isfunc})
    for path in a.loose:
        o = os.path.basename(path)[:-4]
        d, u, w, al = scan(path)
        for nm in u - G["vendor"]:
            need[nm].add(o)
        G["weak"][o] = w
    os.makedirs(a.out, exist_ok=True)
    weakof = collections.defaultdict(dict)
    for o, w in G["weak"].items():
        for n, t in w.items():
            weakof[n][o] = t
    silent = sorted({y for x, y in G["al"].items() if x in need and x not in G["first"] and x not in G["libs"] | G["vendor"] and
                     y not in G["first"] and y in G["libs"] and y not in need and y not in asked})
    foreign = sorted(n for n in need if n not in G["first"] and n not in G["vendor"] and n in G["offered"])
    op = sorted((n, len(os_)) for n, os_ in need.items() if bind(n)[0] is None or n in foreign and n not in G["al"])      # gen_data.py defines those from retail
    with open(f"{a.out}/open.tsv", "w", encoding="utf-8") as f:
        f.write("name\tobjects\n")
        f.writelines(f"{n}\t{k}\n" for n, k in op)
    claim = collections.defaultdict(set)                 # external name -> rows whose original object defines it as their self name
    for n in several:
        for r in G["addrs"][n]:
            f = f"{a.objdir}/{G['homeof'].get(r)}.obj"
            for s in L.Obj(open(f, "rb").read()).syms.values() if os.path.exists(f) else ():
                if s[1] > 0 and s[3] == 2 and L.blank(s[0]) == n:
                    claim[s[0]].add(r)
    shared = {n for n, v in claim.items() if len(v) > 1}
    left = sorted({n for n, _ in where_} & shared)
    double = {n: v for n, v in strong.items() if count[n] > 1}
    with open(f"{a.out}/double.tsv", "w", encoding="utf-8") as f:
        f.write("name\tdefinitions\tstrong_in\n")
        f.writelines(f"{n}\t{count[n]}\t{' '.join(v[:8])}\n" for n, v in sorted(double.items()))
    print(f"objects {len(paths)}, names defined {len(G['first'])}, functions and tables defined more than once {sum(count[n] > 1 for n in isfunc)}, "
          f"names with a strong definition and another one {len(double)}, open names {len(op)}, names of several rows {len(shared)}, that still have a definition {len(left)}, that some other name supplies {sum(bind(n)[0] is not None for n in shared & set(need))}")
    print(f"library names that only an alias asks for {len(silent)}" + "".join("\n   " + n for n in silent[:8]))
    if a.loose:
        print(f"vendor objects {len(a.loose)}: functions and constants {len(G['vendor'])}, functions that an object of the link defines too {len(twice)}, with more than one landed address {len(many)}" + "".join("\n   " + n for n in twice[:5]))
    print(f"names that a library would supply unasked {len(foreign)}" + "".join(f"\n   {n} for {' '.join(sorted(need[n])[:4])}" for n in foreign[:8]))
    for n in left[:5]:
        print("   still defined:", n)
    c = collections.Counter()
    with ctx.Pool(a.jobs) as p, open(f"{a.out}/wrong.tsv", "w", encoding="utf-8") as f:
        f.write("object\tplace\tuse\tkind\tresult\tname\tbound_to\tretail\n")
        for r, bad in p.imap(follow, paths + a.loose, chunksize=200):
            c += r
            f.writelines("\t".join(x) + "\n" for x in bad)
    for w in ("row", "table", "tables written", "vendor objects", "other code", "private"):
        print(("  uses of private functions: " if w == "private" else f"  uses in {w}: ") + ", ".join(f"{r} {c[(w, r)]}" for r in ("right", "same", "other", "no_row", "open")))
    for x in G["libs"]:                                  # the record of an import library defines X as well as __imp_X
        if x.startswith("__imp_") and x[6:] in G["first"] and x[6:] in isfunc:
            double.setdefault(x[6:], [G["first"][x[6:]], "an import library"])
    twin = [n for n in sorted(double) if n in isfunc or a.reach]             # gen_vars.py takes the variables out after the first run
    for n in twin[:5]:
        print(f"  defined twice (LNK2005): {n} in {' '.join(double[n][:4])}")
    wrong = len(silent) + len([n for n in foreign if a.reach or n in G["al"]]) + len(twin)       # gen_data.py defines the others
    if a.vft:
        for w in ("row", "other code"):
            print(f"  addresses of tables in {w}: " + ", ".join(f"{r} {c[('stores in ' + w, r)]}" for r in ("right", "other", "unknown", "open")))
            wrong += c[("stores in " + w, "other")]
    seen = None
    if a.reach:
        n, seen = reached(a, paths, {n for n, _ in op}, ctx)
        wrong += n
    if a.vft:                                            # the tables of the link
        no = {(q[0], q[1]) for q in (l.split("\t") for l in open(f"{a.out}/wrong.tsv", encoding="utf-8").read().splitlines()[1:]) if q[3] in ("table", "tables written") and q[4] != "open"}
        T, k = [], collections.Counter()
        for n, o in sorted(G["first"].items()):
            if n.startswith(("??_7", "__lkvft_")):
                res = "written from the exe" if o == "vft" and ("vft", n) not in no else "wrong" if (o, n) in no else "right" if n in G["tables"] else "no address"
                live = "" if seen is None else "yes" if n in seen else "no"
                T.append((n, o, "%08x" % G["tables"][n] if n in G["tables"] else "", live, res))
                k[(res, live)] += 1
        open(f"{a.out}/tables.tsv", "w", encoding="utf-8").writelines("\t".join(x) + "\n" for x in [("table", "supplied_by", "retail_address", "reached", "result")] + T)
        print(f"  tables of the link {len(T)}: " + ", ".join(f"{x}{' (reached)' if y == 'yes' else ' (nothing reaches it)' if y else ''} {v}" for (x, y), v in sorted(k.items())))
    if not a.map:
        return 1 if wrong else 0
    rx = re.compile(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +[0-9a-f]{8} (?:f| ) (?:i| ) (\S+)$")
    seen, bad_, wrong = {}, wrong, []
    for l in open(a.map, encoding="latin-1"):
        m = rx.match(l.rstrip())
        if m:
            seen.setdefault(m.group(1), m.group(2))
    n = 0
    for nm in isfunc:
        if nm not in seen:
            wrong.append((nm, G["first"][nm], "not in the map"))
        else:
            n += 1
            if seen[nm].lower() != G["first"][nm] + ".obj":
                wrong.append((nm, G["first"][nm], seen[nm]))
    print(f"map: functions and tables compared {n}, disagreements {len(wrong)}")
    for x in wrong[:10]:
        print("  ", *x)
    return 1 if wrong or bad_ else 0


if __name__ == "__main__":
    sys.exit(main())
