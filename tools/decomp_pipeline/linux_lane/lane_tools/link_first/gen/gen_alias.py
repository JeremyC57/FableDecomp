#!/usr/bin/env python3
"""gen_alias.py --exe Fable.exe --root <source root> --uses uses.tsv --unresolved unresolved.tsv --coff coff.tsv --rows rows.tsv
                --self self.tsv --objdir <objects> --libnames <check>/names.tsv [--dropped dropped.txt] --out <dir>
                [--loose <vendor object> ...] [--defined] [--compare <alias.rsp> ...]
Build-only: `/ALTERNATENAME:<name>=<self symbol of the landed row at the retail address>` for the unresolved names.

The address comes from retail alone: what the bytes at every use hold (uses.py). A name is resolved when all readable uses give one
address, a landed row with an object (or a library function) is there, and that row's self symbol belongs to this address only and
is an external name of the row's own object. Everything else goes to the list with its reason; nothing is defined here.
names_alias.tsv: symbol, class, result, address, to, readable uses, uses that differ, uses without address, reason. Results:
  alias          resolved
  library        resolved by an import or runtime library (names.tsv)
  data           the address is outside the code: for the data generator
  no_row         the retail address holds code without a landed row (hard stop: needs a body, not a name)
  contradiction  readable uses give several addresses
  shifted        used only in table slots, and no such table is good evidence (below)
  differs_only   used only in copies whose bytes differ from the landed row they repeat: goes away with those copies
  no_address     used only in code whose retail address is unknown
  one_fact       (class `defined` only) one readable address, but a use that cannot be read stays in the link and no second fact agrees
  target         one address, but the row there cannot be named (reason)
A table slot says only "retail's word at the same index", which is wrong when the object's table is shifted. So a name that no code
uses is resolved only by a table with retail's number of slots, in which every other slot whose name has a known address (a landed
row, an alias read in code, a library function, a function of this object with retail's bytes) holds that address, with at least
one such slot unless the table has a single slot. slots.tsv: every name that only tables use, with the state of its best table.
--defined (with a uses.tsv made with '+<names>'): also the external functions that objects define but that are not the self name of a landed
row (class `defined`): an inline copy or a stand-in for a row that carries another name. gen_cut.py removes the copies of those that
get an alias. Such a name has a body of its own, so the alias needs more than readable uses when others cannot be read: either none of
the unreadable uses stays in the link (they sit in copies that gen_cut.py removes; uses in tables count as staying), or a second fact
agrees: a copy with retail's bytes at the target (5 or more bytes that are no relocation), or readable uses in two or more objects
(outside the copies that go: two copies of one function are one fact).
defined.tsv: these names with both counts and the facts.
--compare counts the names an older alias table sends elsewhere."""
import argparse
import collections
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import rtti
import uses as U


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "uses", "unresolved", "coff", "rows", "self", "objdir", "libnames", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--dropped")
    ap.add_argument("--loose", action="append", default=[], help="vendor objects of the link: they supply names like a library")
    ap.add_argument("--defined", action="store_true")
    ap.add_argument("--compare", action="append", default=[])
    a = ap.parse_args()
    pe = L.PE(a.exe)
    cls = dict(l.split("\t")[1::-1] for l in open(a.unresolved, encoding="utf-8").read().splitlines()[1:])
    rows = L.read_rows(a.rows)
    objs, covers = L.link_set(rows, a.objdir, L.read_self(a.self))
    dropped = set(open(a.dropped).read().split()) if a.dropped else set()
    home = {r: o for o, rs in covers.items() for r in rs}
    slf = L.read_self(a.self)
    addr = collections.defaultdict(set)
    for r, s in slf.items():
        addr[L.blank(s)].add(r)
    libres = {}
    for l in open(a.libnames, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        libres[q[0]] = q[2]
    claims = L.library_claims(a.root)
    loose = L.loose_names(a.loose)
    libres.update({c["symbol"]: "resolved" for c in claims.values() if c["symbol"] in loose})
    where = collections.defaultdict(list)
    T, unread = collections.defaultdict(lambda: collections.defaultdict(list)), collections.defaultdict(collections.Counter)
    for l in open(a.uses, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if q[1] in dropped:
            continue
        if q[3] == "none" or q[6].startswith("?"):
            where[q[0]].append((q[1], q[8], int(q[7]) if q[3] == "none" else 1))
        if q[3] == "none":
            unread[q[0]]["none"] += int(q[7])
        elif q[6].startswith("?"):
            unread[q[0]]["differs"] += 1
        else:
            T[q[0]][q[6]].append(q)
    selfs = {}                                           # exact name of a row in its object -> objects that keep it
    targets = {next(iter(u)) for u in T.values() if len(u) == 1}
    addr_rows = {r for t in targets if t in slf for r in addr[L.blank(slf[t])]}
    need = {home[t] for t in targets | addr_rows if t in home}
    ext, defined = collections.defaultdict(dict), set()      # object -> {blanked name: name}
    for l in open(a.coff, encoding="utf-8", errors="replace"):
        q = l.split("\t", 3)
        if q[1] == "D" and q[0] not in dropped:
            defined.add(q[2])
            if a.defined and q[3].startswith(".text") and q[2] not in libres and L.blank(q[2]) not in addr:
                cls.setdefault(q[2], "defined")
            if q[0] in need:
                ext[q[0]][L.blank(q[2])] = q[2]
    claim = collections.defaultdict(set)                 # exact external name -> the rows whose object defines it as their self name
    for r in addr_rows:
        o = home.get(r)
        if o and L.blank(slf[r]) in ext[o]:
            claim[ext[o][L.blank(slf[r])]].add(r)
    code = lambda q: not q[7].startswith("??_7")
    incode = {s: next(iter(u)) for s, u in T.items() if len(u) == 1 and any(code(q) for v in u.values() for q in v)}
    thunk = {c["symbol"]: "%08x" % t for t, c in claims.items()}
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    starts, known, seen = rtti.stored(pe) | set(rtti.tables(pe)[1]), {int(r, 16) for r in rows}, {}
    starts |= {int(q[2], 16) for u in T.values() for v in u.values() for q in v if not code(q)}

    def table(o, nm, va):
        """what the other slots say: {slot name: state of the table without that slot}"""
        if (o, nm, va) in seen:
            return seen[(o, nm, va)]
        ob = L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read())
        sec, val = next(s[1:3] for s in ob.syms.values() if s[0] == nm and s[1] > 0)
        cut = min((s[2] for s in ob.syms.values() if s[1] == sec and s[2] > val), default=len(ob.data(sec)))
        rel, n, m = {r[0]: r[1] for r in ob.relocs(sec)}, (cut - val) // 4, rtti.length(pe, int(va, 16), starts, known)
        got, st = None, []
        for k in range(min(n, m)):
            t, s = pe.u32(int(va, 16) + 4 * k), ob.syms.get(rel.get(val + 4 * k))
            if not s:
                st.append(("", "wrong"))
                continue
            at = addr.get(L.blank(s[0])) or {x for x in (incode.get(s[0]), thunk.get(s[0])) if x}
            v = "" if not at else "agrees" if "%08x" % t in at else "wrong"
            if v != "agrees" and s[1] > 0:
                got = got or U.places(o, ob)[0]
                if any(p[1] == t and p[4] is None for p in got.get((s[1], s[2]), ())):
                    v = "agrees"
            st.append((s[0], v))
        r = {}
        for k, (s, v) in enumerate(st):
            rest = [w for j, (_, w) in enumerate(st) if j != k]
            r[s] = "wrong length" if n != m else "another slot is wrong" if "wrong" in rest else \
                "good" if "agrees" in rest else "single slot" if n == 1 else "no other slot has a known address"
        seen[(o, nm, va)] = r
        return r

    os.makedirs(a.out, exist_ok=True)
    out, slots = [], []
    ORDER = ["good", "single slot", "no other slot has a known address", "another slot is wrong", "wrong length"]
    for s in sorted(cls):
        u, x = T.get(s, {}), unread[s]
        n = sum(map(len, u.values()))
        t, to, res, why = "", "", "", ""
        if libres.get(s) == "resolved":
            res = "library"
        elif len(u) > 1:
            res, t = "contradiction", " ".join(sorted(u))
        elif not u:
            res = "differs_only" if x["differs"] and not x["none"] else "no_address"
        else:
            t = next(iter(u))
            if pe.region(int(t, 16)) != ".text":
                res = "data"
            elif t not in rows:
                res = "no_row"
            elif rows[t][0] == "library" or home.get(t) in dropped:
                c = claims.get(int(t, 16))
                to = c["symbol"] if c else ""
                if libres.get(to) == "resolved" or home.get(t) in dropped:
                    res = "alias"
                else:
                    res, why = "target", "library function that no library of the link gives"
            else:
                sym = slf.get(t)
                o = home.get(t)
                if not sym or not o:
                    res, why = "target", "row without " + ("a self symbol" if not sym else "an object")
                elif L.blank(sym) not in ext[o]:
                    res, why, to = "target", "the row's name is not external in its object", sym
                elif len(claim[ext[o][L.blank(sym)]]) > 1:                              # gen_cut.py gives each of these rows a name of its own
                    res, to, why = "alias", L.own_name(t), "the row's name is the name of %d rows" % len(claim[ext[o][L.blank(sym)]])
                elif ext[o][L.blank(sym)] == s:
                    res, why = "target", "is the row's own name"
                else:
                    res, to = "alias", ext[o][L.blank(sym)]
            if res == "alias" and s not in incode:
                best = min((table(q[1], q[7], q[2]).get(s, "wrong length") for q in u[t]), key=ORDER.index)
                slots.append((s, t, to, best))
                if best not in ORDER[:2]:
                    res, why = "shifted", best
        out.append((s, cls[s], res, t, to, str(n), str(x["differs"]), str(x["none"]), why))
    # defined names: a second fact, or no unreadable use that stays
    cand = {x[0]: x for x in out if x[1] == "defined" and x[2] == "alias"}
    copies = collections.defaultdict(list)
    for l in open(a.coff, encoding="utf-8", errors="replace") if cand else ():
        q = l.split("\t", 4)
        if q[1] == "D" and q[0] not in dropped:
            if q[2] in cand:
                copies[q[2]].append(q[0])
            if L.blank(q[2]) in addr:
                for r in addr[L.blank(q[2])]:
                    if home.get(r) == q[0]:
                        selfs.setdefault(q[2], set()).add(q[0])

    def same(o, n, va):
        ob = L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read())
        s = next(s for s in ob.syms.values() if s[0] == n and s[1] > 0)
        d, m = ob.data(s[1])[s[2]:], set()
        for ra, _, rt in ob.relocs(s[1]):
            m.update(range(ra - s[2], ra - s[2] + L.REL_SIZE.get(rt, 4)))
        b = pe.read(int(va, 16), len(d))
        return len(b) == len(d) and len(d) - len(m) >= 5 and all(i in m or d[i] == b[i] for i in range(len(d)))
    fact = {s: any(same(o, s, x[3]) for o in copies[s]) for s, x in cand.items()}
    ok = set(cand)
    while True:                                          # a name that loses its alias keeps its copies, and the uses inside them stay
        stays = lambda o, f: f not in ok and not (f in selfs and o not in selfs[f])
        stay = {s: sum(n for o, f, n in where[s] if stays(o, f)) for s in cand}
        read = {s: len({q[1] for v in T[s].values() for q in v if stays(q[1], q[8])}) for s in cand}
        bad = {s for s in ok if stay[s] and not fact[s] and read[s] < 2}
        if not bad:
            break
        ok -= bad
    if cand:
        out = [x if x[0] not in cand or x[0] in ok else x[:2] + ("one_fact",) + x[3:8] +
               (f"{stay[x[0]]} unreadable uses stay, no copy with retail's bytes, read in one object",) for x in out]
        with open(f"{a.out}/defined.tsv", "w", encoding="utf-8") as f:
            f.write("symbol\taddress\tto\talias\treadable\tobjects_read\tunreadable\tunreadable_that_stay\tcopy_with_retail_bytes\n")
            f.writelines("\t".join((s, x[3], x[4], "yes" if s in ok else "no", x[5], str(read[s]), str(sum(n for _, _, n in where[s])), str(stay[s]),
                                    "yes" if fact[s] else "")) + "\n" for s, x in cand.items())
        yes = [s for s in cand if fact[s] or read[s] > 1]
        print(f"defined names with one row: {len(cand)}; a copy with retail's bytes {sum(fact.values())}, read in several objects "
              f"{sum(v > 1 for v in read.values())}, neither {len(cand) - len(yes)}; with unreadable uses {sum(bool(where[s]) for s in cand)}, "
              f"where some stay {sum(map(bool, stay.values()))}, of those without a second fact (no alias) {len(cand) - len(ok)}")
    with open(f"{a.out}/names_alias.tsv", "w", encoding="utf-8") as f:
        f.write("symbol\tclass\tresult\taddress\tto\treadable\tdiffer\tno_address\treason\n")
        f.writelines("\t".join(x) + "\n" for x in out)
    open(f"{a.out}/alias.rsp", "w").write("".join(f"/ALTERNATENAME:{x[0]}={x[4]}\n" for x in out if x[2] == "alias"))
    with open(f"{a.out}/slots.tsv", "w", encoding="utf-8") as f:
        f.write("symbol\taddress\tto\tbest_table\n")
        f.writelines("\t".join(x) + "\n" for x in slots)
    for what in ("undefined", "defined"):
        c = collections.Counter(x[2] for x in out if (x[1] == "defined") == (what == "defined"))
        if c:
            print(f"{what} names {sum(c.values())}: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    c = collections.Counter(x[3] for x in slots)
    print(f"  names of rows that only tables use {len(slots)}: " + ", ".join(f"{k} {c[k]}" for k in ORDER))
    w = collections.Counter(re.sub(r" \d+ ", " N ", x[8]) for x in out if x[2] == "target")
    print("  target: " + "; ".join(f"{k} {v}" for k, v in w.most_common()))
    bad = [x for x in out if x[2] == "alias" and (x[4] not in defined and not L.own_row(x[4]) or x[0] == x[4]) and libres.get(x[4]) != "resolved" and not (home.get(x[3]) in dropped)]
    print(f"aliases to a name nobody defines: {len(bad)}")
    for p in a.compare:
        old = dict(l.strip()[15:].split("=", 1) for l in open(p) if l.startswith("/ALTERNATENAME:"))
        new = {x[0]: x for x in out}
        k = collections.Counter()
        for s, to in old.items():
            x = new.get(s)
            k["same" if x and x[2] == "alias" and x[4] == to else "other row" if x and x[2] == "alias" else "now " + (x[2] if x else "not unresolved")] += 1
        print(f"against {os.path.basename(p)} ({len(old)}): " + ", ".join(f"{a_} {b}" for a_, b in k.most_common()))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
