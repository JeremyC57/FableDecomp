#!/usr/bin/env python3
"""exe_size.py --built build.exe --map build.map --cut <folder of gen_cut.py> <the arguments of find_addresses.py; --objs is objs_sorted.txt of gen_exe.py>
What the linked exe consists of, by the sections that the linker placed (its map names a symbol of each):
  landed rows       the function of a row, in its home object, with its funclets
  private copies    functions that gen_cut.py made private to their object, because the copies of a name without a home differ
  other copies      functions without a row that several objects bring along or that a stand-in class needs
  data              everything that is no code
each split by reach.py: can the start-up code, a landed row or a table lead there? What nothing leads to could go. Retail's exe is given beside it.
Writes --out: kind, reached, sections, bytes, names; and the largest private copies on the screen. Names and sizes only."""
import collections
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_exe as C
import find_addresses as F
import lkcommon as L
import uses as U

G = U.G


def pieces(p):
    """[(kind, reached, bytes, name)] of the placed sections of an object"""
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    here, out = {}, []
    for s in ob.syms.values():
        if s[1] > 0 and s[3] in (2, 3) and (s[0], o.lower()) in G["at"]:
            here.setdefault(s[1], []).append(s)
    rows = {k[0] for k, ps in U.places(o, ob)[0].items() for x in ps if "%08x" % x[1] in G["covers"].get(o, ()) and x[2] in ("row", "via")}
    for k, ss in here.items():
        sec = ob.secs[k - 1]
        lead = min(ss, key=lambda s: (s[2], s[3], s[0]))[0]
        kind = "data" if not sec[9] & 0x20 else "landed rows" if k in rows else "private copies" if any(s[3] == 3 and s[0] in G["private"] for s in ss) else "other copies"
        out.append((kind, (o, k) in G["reached"], sec[3], lead))
    return out


def main():
    argv, opt = sys.argv[1:], {}
    for x in ("--built", "--map", "--cut"):
        i = argv.index(x)
        opt[x] = argv[i + 1]
        del argv[i:i + 2]
    a = F.arguments(argv)
    paths, _, seen, ctx = F.prepare(a)
    G["at"], G["reached"] = C.read_map(opt["--map"])[0], seen
    G["private"] = {l.split("\t")[0] for l in open(opt["--cut"] + "/private.tsv", encoding="utf-8").read().splitlines()[1:]}
    n, size, big = collections.Counter(), collections.Counter(), collections.Counter()
    names = collections.defaultdict(set)
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(pieces, paths, chunksize=200):
            for kind, live, b, lead in r:
                n[(kind, live)] += 1
                size[(kind, live)] += b
                names[(kind, live)].add(lead)
                if kind == "private copies":
                    big[lead] += b
    with open(a.out, "w", encoding="utf-8") as f:
        f.write("kind\treached\tsections\tbytes\tnames\n")
        f.writelines(f"{k}\t{'yes' if v else 'no'}\t{c}\t{size[(k, v)]}\t{len(names[(k, v)])}\n" for (k, v), c in sorted(n.items()))
    new, old = L.PE(opt["--built"]), G["pe"]
    print(f"exe {os.path.getsize(opt['--built'])} bytes, retail {os.path.getsize(a.exe)}; " + ", ".join(f"{s[0]} {s[2]}" for s in new.secs) + "; retail " + ", ".join(f"{s[0]} {s[2]}" for s in old.secs))
    code = sum(b for (k, _), b in size.items() if k != "data")
    for (k, v), b in sorted(size.items()):
        print(f"  {k}, {'reached' if v else 'not reached'}: {b} bytes in {n[(k, v)]} sections, {len(names[(k, v)])} names" + (f", {100 * b / code:.1f} % of the code" if k != "data" and code else ""))
    print("  largest private copies: " + (", ".join(f"{x[:60]} {b}" for x, b in big.most_common(5)) or "none"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
