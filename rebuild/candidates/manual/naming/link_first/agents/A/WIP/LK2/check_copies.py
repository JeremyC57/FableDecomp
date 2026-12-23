#!/usr/bin/env python3
"""check_copies.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt of gen_reach.py> --alias <alias.rsp of
                   gen_data.py> --cut <folder of gen_cut.py> --link <folder of check_link.py on the finished objects> --libnames names.tsv [--loose <vendor .obj> ...]
                   --dropped dropped.tsv --out <folder> [--sites <list with the columns caller, call_site, name_bound, retail_address>] [--jobs N]
Does a copy of a function that differs from retail run in the build? Rows bring copies of other functions along (inline copies, stand-in bodies). This reads
the finished objects and follows every use, for the whole link. Four lists, names, addresses and sizes only:
  private.tsv   reached code that uses a function private to its object (gen_cut.py: the copies of a name without a home differ). `differs`: the copy lacks retail's
                bytes at the address the use holds, an error. `not read`: no use of it can be read, so nothing is proven either way (each one with its reason in not_read.tsv).
                used_from: code, exception code (funclets), exception data, table, data; a copy reached through another copy counts, too
  callers.tsv   every use of a function in proven code (of the original objects) that is not settled. It is settled if one of these holds: its name is the row at the use's own
                address, moved.tsv sends it to that row, or the name is an alias of it, and the home object of the row supplies the name; the copy that the linker
                takes (the object's own, or for a name without a home row the one of the object that defines it) has retail's bytes there; the use is itself in a copy that the linker leaves out; a library has that function under this name. `open`: nobody
                defines the name, the linker reports it. None of them: `fault`, an error.
                A funclet is placed by its object's own tables, never by a name; `not placed`: no table leads to it. The final binding of the same uses by check_link.py (wrong.tsv) is
                compared: a use that is settled here and wrong there is an error too
  tables.tsv    class tables that something reaches and that are not retail's: the first slot that differs, copy against retail
  startup.tsv   start-up functions of the objects that are none of retail's table: is the pointer cut, and does the function still lead to a private copy
  sites.tsv     (--sites) the verdict of list 2 for each place of the given list, settled ones too; `not read`: the place is in no proven code of the link
Exit 1 on an error."""
import argparse
import collections
import multiprocessing as mp
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_reach
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G
TAKEN = {}


def tsv(p):
    return [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]


def equal(ob, s, t):
    """has the function s (a symbol) of an object retail's bytes at t outside its relocations? A copy that runs on past retail's end differs"""
    d, m = ob.data(s[1])[s[2]:], set()
    if not d:
        return False
    for ra, _, rt in ob.relocs(s[1]):
        m.update(range(ra - s[2], ra - s[2] + L.REL_SIZE.get(rt, 4)))
    r = G["pe"].read(t, len(d))
    return len(r) == len(d) and all(i in m or d[i] == r[i] for i in range(len(d)))


def leads(ob):
    """{section: name of its function}"""
    out = {}
    for s in ob.syms.values():
        if s[1] > 0 and s[2] == 0 and s[4] and s[3] in (2, 3):
            out.setdefault(s[1], s[0])
    return out


def origin(ob, k):
    """what a section is that uses something: code, exception code (funclets), exception data, table, data"""
    s = ob.secs[k - 1]
    n = V.secname(ob, k)
    if s[9] & 0x20:
        return "exception code" if n.startswith(".text$x") else "code"
    return "exception data" if n.startswith((".xdata", ".sxdata")) else "table" if any(x[1] == k and x[0].startswith("??_7") for x in ob.syms.values()) else "data"


def private_uses(p):
    """[(object, private name, section of the copy, size of the copy, user, use address or 0, retail address or 0, equal, origin, why it cannot be read)] of a finished object, for reached sections.
    A copy that equals retail at the address of a use is a proven place itself: what it uses is read there"""
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    mine = {i: s for i, s in ob.syms.items() if s[1] > 0 and s[3] == 3 and s[4] and s[0] in G["private"]}
    live = G["seen"].get(o, ())
    if not mine or not live:
        return []
    ps, off_ = collections.defaultdict(set), set()       # section -> {(offset, end, retail address)}; sections whose place is known and whose bytes differ there
    for (sec, off), v in U.places(o, ob)[0].items():
        ps[sec] |= {(off, x[0], x[1]) for x in v if x[4] is None}
        off_ |= {sec for x in v if x[4] is not None}
    copies = {s[1] for s in mine.values()}
    lead, out, todo = leads(ob), {}, {k for k in live if 0 < k <= len(ob.secs) and not ob.secs[k - 1][0].startswith(b".debug")}
    while todo:
        k = todo.pop()
        for ra, si, rt in ob.relocs(k):
            if si not in mine or rt not in (6, 0x14):
                continue
            s, ts = mine[si], {(va + ra - off, U.target(G["pe"], ob.data(k), ra, rt, va + ra - off)) for off, end, va in ps[k] if off <= ra < end}
            for use, t in ts or {(0, None)}:
                good = bool(t) and equal(ob, s, t)
                out[(k, ra, use)] = (o, s[0], s[1], ob.secs[s[1] - 1][3] - s[2], lead.get(k, "section %d" % k), use, t or 0, good, origin(ob, k),
                                       "" if t else "the user has other bytes than retail at its address" if k in off_ else "the user is a private copy without a proven address" if k in copies else
                                       "the user is a copy of a function that has no row" if ob.secs[k - 1][9] & 0x20 else "nothing gives the address of the user (a table or exception data)")
                x = (s[2], len(ob.data(s[1])), t)
                if good and x not in ps[s[1]]:
                    ps[s[1]].add(x)
                    todo |= {s[1]} & set(live)
    return [v for (k, ra, use), v in sorted(out.items()) if use or not any(q[:2] == (k, ra) and q[2] for q in out)]


def means(n, t):
    """does the link name n stand for the function at t (`%08x`)?"""
    return L.own_row(n) == t or n in G["claims"].get(t, ()) or L.own_row(n) is None and t in G["self"] and L.blank(n) == L.blank(G["self"][t])


def right(n, t):
    """does the link give the function at t to a use of n: the name means it, and the object that supplies the name is the home of that row (or a library, or a vendor object
    whose function a landed row proves at t)?"""
    d = G["defined"].get(n)
    return n in G["claims"].get(t, ()) if d in G["loose"] else means(n, t) and (n in G["given"] if d is None else d == G["homeof"].get(t))


def taken(o, x, t, own=False):
    """the object whose copy of x the linker gives to a use in object o has retail's bytes at t: o itself for a private name, else the one that defines it. A name with a
    home row must come from the home or from o itself. own: x is a static of o"""
    d = o if own or x in G["private"] else G["defined"].get(x)
    if d is None or d != o and L.blank(x) in G["homes"] and d not in G["loose"]:
        return False
    if (d, x, t) not in TAKEN:
        ob = L.Obj(open(G["path"][d], "rb").read())
        TAKEN[(d, x, t)] = any(equal(ob, s, t) for s in ob.syms.values() if s[0] == x and s[1] > 0 and s[4])
    return TAKEN[(d, x, t)]


def callers(o):
    """(counts, [(object, place, kind, use, name, retail address, verdict, why)], [verdicts of the given sites]) of one original object"""
    ob, n, out = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read()), collections.Counter(), []
    G["seen_sites"] = []
    got, rel = U.places(o, ob)
    done = set()
    fin = {s[0] for s in L.Obj(open(G["path"][o], "rb").read()).syms.values() if s[1] > 0 and s[4]} if o in G["path"] else set()
    for (sec, off), ps in got.items():
        if not ob.secs[sec - 1][9] & 0x20:
            continue
        d = ob.data(sec)
        for end, va, kind, nm, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                s = ob.syms[si]
                if not off <= ra < end or rt not in (6, 0x14) or (sec, ra, va) in done or s[1] > 0 and not s[4] or s[3] not in (2, 3, 105):
                    continue
                t = U.target(G["pe"], d, ra, rt, va + ra - off)
                x = ob.weak.get(si, s[0])
                x = s[0] if x not in G["defined"] and x not in G["alias"] else x
                if t is None or G["pe"].region(t) != ".text":
                    continue
                done.add((sec, ra, va))
                r = "%08x" % t
                to = G["moved"].get((o, sec, ra))
                if to:
                    v = ("settled", "moved to the row") if right(to, r) else ("fault", f"moved to {to}, which is not the function there")
                elif s[1] > 0 and s[3] == 3 and x not in G["private"]:                      # a static: no other object can supply it
                    v = ("settled", "its own name") if means(x, r) and G["homeof"].get(r) == o else \
                        ("settled", "a static with retail's bytes") if taken(o, x, t, True) else ("settled", "in a copy that the linker leaves out") if kind != "row" and nm not in fin else ("fault", "the static of " + o)
                elif right(x, r):
                    v = "settled", "its own name"
                elif x in G["alias"] and x not in G["defined"] and right(G["alias"][x], r):
                    v = "settled", "alias of the row"
                elif taken(o, x, t):
                    v = "settled", "a copy with retail's bytes"
                elif not (x in G["private"] and s[1] > 0) and x not in G["defined"] and x not in G["given"] and G["alias"].get(x) not in G["defined"] and G["alias"].get(x) not in G["given"]:
                    v = "open", "nobody defines the name"
                elif x in G["given"] or s[1] == 0 and G["alias"].get(x) in G["given"]:
                    v = "fault", "a library function that is not the one there"
                elif kind == "copy" and (nm not in fin or nm not in G["private"] and G["defined"].get(nm) != o):
                    v = "settled", "in a copy that the linker leaves out"
                else:
                    v = "fault", "the definition in " + (o if x in G["private"] else G["defined"].get(x) or G["defined"].get(G["alias"].get(x), "?"))
                n[v if v[0] != "fault" else ("fault", "")] += 1
                if va + ra - off in G["sites"]:
                    G["seen_sites"].append((va + ra - off, o, kind, x, r) + v)
                if v[0] != "settled" or "leaves out" in v[1]:
                    out.append((o, nm, kind, "%08x" % (va + ra - off), x, r) + v)
    at = {x[1] for ps in got.values() for x in ps if x[4] is None}
    for r in sorted(G["covers"].get(o, ())):             # funclet rows have no name of their own: the tables of their object must place them
        if r not in G["self"]:
            n[("funclet row", "placed by its object" if int(r, 16) in at else "not placed")] += 1
            if int(r, 16) not in at:
                out.append((o, "", "funclet", r, "", "", "not placed", "no table of the object leads to this funclet row, so its uses are not in this list"))
    return n, out, G["seen_sites"]


def start(p):
    """[(object, function, retail address or 0, in retail's table)] of the start-up pointers of an object"""
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    if not any(V.secname(ob, k).startswith(".CRT$XC") for k in range(1, len(ob.secs) + 1)):
        return []
    return [(o, f, t or 0, t in G["table"]) for _, _, f, t in V.pointers(o, ob, U.places(o, ob)[0])]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "objs", "alias", "cut", "link", "libnames", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--sites")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    os.makedirs(a.out, exist_ok=True)
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    pe, ctx, errors = G["pe"], mp.get_context("fork"), 0
    paths = open(a.objs).read().split()
    g = gen_reach.graph(a, paths)
    seen, live = g.walk(), collections.defaultdict(set)
    for o, k in seen:
        live[o].add(k)
    G["seen"], G["private"], G["alias"] = live, {q[0] for q in tsv(f"{a.cut}/private.tsv")}, gen_reach.aliases(a.alias)
    G["claims"] = collections.defaultdict(set)
    for t, c in L.library_claims(a.root).items():
        G["claims"]["%08x" % t] |= {c["symbol"]} | ({"__alloca_probe", "__chkstk"} if c["symbol"] in ("__alloca_probe", "__chkstk") else set())
    G["homeof"] = {r: o for o, rs in G["covers"].items() for r in rs}
    G["loose"] = {os.path.basename(p)[:-4] for p in a.loose}
    G["path"], G["homes"] = {os.path.basename(p)[:-4]: p for p in paths + a.loose}, {L.blank(n) for n in G["self"].values()}
    G["defined"], G["given"] = {n: x[0] for n, x in g.first.items()}, gen_reach.library(a.libnames, a.dropped, a.loose)
    # an empty `goes_to` of a row's use: the same name, which gen_cut.py made external there
    G["moved"] = {(q[0], int(q[1]), int(q[2], 16)): q[3] or q[4] for q in tsv(f"{a.cut}/moved.tsv") if q[3] or q[6] == "row at the use's own address"}
    size = {q[0].lower(): q[2] for q in tsv(f"{a.root}/rebuild/oracles/auto-re-candidates.tsv")}
    # 1. private copies
    P = collections.defaultdict(list)
    own = [p for p in paths if os.path.basename(p) not in ("vft.obj", "data.obj")]
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(private_uses, own, chunksize=200):
            for x in r:
                P[x[:2]].append(x)
    out, n = [], collections.Counter()
    for (o, name), us in sorted(P.items()):
        read = [u for u in us if u[6]]
        v = "differs" if any(not u[7] for u in read) else "equal" if read else "not read"
        n[v] += 1
        if v != "equal":
            u = next((u for u in read if not u[7]), us[0])
            out.append((name, o, v, "%08x" % u[6] if u[6] else "", str(u[3]), size.get("%08x" % u[6], ""), str(len(us)), u[4], "%08x" % u[5] if u[5] else "", ", ".join(sorted({u[8] for u in us}))))
    with open(f"{a.out}/private.tsv", "w", encoding="utf-8") as f:
        f.write("name\tobject\tresult\tretail_address\tcopy_size\tretail_size\treached_uses\tused_by\tuse\tused_from\n")
        f.writelines("\t".join(x) + "\n" for x in out)
    errors += n["differs"]
    print(f"1. private copies that reached code uses {sum(n.values())} ({sum(map(len, P.values()))} uses): equal to retail {n['equal']}, differs {n['differs']}, not read {n['not read']}")
    kinds = collections.defaultdict(collections.Counter)
    for us in P.values():
        for u in us:
            kinds[u[8]]["equal to retail" if u[7] else "differs" if u[6] else "not read"] += 1
    dark = [(u, k) for k, us in sorted(P.items()) for u in us if not u[6]]
    with open(f"{a.out}/not_read.tsv", "w", encoding="utf-8") as f:
        f.write("name\tobject\tused_by\tused_from\twhy\n")
        f.writelines("\t".join((k[1], k[0], u[4], u[8], u[9])) + "\n" for u, k in dark)
    print(f"   uses that cannot be read {len(dark)}: " + (", ".join(f"{x} {y}" for x, y in collections.Counter(u[9] for u, _ in dark).most_common()) or "none"))
    print(f"   names {len({k[1] for k in P})} of {len(G['private'])} private names; uses from " + "; ".join(f"{k} {sum(c.values())} (" + ", ".join(f"{x} {y}" for x, y in c.most_common()) + ")" for k, c in sorted(kinds.items())))
    # 2. callers
    n, out = collections.Counter(), []
    asked = [l.split("\t") for l in open(a.sites, encoding="utf-8").read().splitlines()] if a.sites else [[]]
    col, sites = {x: i for i, x in enumerate(asked[0])}, collections.defaultdict(list)
    # `<address>` is a call or jump, its use one byte behind; `<address>(addr)` the use itself; several with spaces
    places_of = lambda q: [int(x, 16) + (not more) for x, more in re.findall(r"\b([0-9a-f]{8})(\(addr\))?", q[col["call_site"]])]
    G["sites"] = {x for q in asked[1:] for x in places_of(q)}
    drop = {q[0] for q in tsv(a.dropped) if q[4] == "left out"}
    objs = [o for o in L.link_set(L.read_rows(a.rows), a.objdir, G["self"])[0] if o not in drop]
    with ctx.Pool(a.jobs) as p:
        for c, r, w in p.imap(callers, objs, chunksize=200):
            n += c
            out += r
            for x in w:
                sites[x[0]].append(x[1:])
    wrong = {(q[0], q[2]): q for q in tsv(f"{a.link}/wrong.tsv") if q[3] in ("row", "other code", "private") and q[4] in ("other", "no_row")}
    mine, out = {(x[0], x[3]) for x in out}, [x for x in out if x[6] != "settled"]
    against = [q for k, q in sorted(wrong.items()) if k not in mine]
    with open(f"{a.out}/callers.tsv", "w", encoding="utf-8") as f:
        f.write("object\tplace\tkind\tuse\tname\tretail_address\tresult\twhy\tfinal_link\n")
        for x in sorted(out):
            f.write("\t".join(x + (wrong[(x[0], x[3])][6] if (x[0], x[3]) in wrong else "",)) + "\n")
        for q in against:
            f.write("\t".join((q[0], q[1], q[3], q[2], q[5], q[7], "against", "settled here, wrong in the finished link", q[6])) + "\n")
    faults = [x for x in out if x[6] == "fault"]
    errors += len(faults) + len(against)
    thin = {k[1]: n.pop(k) for k in list(n) if k[0] == "funclet row"}
    print("2. rows without a name of their own (funclets): " + (", ".join(f"{x} {y}" for x, y in thin.items()) or "none"))
    print(f"   uses of functions in proven code {sum(n.values())}: " + ", ".join(f"{x[1] or 'fault'} {k}" for x, k in n.most_common()) +
          f"; faults {len(faults)}, of them wrong in the finished link {sum((x[0], x[3]) in wrong for x in faults)}; settled here and wrong there {len(against)}")
    if a.sites:
        k, home = collections.Counter(), {r: o for o, rs in G["covers"].items() for r in rs}
        with open(f"{a.out}/sites.tsv", "w", encoding="utf-8") as f:
            f.write("caller\tcall_site\tname_bound\tretail_address\tclass\tresult\twhy\tobject\tfinal_link\n")
            for q in asked[1:]:
                each, c = [], q[col["class"]] if "class" in col else ""
                for y in places_of(q) or [0]:
                    xs = [x for x in sites.get(y, ()) if x[3] == q[col["retail_address"]]]
                    xs = [x for x in xs if x[0] == home.get(q[col["caller"]])] or xs
                    x = next((x for x in xs if x[4] != "settled"), xs[0] if xs else None)
                    w = wrong.get((x[0], "%08x" % y), [""] * 7)[6] if x else ""
                    each.append((("not read" if not x else x[4] if x[4] != "settled" or not w else "settled, but wrong in the finished link"), x, w))
                    k[(c, each[-1][0])] += 1
                _, x, w = min(each, key=lambda e: e[0] == "settled")          # the first place that is not settled stands for the line
                f.write("\t".join((q[col["caller"]], q[col["call_site"]], q[col["name_bound"]], q[col["retail_address"]], c, *((x[4], x[5], x[0]) if x else ("not read", "", "")), w)) + "\n")
        print(f"   given places {sum(k.values())} in {len(asked) - 1} lines: " + ", ".join(f"{x} {r} {m}".strip() for (x, r), m in sorted(k.items())))
    # 3. class tables
    T, k = [q for q in tsv(f"{a.link}/tables.tsv") if q[3] == "yes" and q[4] not in ("right", "written from the exe")], collections.Counter()
    where = {os.path.basename(p)[:-4]: p for p in paths}
    with open(f"{a.out}/tables.tsv", "w", encoding="utf-8") as f:
        f.write("table\tsupplied_by\tretail_address\tresult\tslots\tfirst_other_slot\tcopy\tretail\n")
        for q in T:
            ob = L.Obj(open(where[q[1]], "rb").read())
            s = next(s for s in ob.syms.values() if s[0] == q[0] and s[1] > 0)
            rel = {ra: ob.weak.get(si, ob.syms[si][0]) for ra, si, _ in ob.relocs(s[1])}
            m = 0
            while s[2] + 4 * m in rel:
                m += 1
            bad = ("", "", "")
            for i in range(m) if q[2] else ():
                w = "%08x" % (pe.u32(int(q[2], 16) + 4 * i) or 0)
                x = rel[s[2] + 4 * i]
                if not right(x if x in G["defined"] else G["alias"].get(x, x), w):
                    bad = str(i), x, w + (" " + G["self"][w] if w in G["self"] else "")
                    break
            k[q[4]] += 1
            f.write("\t".join((q[0], q[1], q[2], q[4], str(m)) + bad) + "\n")
    print("3. class tables that are reached and not retail's: " + (", ".join(f"{x} {y}" for x, y in k.most_common()) or "none"))
    # 4. start-up functions
    G["table"] = set(V.startup(pe))
    with ctx.Pool(a.jobs) as p:
        before = [x for r in p.imap(start, [f"{a.objdir}/{o}.obj" for o in objs], chunksize=200) for x in r if not x[3]]
        after = {x[:2] for r in p.imap(start, own, chunksize=200) for x in r if not x[3]}
    at = collections.defaultdict(set)
    for o in {x[0] for x in before}:
        for s in L.Obj(open(where[o], "rb").read()).syms.values() if o in where else ():
            if s[1] > 0 and s[4]:
                at[(o, s[0])].add((o, s[1]))
    left = 0
    with open(f"{a.out}/startup.tsv", "w", encoding="utf-8") as f:
        f.write("object\tfunction\tretail_address\tpointer\tfunction_reached\tprivate_copies_behind_it\n")
        for o, fn, t, _ in sorted(before):
            behind = g.walk(at[(o, fn)])
            names = sorted({us[0][1] for (o2, _), us in P.items() if (o2, us[0][2]) in behind})
            f.write("\t".join((o, fn, "%08x" % t if t else "not proven", "stays" if (o, fn) in after else "cut", "yes" if at[(o, fn)] & set(seen) else "no", " ".join(names))) + "\n")
            left += (o, fn) in after
    errors += left
    print(f"4. start-up functions that are none of retail's table {len(before)} in {len({x[0] for x in before})} objects; their pointer is still there {left}")
    print("CHECK " + ("FAILED" if errors else "OK"))
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
