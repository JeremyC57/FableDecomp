#!/usr/bin/env python3
"""link_counts.py <LP folder> <OUT folder> <source root>     (needs FABLE_EXE and the outputs of the steps in README.md)
Counts for the report, nothing is written:
  1 functions with several differing copies: is the home row's object among the definers, is it the first
  2 per state of a virtual table: can every retail slot be named by one landed external function; does retail hold a type locator
  3 tables that are longer in the object than in retail: what retail holds after its last slot
  4 names still open: do they go away when wrong tables and foreign copies are cut
  5 compiler-made code that objects define at a retail address without a landed row"""
import collections
import multiprocessing as mp
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import rtti
import uses as U

LP, O, ROOT = sys.argv[1:4]
tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]


def code_places(o):
    ob = L.Obj(open(f"{LP}/obj/{o}.obj", "rb").read())
    got, _ = U.places(o, ob)
    ext = {(s[1], s[2]): s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2}
    return [(ext.get((s, off), p[3]), "%08x" % p[1]) for (s, off), ps in got.items() for p in ps if ob.secs[s - 1][9] & 0x20], \
        sum(s[0].startswith("??_R4") for s in ob.syms.values())


def main():
    rows = L.read_rows(f"{LP}/rows.tsv")
    drop = set(open(f"{O}/dropped/dropped.txt").read().split())
    every, cov = L.link_set(rows, f"{LP}/obj")
    objs = set(every) - drop
    slf, addr = L.read_self(f"{LP}/self.tsv"), collections.defaultdict(set)
    for a, s in slf.items():
        addr[L.blank(s)].add(a)
    home = {r: o for o, rs in cov.items() for r in rs}
    names = {q[0]: q for q in tsv(f"{O}/alias/names_alias.tsv") if q[1] != "defined"}
    state = {q[0]: q for q in tsv(f"{O}/vft/vft_names.tsv")}
    copies = tsv(f"{O}/vft/vft_copies.tsv")
    D, own = collections.defaultdict(list), collections.defaultdict(set)
    for l in open(f"{LP}/coff.tsv", encoding="latin-1"):
        q = l.rstrip("\n").split("\t")
        if q[0] in objs and q[1] == "D":
            D[q[2]].append((q[0], int(q[4]), q[5], q[6]))
        elif q[0] in objs and q[1] == "R" and q[2] in names:
            own[q[2]].add((q[0], q[4]))
    for kind in ("strong", "pick-any"):
        dif = [(s, v) for s, v in D.items() if len(v) > 1 and len(addr.get(s, ())) == 1 and len({x[2:] for x in v}) > 1
               and any(x[1] in (0, 1) for x in v) == (kind == "strong")]
        h = [(home.get(next(iter(addr[s]))), sorted(x[0] for x in v)) for s, v in dif]
        print(f"1 {kind}: names with differing copies {len(dif)}, home object defines it {sum(o in v for o, v in h)}, and is first {sum(o == v[0] for o, v in h)}")
    objects = U.setup(f"{LP}/obj", f"{LP}/rows.tsv", f"{LP}/self.tsv", os.environ["FABLE_EXE"], None)
    pe = U.G["pe"]
    loc = rtti.tables(pe)[1]
    slots = {q[0]: int(q[4] or 0) for q in copies}
    c, starts = collections.defaultdict(collections.Counter), set(loc)
    for n, q in state.items():
        if len(q[1].split()) != 1:
            continue
        t, bad = int(q[1], 16), set()
        starts.add(t)
        for k in range(slots[n]):
            a = "%08x" % pe.u32(t + 4 * k)
            if a not in rows:
                bad.add("no row")
            elif rows[a][0] == "library":
                bad.add("library function" if a != "00bfea08" else "")
            elif len(addr[L.blank(slf[a])]) > 1:
                bad.add("name of several rows")
            elif home.get(a) not in {x[0] for x in D.get(slf[a], ())}:
                bad.add("not external")
        c[q[7]]["+".join(sorted(bad - {""})) or "every slot nameable"] += 1
        c[q[7]]["with a locator in retail"] += t in loc
    for k, v in c.items():
        print("2", k, dict(v))
    e = collections.Counter()
    for q in copies:
        if q[2] and " " not in q[2] and int(q[3]) > int(q[4]):
            end = int(q[2], 16) + 4 * int(q[4])
            e["next table" if end in starts or end + 4 in starts else "code" if pe.region(pe.u32(end) or 0) == ".text" else "no code address"] += 1
    print("3 longer than retail; retail holds after its last slot:", dict(e))

    def cut(o, f):
        if f.startswith("??_7"):
            return f in state and state[f][7] not in ("no retail address", "several addresses")
        a = addr.get(L.blank(f), ())
        return len(a) == 1 and home.get(next(iter(a)), o) != o
    c = collections.Counter()
    for s, q in names.items():
        if q[2] not in ("alias", "library"):
            c[q[2] + (", no user left" if not own[s] else ", goes with the cut" if all(cut(*x) for x in own[s]) else ", stays")] += 1
    print("4", dict(sorted(c.items())))
    kind = lambda n: "ehhandler" if n.startswith("__ehhandler") else "funclet" if n.startswith("$L") else (re.match(r"\?\?_[A-Z0-9]|_\$E", n) or ["function"])[0]
    no, r4 = collections.defaultdict(set), 0
    with mp.get_context("fork").Pool(2) as p:
        for r, k in p.imap(code_places, [o for o in objects if o not in drop], chunksize=200):
            r4 += k
            for n, a in r:
                if a not in rows:
                    no[kind(n)].add(a)
    print("5", {k: len(v) for k, v in no.items()}, "locators in objects", r4)


if __name__ == "__main__":
    main()
