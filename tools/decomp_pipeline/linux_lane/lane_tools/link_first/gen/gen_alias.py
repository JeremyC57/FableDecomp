#!/usr/bin/env python3
"""gen_alias.py --exe Fable.exe --root <source root> --uses uses.tsv --unresolved unresolved.tsv --coff coff.tsv --rows rows.tsv
                --self self.tsv --objdir <objects> --libnames <check>/names.tsv [--dropped dropped.txt] --out <dir>
                [--compare <alias.rsp> ...]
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
  differs_only    used only in copies whose bytes differ from the landed row they repeat: goes away with those copies
  no_address     used only in code whose retail address is unknown
  target         one address, but the row there cannot be named (reason)
--compare counts the names an older alias table sends elsewhere."""
import argparse
import collections
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "uses", "unresolved", "coff", "rows", "self", "objdir", "libnames", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--dropped")
    ap.add_argument("--compare", action="append", default=[])
    a = ap.parse_args()
    pe = L.PE(a.exe)
    cls = dict(l.split("\t")[1::-1] for l in open(a.unresolved, encoding="utf-8").read().splitlines()[1:])
    rows = L.read_rows(a.rows)
    objs, covers = L.link_set(rows, a.objdir)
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
    T, unread = collections.defaultdict(lambda: collections.defaultdict(list)), collections.defaultdict(collections.Counter)
    for l in open(a.uses, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if q[1] in dropped:
            continue
        if q[3] == "none":
            unread[q[0]]["none"] += int(q[7])
        elif q[6].startswith("?"):
            unread[q[0]]["differs"] += 1
        else:
            T[q[0]][q[6]].append(q)
    targets = {next(iter(u)) for u in T.values() if len(u) == 1}
    need = {home[t] for t in targets if t in home}
    ext, defined = collections.defaultdict(dict), set()      # object -> {blanked name: name}
    for l in open(a.coff, encoding="utf-8", errors="replace"):
        q = l.split("\t", 3)
        if q[1] == "D" and q[0] not in dropped:
            defined.add(q[2])
            if q[0] in need:
                ext[q[0]][L.blank(q[2])] = q[2]
    out = []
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
                elif len(addr[L.blank(sym)]) > 1:
                    res, why, to = "target", "the row's name is the name of %d rows" % len(addr[L.blank(sym)]), sym
                elif L.blank(sym) not in ext[o]:
                    res, why, to = "target", "the row's name is not external in its object", sym
                elif ext[o][L.blank(sym)] == s:
                    res, why = "target", "is the row's own name"
                else:
                    res, to = "alias", ext[o][L.blank(sym)]
        out.append((s, cls[s], res, t, to, str(n), str(x["differs"]), str(x["none"]), why))
    os.makedirs(a.out, exist_ok=True)
    with open(f"{a.out}/names_alias.tsv", "w", encoding="utf-8") as f:
        f.write("symbol\tclass\tresult\taddress\tto\treadable\tdiffer\tno_address\treason\n")
        f.writelines("\t".join(x) + "\n" for x in out)
    open(f"{a.out}/alias.rsp", "w").write("".join(f"/ALTERNATENAME:{x[0]}={x[4]}\n" for x in out if x[2] == "alias"))
    c = collections.Counter(x[2] for x in out)
    print(f"names {len(out)}: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    w = collections.Counter(re.sub(r" \d+ ", " N ", x[8]) for x in out if x[2] == "target")
    print("  target: " + "; ".join(f"{k} {v}" for k, v in w.most_common()))
    bad = [x for x in out if x[2] == "alias" and x[4] not in defined and libres.get(x[4]) != "resolved" and not (home.get(x[3]) in dropped)]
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
