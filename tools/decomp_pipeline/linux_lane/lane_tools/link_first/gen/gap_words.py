#!/usr/bin/env python3
"""gap_words.py --data <folder of gen_data.py> <the arguments of find_addresses.py>
gen_data.py sets words between its variables to zero when retail's word looks like an address (gaps.tsv): the build has nothing to point them at. Does anything read them?
Each word is given to the last known start before it: an address that a relocation of the link has in retail, a class table, a type descriptor, or a variable of data.obj.
  other copy   the thing at that start is not data.obj's: the build uses another object's copy (class table, text, constant), and data.obj's bytes there have no reader
  behind       the thing is a variable of data.obj, and the word lies behind its known size. Code that counts past the end would read it: with `reached` yes, look at the size
  type info    a type descriptor or the word before a class table: only the run-time type information of retail reads it
  no start     nothing known before it in the section
Writes --out: address, words, class, start, name, reached (does reached code use the start), offset_behind_the_end. Addresses and names only. Exit 1 never: this is a list."""
import bisect
import collections
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import find_addresses as F
import lkcommon as L
import rtti
import uses as U

G = U.G


def starts(p):
    """{(retail address of a symbol, name, reached)} of the data uses in proven places of a finished object"""
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    out = set()
    got, rel = U.places(o, ob)
    for (sec, off), ps in got.items():
        d = ob.data(sec)
        for end, va, _, _, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                if off <= ra < end and rt == 6:
                    t = U.target(G["pe"], d, ra, rt, va + ra - off)
                    if t is not None and G["pe"].region(t) in (".rdata", ".data"):
                        out.add((t, ob.weak.get(si, ob.syms[si][0]), sec in G["seen"].get(o, ())))
    return out


def main():
    argv = sys.argv[1:]
    i = argv.index("--data")
    data = argv[i + 1]
    a = F.arguments(argv[:i] + argv[i + 2:])
    paths, _, seen, ctx = F.prepare(a)
    G["seen"] = collections.defaultdict(set)
    for o, k in seen:
        G["seen"][o].add(k)
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    pe = G["pe"]
    mine = {}
    for q in tsv(data + "/names.tsv"):
        if q[1] == "made":
            t = int(q[2], 16)
            mine[t] = max(mine.get(t, (0, "")), (int(q[4]), q[0]))
    known, live = collections.defaultdict(set), collections.Counter()
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(starts, paths, chunksize=200):
            for t, n, reached in r:
                known[t].add(n)
                live[t] += reached
    info = rtti.descriptors(pe) | {t - 4 for t in rtti.tables(pe)[1]}
    at = sorted(set(known) | set(mine) | info | rtti.stored(pe))
    n, rows = collections.Counter(), []
    for q in tsv(data + "/gaps.tsv"):
        for w in range(int(q[0], 16), int(q[0], 16) + 4 * int(q[1]), 4):
            j = bisect.bisect_right(at, w) - 1
            s = at[j] if j >= 0 and pe.region(at[j]) == pe.region(w) else None
            kind = "no start" if s is None else "behind" if s in mine else "type info" if s in info else "other copy"
            reached = "yes" if s is not None and live[s] else "no"
            name = "" if s is None else mine[s][1] if s in mine else min(known[s], default="class table" if s not in info else "type information")
            far = "%x" % (w - s - mine[s][0]) if kind == "behind" else ""
            n[(kind, reached)] += 1
            last = rows[-1] if rows else None
            if last and last[2:6] == [kind, s, name, reached] and last[0] + 4 * last[1] == w:
                last[1] += 1
            else:
                rows.append([w, 1, kind, s, name, reached, far])
    with open(a.out, "w", encoding="utf-8") as f:
        f.write("address\twords\tclass\tstart\tname\treached\toffset_behind_the_end\n")
        f.writelines(f"{w:08x}\t{c}\t{k}\t{'' if s is None else '%08x' % s}\t{m}\t{r}\t{far}\n" for w, c, k, s, m, r, far in rows)
    print(f"words set to zero {sum(n.values())}: " + ", ".join(f"{k} ({'start is reached' if r == 'yes' else 'start is not reached'}) {c}" for (k, r), c in n.most_common()))
    behind = collections.Counter()
    for w, c, k, s, m, r, far in rows:
        if k == "behind" and r == "yes":
            behind[(s, m)] += c
    print(f"variables of data.obj with such words behind them, used by reached code: {len(behind)}")
    for (s, m), c in behind.most_common(12):
        print(f"  {s:08x} {m[:90]}: size {mine[s][0]}, words {c}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
