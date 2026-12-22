#!/usr/bin/env python3
"""vft_census.py <objdir> <rows.tsv> <self.tsv> <Fable.exe> <names_alias.tsv> <library names.tsv> <source root> <out dir> [--dropped dropped.txt] [--loose <vendor object> ...] [--jobs N]
Counts only: which copies of each virtual table in the objects equal retail's table. The linker keeps one copy of a table and says
nothing about the others, so a wrong copy that wins gives a wrong game.

The retail address of a table name: every verified place in code that points at `??_7X` (row, copy, via of uses.py) and retail's
type information. The retail table ends before the next known table (type information, code, or an address that code stores into an
object: rtti.stored) or at the first word that is not the address of a landed row (every
call target in the objects is one). Words that end a table and still lie inside the code section are printed: text, or a missing row.
A slot of a copy is right when the function its name means in the link sits at the address retail's slot holds:
  the name is the self symbol of one landed row / an alias of gen_alias.py / a library function, at that address; or the function is
  defined in the same object, its bytes equal retail's there, and all objects that define the name have the same bytes (else the
  link may take another copy).
A slot name that several rows share is right if one of them sits there (gen_cut.py binds each slot by its address); one without an address is not. A table is right when it has retail's number of
slots and every slot is right.
Writes vft_copies.tsv (name, object, addresses, slots here / retail, verdict, first problem) and vft_names.tsv (per name)."""
import collections
import multiprocessing as mp
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import rtti
import uses as U

G = U.G


def refs(o):
    """(table name, retail address, kind of the place) for every verified pointer at a table"""
    ob = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
    if b"??_7" not in ob.b:
        return []
    got, rel = U.places(o, ob)
    out = set()
    for (sec, off), ps in got.items():
        data = None
        for end, va, kind, nm, bad in ps:
            if bad is not None or nm.startswith("??_7") or not ob.secs[sec - 1][9] & 0x20:
                continue
            for ra, si, rt in rel[sec]:
                if off <= ra < end and rt == 6 and ob.syms[si][0].startswith("??_7"):
                    data = data or ob.data(sec)
                    t = U.target(G["pe"], data, ra, rt, va + ra - off)
                    if t is not None:
                        out.add((ob.syms[si][0], t, kind, o))
    return list(out)


def meaning(sym):
    """(address or None, how) the name has in the link"""
    b = L.blank(sym)
    a = G["addrs"].get(b, ())
    if len(a) == 1:
        if (G["home"].get(next(iter(a))), sym) not in G["ext"] and next(iter(a)) not in G["librows"]:
            return None, "not external in its object"
        return int(next(iter(a)), 16), "row"
    if len(a) > 1:
        return None, "name of %d rows" % len(a)
    x = G["alias"].get(sym)
    if x:
        return (int(x[1], 16), "alias") if x[0] == "alias" else (None, "name " + x[0])
    if sym in G["thunk"]:
        return G["thunk"][sym], "library"
    return None, "no address"


def tables(o):
    ob = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
    if b"??_7" not in ob.b:
        return []
    pe, out, got = G["pe"], [], None
    idx = ob.syms
    for nm, sec, val, scl, _ in list(ob.syms.values()):
        if sec <= 0 or scl != 2 or not nm.startswith("??_7"):
            continue
        rel = {r[0]: r for r in ob.relocs(sec)}
        n = (len(ob.data(sec)) - val) // 4
        at = sorted(G["vaddr"].get(nm, ()))
        best = None
        for va in at or [None]:
            m = G["length"][va] if va else 0
            bad, how = "", collections.Counter()
            if va:
                for k in range(min(n, m)):
                    r = rel.get(val + 4 * k)
                    t = pe.u32(va + 4 * k)
                    if not r:
                        bad, w = bad or f"slot {k}: no symbol", "none"
                    else:
                        s = idx[r[1]]
                        e = ob.weak.get(r[1])                            # a weak ??_EX counts when some object defines it
                        s = (e,) + s[1:] if e in G["variants"] else s
                        a, w = meaning(s[0])
                        if a is None and "%08x" % t in G["addrs"].get(L.blank(s[0]), ()) and (G["home"].get("%08x" % t), s[0]) in G["ext"]:
                            a, w = t, "one of several rows"              # gen_cut.py binds this slot to the row at retail's address
                        if a != t and s[1] > 0 and len(G["variants"].get(s[0], ())) < 2:                          # defined here: its own bytes at retail's address
                            if got is None:
                                got, _ = U.places(o, ob)
                            if any(p[1] == t and p[4] is None for p in got.get((s[1], s[2]), ())):
                                a, w = t, "bytes"
                        if a != t:
                            w = "wrong function" if a is not None else w
                            bad = bad or f"slot {k}: {s[0]}: {w}" + (f" {a:08x}, retail {t:08x}" if a is not None else f", retail {t:08x}")
                    how[w] += 1
            v = "no retail address" if not va else "wrong length" if n != m else "right" if not bad else \
                "wrong function" if how["wrong function"] else "unclear"
            x = (nm, o, "%08x" % va if va else "", str(n), str(m), v, bad)
            if best is None or v == "right":
                best = x
        out.append(best[:2] + (" ".join("%08x" % x for x in at),) + best[3:])
    return out


def main(argv):
    opt = {}
    for k in ("--jobs", "--dropped"):
        if k in argv:
            i = argv.index(k)
            opt[k] = argv[i + 1]
            del argv[i:i + 2]
    loose = []
    while "--loose" in argv:
        i = argv.index("--loose")
        loose.append(argv[i + 1])
        del argv[i:i + 2]
    if len(argv) != 8:
        sys.exit(__doc__)
    objs = U.setup(*argv[:4], None)
    pe = G["pe"]
    drop = set(open(opt["--dropped"]).read().split()) if "--dropped" in opt else set()
    objs = [o for o in objs if o not in drop]
    G["alias"] = {q[0]: (q[2], q[3]) for q in (l.split("\t") for l in open(argv[4], encoding="utf-8").read().splitlines()[1:]) if q[2] != "library"}
    claims = L.library_claims(argv[6])
    libs = {q[0] for q in (l.split("\t") for l in open(argv[5], encoding="utf-8").read().splitlines()[1:]) if q[2] == "resolved"} | L.loose_names(loose)
    G["thunk"] = {c["symbol"]: t for t, c in claims.items() if c["symbol"] in libs}
    names, starts = rtti.tables(pe)
    jobs, ctx = int(opt.get("--jobs", 2)), mp.get_context("fork")
    va, ev = collections.defaultdict(set), collections.defaultdict(collections.Counter)
    with ctx.Pool(jobs) as p:
        for r in p.imap(refs, objs, chunksize=200):
            for nm, t, kind, o in r:
                va[nm].add(t)
                ev[nm][(t, "code")] += 1
    G["vaddr"], G["rt"] = va, names
    G["home"] = {r: o for o, rs in G["covers"].items() for r in rs}
    G["librows"] = {"%08x" % t for t in claims}
    G["variants"], G["ext"] = collections.defaultdict(set), set()
    homes = set(G["home"].values())
    allt = rtti.stored(pe) | set(starts) | {t for s in va.values() for t in s}
    seen = set()
    for l in open(os.path.join(os.path.dirname(argv[1]), "coff.tsv"), encoding="utf-8", errors="replace"):
        q = l.split("\t")
        if q[1] == "D" and q[3].startswith(".text") and q[0] not in drop:
            G["variants"][q[2]].add((q[5], q[6]))
            if q[0] in homes:
                G["ext"].add((q[0], q[2]))
        if q[1] == "D" and q[2].startswith("??_7") and rtti.expand(q[2]) in names:
            t = names[rtti.expand(q[2])]
            seen.add(q[2])
            va[q[2]].add(t)
            ev[q[2]][(t, "rtti")] += 1
    G["length"], known, odd = {}, {int(r, 16) for r in L.read_rows(argv[1])}, collections.Counter()
    for t in allt | {x for s in va.values() for x in s}:
        k = rtti.length(pe, t, allt, known)
        w = pe.u32(t + 4 * k) or 0
        if pe.region(w) == ".text" and t + 4 * k not in allt:
            odd["%08x" % w] += 1
        G["length"][t] = k
    rows = []
    with ctx.Pool(jobs) as p:
        for r in p.imap(tables, objs, chunksize=200):
            rows += r
    out = argv[7]
    os.makedirs(out, exist_ok=True)
    with open(f"{out}/vft_copies.tsv", "w", encoding="utf-8") as f:
        f.write("table\tobject\tretail\tslots\tretail_slots\tverdict\tfirst_problem\n")
        f.writelines("\t".join(x) + "\n" for x in rows)
    by = collections.defaultdict(list)
    for x in rows:
        by[x[0]].append(x)
    st, cp = collections.Counter(), collections.Counter(x[5] for x in rows)
    with open(f"{out}/vft_names.tsv", "w", encoding="utf-8") as f:
        f.write("table\tretail\tfrom\tcopies\tright\tfirst_object\tfirst_right_object\tstate\tverdicts\n")
        for nm, L_ in sorted(by.items()):
            c = collections.Counter(x[5] for x in L_)
            good = sorted(x[1] for x in L_ if x[5] == "right")
            first = min(x[1] for x in L_)
            at = va.get(nm, ())
            s = "no retail address" if not at else "several addresses" if len(at) > 1 else "none right" if not good else \
                "all right" if len(good) == len(L_) else "some right, first copy right" if first in good else "some right, first copy wrong"
            st[s] += 1
            f.write("\t".join((nm, " ".join("%08x" % t for t in sorted(at)), " ".join(sorted({k[1] for k in ev[nm]})), str(len(L_)), str(len(good)), first,
                               good[0] if good else "", s, ", ".join(f"{k} {v}" for k, v in c.most_common()))) + "\n")
    print(f"tables in objects: {len(rows)} copies of {len(by)} names")
    print("copies: " + ", ".join(f"{k} {v}" for k, v in cp.most_common()))
    print(f"words in .text that end a table: {len(odd)}: " + " ".join(sorted(odd)))
    print("names: " + ", ".join(f"{k} {v}" for k, v in st.most_common()))


if __name__ == "__main__":
    main(sys.argv[1:])
