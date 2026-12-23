#!/usr/bin/env python3
"""gen_reach.py --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt of the last step> --alias <its alias.rsp>
                --libnames names.tsv --dropped dropped.tsv [--loose <vendor .obj> ...] --out <folder> [--trap <object> | --list] [--jobs N]
Takes code out of the build copies that no landed row can reach, where it uses a name that nobody supplies. Build-only.

Rows bring scaffolding along: inline copies, helper classes, tables. After gen_cut.py has bound every readable use to the row at its own address,
much of it hangs in the air, and the linker still asks for the names it uses, even in copies it throws away. reach.py follows the relocations
from every landed row, every start-up pointer, the tables written from the exe, the data object and the vendor objects. A section outside that set
  - goes, if it is a COMDAT and uses a name that nobody supplies, or something that went (sections that share an association go together);
  - if it is not a COMDAT, the use goes to `__lk_unreached` instead (trapped.tsv; --trap names the object with that function).
A name with a use that is reached stays open; open.tsv gives the path from a landed row to it. Nothing reached is changed.

--list changes nothing: it only writes functions.tsv (object, function), every function that nothing reaches and that uses a name which nobody supplies.
gen_data.py runs between that list and the real run and leaves the uses in them out of its count of uses that cannot be read; the real run
then checks them again (--again <discounted.tsv of gen_data.py>): one that is reached in the finished link is an error.

Reached is what a landed row can run or read. The linker (/OPT:REF) also keeps every section that is no COMDAT, reached or not; the names that would be
open if those counted as reached too are printed (they are the trapped ones, or the run fails).

Writes obj/, objs.txt, unreached.tsv (object, section, function or table, why), trapped.tsv (object, function, offset, name), open.tsv
(name, reached uses, the shortest path: landed row first), closed.tsv (name whose uses nothing reaches: name, uses, `object:function` of each with
` cut` or ` trapped`), start.tsv (the start set in numbers)."""
import argparse
import collections
import multiprocessing as mp
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import lkcommon as L
import reach

G = {}
LABEL = {}
TRAP = "__lk_unreached"


def library(libnames, dropped, loose):
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    out = {q[0] for q in tsv(libnames) if q[2] == "resolved"} | L.loose_names(loose)
    for q in tsv(dropped):
        if q[4] == "left out":
            out |= {n for n in q[3].split() if "=" not in n}
    return out


def aliases(p):
    return dict(l.strip()[15:].split("=", 1) for l in open(p, encoding="utf-8") if l.startswith("/ALTERNATENAME:"))


def graph(a, paths):
    def pool(f, ps):
        with mp.get_context("fork").Pool(a.jobs) as p:
            yield from p.imap(f, ps, chunksize=200)
    slf = L.read_self(a.self)
    covers = L.link_set(L.read_rows(a.rows), a.objdir, slf)[1]
    return reach.Graph(pool, paths + a.loose, {"data"} | {os.path.basename(p)[:-4] for p in a.loose}, covers, slf, aliases(a.alias), library(a.libnames, a.dropped, a.loose))


def facts(o):
    """(object, {section: a COMDAT?}, {section: the section it is associated with}, {section: name})"""
    b = open(G["path"][o], "rb").read()
    ob = L.Obj(b)
    sp = struct.unpack_from("<I", b, 8)[0]
    up, name = {}, {}
    for i, s in ob.syms.items():
        if s[1] > 0 and s[3] == 3 and s[2] == 0 and b[sp + 18 * i + 17] and s[0] == reach.secname(ob, s[1]):
            num, sel = struct.unpack_from("<HB", b, sp + 18 * (i + 1) + 12)
            if sel == reach.ASSOC:
                up[s[1]] = num
        elif s[1] > 0 and s[3] in (2, 3) and s[0] != reach.secname(ob, s[1]):
            name.setdefault(s[1], s[0])
    return o, {k: bool(s[9] & coffedit.COMDAT) for k, s in enumerate(ob.secs, 1)}, up, name


def write(job):
    o, gone, trap = job
    b = open(G["path"][o], "rb").read()
    if trap:
        b = coffedit.edit(b, moves={x: TRAP for x in trap})
    if gone:
        b = coffedit.cut(b, (), sections=gone)
    open(f'{G["out"]}/obj/{o}.obj', "wb").write(b)
    return o, len(b)


def dead(g, n, alive):
    """no definition of the name is left"""
    for x in n if isinstance(n, tuple) else (n,):
        for y in (x, g.alias.get(x)):
            if y in g.first:
                if alive[y]:
                    return False
            elif y and y in g.library:
                return False
    return True


def label(g, x):
    """the name that leads a section"""
    o, k = x
    if o not in LABEL:
        if o in G["path"] and o != "vft":
            LABEL[o] = facts(o)[3]
        else:
            LABEL[o] = {v[1]: n for n, v in g.first.items() if v[0] == o}
    return LABEL[o].get(k, "section %d" % k)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("rows", "self", "objdir", "objs", "alias", "libnames", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--trap", help="object that defines " + TRAP)
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--again")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    paths = open(a.objs).read().split()
    G["path"], G["out"] = {os.path.basename(p)[:-4]: p for p in paths}, a.out
    g = graph(a, paths)
    seen = g.walk()
    text = lambda n: n if isinstance(n, str) else n[0]
    open_, start = collections.defaultdict(list), {}
    for x, v in g.edges.items():
        for n in v:
            if not isinstance(n, int) and g.bind(n) is None:
                open_[text(n)].append(x)
                if x not in seen:
                    start.setdefault(x, set()).add(text(n))
    os.makedirs(f"{a.out}/obj", exist_ok=True)

    def table(f, head, rows):
        open(f"{a.out}/{f}", "w", encoding="utf-8").write(head.replace(" ", "\t") + "\n" + "".join("\t".join(map(str, x)) + "\n" for x in rows))
    first = g.start()
    table("start.tsv", "what number", list(first.items()) + [("reached sections", len(seen)), ("sections with a relocation", len(g.edges))])
    print("start set: " + ", ".join(f"{k} {v}" for k, v in first.items()) + f"; reached sections {len(seen)}; rows whose symbol is not in their object {len(g.lost)}")
    if a.list:
        out = []
        for o in sorted({x[0] for x in start if x[0] in G["path"]}):
            ob = L.Obj(open(G["path"][o], "rb").read())
            out += sorted({(o, s[0]) for s in ob.syms.values() if (o, s[1]) in start and s[3] in (2, 3) and s[4]})
        table("functions.tsv", "object function", out)
        print(f"names that nobody supplies {len(open_)}; functions that nothing reaches and that use one {len(out)}")
        return 0
    wrong = reached_again(g, seen, a.again) if a.again else []
    wrong = [("taken for unreached before gen_data.py and reached now",) + x for x in wrong]
    # what goes: the sections with such a use, and every unreached section that needs one of them
    local, byname, down, names, F = (collections.defaultdict(set) for _ in range(5))
    for x, v in g.edges.items():
        if x not in seen:
            for n in v:
                if isinstance(n, int):
                    local[(x[0], n)].add(x)
                else:
                    for y in n if isinstance(n, tuple) else (n,):
                        byname[y].add(x)
                        byname[g.alias.get(y, y)].add(x)
    with mp.get_context("fork").Pool(a.jobs) as p:
        for o, com, up, name in p.imap(facts, sorted({x[0] for x in g.edges if x not in seen and x[0] in G["path"]} - {"data", "vft"}), chunksize=100):
            F[o] = com, up, name
            for k, u in up.items():
                down[(o, u)].add((o, k))
    alive = {n: len(v) for n, v in g.all.items()}
    for n, v in g.all.items():
        for x in v:
            names[x].add(n)
    gone, stay, todo = {}, {}, collections.deque((x, "uses " + " ".join(sorted(v))) for x, v in start.items())
    while todo:
        x, why = todo.popleft()
        if x in gone or x in seen or x[0] not in F:
            continue
        com, up, name = F[x[0]]
        if not com[x[1]]:
            stay.setdefault(x, why)
            continue
        gone[x] = why
        lead = name.get(x[1]) or name.get(up.get(x[1])) or "a section"
        if x[1] in up:
            todo.append(((x[0], up[x[1]]), "its funclet " + why))
        todo += [(y, "goes with " + lead) for y in down[x]]
        todo += [(y, "needs " + lead) for y in local[x]]
        for n in names[x]:
            alive[n] -= 1
            if not alive[n]:
                todo += [(y, "needs " + n) for y in byname[n] if any(not isinstance(m, int) and dead(g, m, alive) for m in g.edges[y])]
    # the linker keeps every section that is no COMDAT: with those as a start, only trapped uses may be open in addition
    kept = [x for x in g.edges if x not in seen and x[0] in F and not F[x[0]][0][x[1]]]
    more = g.walk(list(g.roots) + kept)
    late = sorted({text(n) for x, v in g.edges.items() if x in more and x not in seen for n in v if not isinstance(n, int) and g.bind(n) is None} -
                  {n for n, xs in open_.items() if any(x in seen for x in xs)})
    trap = collections.defaultdict(list)
    for x in stay:
        ob = L.Obj(open(G["path"][x[0]], "rb").read())
        for ra, si, rt in ob.relocs(x[1]):
            s = ob.syms[si]
            n = (ob.weak[si], s[0]) if si in ob.weak else s[0]
            if s[1] > 0 and s[3] == 3:
                if (x[0], s[1]) in gone:
                    trap[x[0]].append((x[1], ra, s[0]))
            elif dead(g, n, alive):
                trap[x[0]].append((x[1], ra, text(n)))
    wrong += [("the linker keeps a use that is not trapped", n) for n in late if n not in {x[2] for v in trap.values() for x in v}]
    if trap and not a.trap:
        sys.exit(f"{sum(map(len, trap.values()))} uses in sections that cannot be cut, --trap is needed: " + "; ".join(f"{o} {F[o][2].get(k)} {n}" for o, v in list(trap.items())[:40] for k, _, n in v[:3]))
    for f in os.listdir(f"{a.out}/obj"):
        os.remove(f"{a.out}/obj/{f}")
    by = collections.defaultdict(set)
    for o, k in gone:
        by[o].add(k)
    jobs = [(o, by.get(o, set()), [x[:2] for x in trap.get(o, ())]) for o in sorted(set(by) | set(trap))]
    with mp.get_context("fork").Pool(a.jobs) as p:
        size = sum(n for _, n in p.imap(write, jobs, chunksize=50))
    done = {j[0] for j in jobs}
    open(f"{a.out}/objs.txt", "w").writelines((f"{a.out}/obj/{o}.obj" if o in done else q) + "\n" for o, q in G["path"].items())
    if trap:
        open(f"{a.out}/objs.txt", "a").write(a.trap + "\n")
    table("unreached.tsv", "object section what why", sorted((o, k, F[o][2][k], w) for (o, k), w in gone.items() if k in F[o][2]))
    table("trapped.tsv", "object function offset name", sorted((o, F[o][2].get(k, ""), "%x" % ra, n) for o, v in trap.items() for k, ra, n in v))
    rows = []
    for n, xs in sorted(open_.items()):
        r = [x for x in xs if x in seen]
        if r:
            best = min((g.path(seen, x) for x in r), key=lambda p: (len(p), p))
            rows.append((n, len(r), " -> ".join(f"{x[0]}:{label(g, x)}" for x in reversed(best))))
    table("open.tsv", "name reached_uses path", rows)
    trapped = {(o, k) for o, v in trap.items() for k, _, _ in v}
    table("closed.tsv", "name uses functions", [(n, len(xs), ", ".join(sorted("%s:%s %s" % (x[0], label(g, x), "cut" if x in gone else "trapped" if x in trapped else "KEPT") for x in xs)))
                                                 for n, xs in sorted(open_.items()) if not any(x in seen for x in xs)])
    print(f"names that nobody supplies {len(open_)}: with a reached use {len(rows)}, only unreached uses {len(open_) - len(rows)}")
    print(f"sections that are no COMDAT, use something and are not reached {len(kept)}; names open in addition if they counted as reached {len(late)}: " + " ".join(late[:5]))
    for x in wrong[:20]:
        print("  ERROR:", *x)
    print(f"unreached sections taken out {len(gone)} in {len(by)} objects ({sum(w.startswith('uses') for w in gone.values())} use such a name, the others need one of them or belong to it); "
          f"uses trapped {sum(map(len, trap.values()))}; objects written {len(done)} ({size >> 10} KB)")
    return 1 if wrong else 0


def reached_again(g, seen, p):
    """the functions of discounted.tsv (name, object, function) that the finished link reaches"""
    out, syms = [], {}
    for n, o, f in (l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]):
        if o not in syms:
            syms[o] = {s[0]: s[1] for s in L.Obj(open(G["path"][o], "rb").read()).syms.values() if s[1] > 0} if o in G["path"] else {}
        if (o, syms[o].get(f)) in seen:
            out.append((n, o, f))
    return out


if __name__ == "__main__":
    sys.exit(main())
