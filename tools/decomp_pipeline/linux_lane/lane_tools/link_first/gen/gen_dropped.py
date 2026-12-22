#!/usr/bin/env python3
"""gen_dropped.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <objects> --coff coff.tsv
                  --members <check>/members.tsv [--loose <vendor .obj> ...] --out <dir>
Which objects are left out of the link because a library member supplies the same code (made by rule, never by hand).

The members are the ones the link pulls in anyway (check_implibs.py members.tsv) and the vendor objects given with --loose. An
object is left out when
  1. every landed row in it has a library claim for that member (the stub, `// Vendor-proof:`, or library_signatures.tsv),
  2. every external name it defines is a name of the member, or the self name of one of those rows (then the claim says which name
     of the member it is, and an alias from the old name to it is written), or an extra name (a helper the row needed) that no
     object left in the link refers to, when the retail range of every row in the object lies inside a function of the member that
     lib_verify.py matched; the extra names are printed,
  3. lib_verify.py says MATCH for every claim of the member that retail has, not just for the rows in this object.
Writes dropped.tsv (object, member, rows, names, result, reason), dropped.txt (the objects) and dropped_alias.rsp."""
import argparse
import collections
import os
import re
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "coff", "members", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    a = ap.parse_args()
    os.environ["FABLE_EXE"] = a.exe
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    import coff_lib as C
    claims = L.library_claims(a.root)
    slf = L.read_self(a.self)
    objs, covers = L.link_set(L.read_rows(a.rows), a.objdir, L.read_self(a.self))
    stem = lambda x: re.split(r"[/\\]", x)[-1].rsplit(".", 1)[0].lower()
    mem = {}                                          # member name -> external names it defines
    libdirs = [os.environ["FABLE_VS2003_LIB"]]
    for l in open(a.members, encoding="utf-8").read().splitlines()[1:]:
        lib, m = l.split("\t")[:2]
        p = next((f"{d}/{lib}" for d in libdirs if os.path.exists(f"{d}/{lib}")), None)
        if p:
            mem[(lib, m)] = {s.name for x in C.Archive(p).members if x.name == m for s in x.coff().symbols if s.storage == 2 and (s.section or s.value)}
    for p in a.loose:
        mem[("loose", stem(p))] = {s.name for s in C.CoffObject(open(p, "rb").read()).symbols if s.storage == 2 and (s.section or s.value)}

    def member(c):
        for k in mem:
            if k == (c["lib"], c["member"]) or (k[0] == "loose" and k[1] == stem(c["member"])):
                return k
        return None

    of = {t: member(c) for t, c in claims.items()}
    by = collections.defaultdict(list)
    for t, k in of.items():
        if k:
            by[k].append(t)
    want = {t for o, rs in covers.items() for r in rs if of.get(int(r, 16)) for t in by[of[int(r, 16)]]}
    r = subprocess.run([sys.executable, f"{a.root}/tools/decomp_pipeline/libsig/lib_verify.py"] + ["%08x" % t for t in sorted(want)], capture_output=True, text=True)
    good = {int(x, 16) for x in re.findall(r"^([0-9a-f]{8}) MATCH ", r.stdout, re.M)}
    ext, users = collections.defaultdict(set), collections.defaultdict(set)
    cand = {o for o in objs if any(of.get(int(x, 16)) for x in covers[o])}
    for l in open(a.coff, encoding="utf-8", errors="replace"):
        q = l.rstrip("\n").split("\t")
        if q[0] in cand and q[1] in "DC":
            ext[q[0]].add(q[2])
        elif q[1] == "U" or q[1] == "W":
            users[q[2]].add(q[0])
    inside = lambda x: any(t in good and t <= x and x + claims[x]["length"] <= t + claims[t]["length"] for t in by[of[x]])
    out, al, extra = [], [], {}
    for o in sorted(cand):
        rs, ks = sorted(covers[o]), {of.get(int(x, 16)) for x in covers[o]}
        why, k, ren = "", next(iter(ks)), {}
        if len(ks) != 1:
            why = "a row in it has no claim for the member"
        else:
            selfs = {slf.get(x): claims[int(x, 16)]["symbol"] for x in rs}
            for n in ext[o]:
                if n not in mem[k]:
                    if n in selfs and selfs[n] in mem[k]:
                        ren[n] = selfs[n]
                    elif not users[n] - {o} - set(cand) and all(inside(int(x, 16)) for x in rs):
                        extra.setdefault(o, []).append(n)
                    else:
                        why = f"defines {n}, which the member does not" + (" and other objects use" if users[n] - {o} else "")
            miss = [t for t in by[k] if t not in good]
            if miss:
                why = "lib_verify does not say MATCH at " + " ".join("%08x" % t for t in miss)
        if not why:
            al += sorted(ren.items())
        out.append((o, "%s(%s)" % k if k else "", " ".join(rs), " ".join(n + ("=" + ren[n] if n in ren else "") for n in sorted(ext[o])),
                    "kept" if why else "left out", why or f"lib_verify MATCH for all {len(by[k])} functions of the member that retail has"))
    gone = {x[0] for x in out if x[4] == "left out"}
    for o, ns in extra.items():
        if o in gone and any(users[n] - gone for n in ns):
            sys.exit(f"{o}: an object that stays uses {ns}")
    os.makedirs(a.out, exist_ok=True)
    with open(f"{a.out}/dropped.tsv", "w", encoding="utf-8") as f:
        f.write("object\tmember\trows\tnames\tresult\tproof_or_reason\n")
        f.writelines("\t".join(x) + "\n" for x in out)
    open(f"{a.out}/dropped.txt", "w").write("".join(x[0] + "\n" for x in out if x[4] == "left out"))
    open(f"{a.out}/dropped_alias.rsp", "w").write("".join(f"/ALTERNATENAME:{x}={y}\n" for x, y in al))
    print(f"objects with a claim for a member of the link: {len(out)}; left out {sum(x[4] == 'left out' for x in out)}; aliases {len(al)}; "
          f"lib_verify MATCH {len(good)} of {len(want)}")
    for o, ns in extra.items():
        if o in gone:
            print("  extra names no object uses:", o, " ".join(ns))
    for x in out:
        print("  ", x[0], x[4], x[1], "" if x[4] == "left out" else x[5])


if __name__ == "__main__":
    main()
