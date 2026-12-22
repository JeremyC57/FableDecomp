#!/usr/bin/env python3
"""gen_cut.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <objects> --coff coff.tsv --alias <alias folder>
              --vft <census folder> --libnames names.tsv --dropped dropped.txt [--loose <vendor .obj> ...] [--pdb <file.pdb> ...] --out <dir>
              [--only <objects.txt>] [--jobs N]
A name that has a home keeps only the home's definition, so that the order of the objects does not matter for it. Names without a home keep all
their copies (the first one counts, as before): check_link.py counts them. Build-only: objects are copied, never changed in place, and
the tables are read from the user's exe.

The rule: an object keeps a function or a virtual table only if it is the home of that name, or if no object is its home.
  function  the home is the object of the landed row whose self name it is. A name that is no self name but stands, at every readable
            use, for the address of one landed row (gen_alias.py --defined) has its home there too: every copy goes, the name becomes an
            alias of the row's name.
  table     the home is the first object whose copy equals retail's table (vft_census.py). When no copy is right, every copy goes and the
            table is written from the exe (vft.obj), its slots pointing at the landed rows.
A table is written only when each slot can be named (one landed row, or a library function of the link) and a second fact fixes its end:
  table    retail has another known table there         locator  retail's word there is the type locator of the next table
  datum    verified code refers to the address behind the last slot, and to none inside the table
  store    retail stores the table's address into an object, and the next address it stores that way is the end or the locator word
           before it (rtti.stored: true for every table with type information, and for no word inside one)
  store<   as store, but the next stored address lies further on: the words from the end to there are no code addresses (text, zeros),
           so the only thing left open is ruled out, a second table that follows directly
  pdb      every given PDB that has the class gives its main table this number of slots (pdbslots.py)
The others keep their object copies and go to tables_open.tsv with the reason. Where retail has a type locator before a table, the word
before it is reserved (zero): in vft.obj and in the home copies. Known difference: no object has type locators.

Writes cut.tsv (object, name, kind, home), obj/ (the changed objects), vft.obj, alias.rsp, objs.txt (every object of the link, in order),
tables_written.tsv, tables_open.tsv, tables_norightcopy.tsv (every table that no object has right, for repairing the rows: the object
that comes closest and its first wrong slot; names and addresses only, so it can be committed), shared.tsv (names that several rows claim: each home keeps its own)."""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import lkcommon as L
import pdbslots
import rtti
import uses as U

G = U.G


def data_refs(o):
    """retail addresses outside the code that verified code of the object refers to (the start of the thing, without the addend)"""
    ob = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
    got, rel = U.places(o, ob)
    out = set()
    for (sec, off), ps in got.items():
        if not ob.secs[sec - 1][9] & 0x20:
            continue
        data = ob.data(sec)
        for end, va, kind, nm, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                if off <= ra < end and rt == 6:
                    t = U.target(G["pe"], data, ra, rt, va + ra - off)
                    if t is not None and G["pe"].region(t) not in (None, ".text"):
                        out.add(t)
    return out


def write(job):
    o, names, words = job
    b = open(f'{G["objdir"]}/{o}.obj', "rb").read()
    while True:
        try:
            c = coffedit.cut(b, names, words)
            break
        except ValueError as e:
            return o, 0, str(e)
    open(f'{G["out"]}/obj/{o}.obj', "wb").write(c)
    return o, len(c), ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "coff", "alias", "vft", "libnames", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--pdb", action="append", default=[])
    ap.add_argument("--only")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    drop = set(open(a.dropped).read().split())
    objs = [o for o in U.setup(a.objdir, a.rows, a.self, a.exe, None) if o not in drop]
    pe, slf, addrs, ctx = G["pe"], G["self"], G["addrs"], mp.get_context("fork")
    G["out"] = a.out
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    home = {r: o for o, rs in G["covers"].items() for r in rs if o not in drop}
    rows = L.read_rows(a.rows)
    claims = {"%08x" % t: c["symbol"] for t, c in L.library_claims(a.root).items()}
    libs = {q[0] for q in tsv(a.libnames) if q[2] == "resolved"}
    vendor = {s[0] for p in a.loose for s in L.Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2}
    D, own = collections.defaultdict(list), collections.defaultdict(dict)       # code name -> objects; home object -> {blanked: name}
    T = collections.defaultdict(list)                                           # table name -> objects
    homes, inlink, lines = set(home.values()), set(objs), {}        # lines: the /alternatename lines inside the objects
    for l in open(a.coff, encoding="latin-1"):
        q = l.split("\t", 4)
        if q[1] == "A" and q[0] in inlink:
            lines.setdefault(q[2], q[3])
        if q[1] != "D" or q[0] not in inlink:
            continue
        if q[3].startswith(".text"):
            D[q[2]].append(q[0])
            if q[0] in homes:
                own[q[0]][L.blank(q[2])] = q[2]
        elif q[2].startswith("??_7"):
            T[q[2]].append(q[0])
    named, H = {}, collections.defaultdict(set)          # row address -> external name in its object; name -> home objects
    for r, o in home.items():
        n = own[o].get(L.blank(slf[r])) if r in slf else None
        if n:
            named[r] = n
            H[n].add((o, r))
    cut, why = collections.defaultdict(dict), collections.Counter()
    for n, os_ in D.items():
        if n in H or n in vendor:
            hs = {o for o, _ in H.get(n, ())}
            for o in os_:
                if o not in hs:
                    cut[o][n] = ("function", " ".join(sorted(hs)) or "vendor object")
    shared = {n: v for n, v in H.items() if len(v) > 1}
    alias = {}
    for q in tsv(f"{a.alias}/names_alias.tsv"):
        if q[2] == "alias":
            alias[q[0]] = q[4]
            if q[1] == "defined":
                for o in D[q[0]]:
                    cut[o][q[0]] = ("alias", q[4])
    for x, y in lines.items():                           # link.exe does not follow a chain a=b, b=c (tested): a gets c itself
        if x not in alias and y in alias:
            alias[x] = alias[y]
    # tables
    names, locs = rtti.tables(pe)
    vn = tsv(f"{a.vft}/vft_names.tsv")
    length = {q[0]: int(q[4] or 0) for q in tsv(f"{a.vft}/vft_copies.tsv") if q[2]}
    starts = set(locs) | {int(x, 16) for q in vn for x in q[1].split()}
    datum = set()
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(data_refs, objs, chunksize=200):
            datum |= r
    order, st = sorted(datum), rtti.stored(pe)
    sto = sorted(st)
    print("store rule: tables with type information %d, stored %d; code words behind their first slot %d, stored %d" % rtti.store_check(pe, locs, st))
    words, made, left, ends, noend = collections.defaultdict(set), [], [], collections.Counter(), 0
    shapes = [pdbslots.slots(p) for p in a.pdb]
    inpdb = lambda n: set().union(*(s.get(pdbslots.cname(n), set()) for s in shapes)) if shapes else set()
    pdbsays = collections.Counter()
    for q in vn:
        n, at, state = q[0], q[1].split(), q[7]
        if state in ("no retail address", "several addresses"):
            left.append((n, " ".join(at), state))
            continue
        t, m = int(at[0], 16), length[n]
        if q[6]:
            for o in T[n]:
                if o != q[6]:
                    cut[o][n] = ("table", q[6])
            if t in locs:
                words[q[6]].add(n)
            s = inpdb(n)
            if s:
                pdbsays["equal" if s == {m} else "PDB has more" if m < min(s) else "PDB has fewer"] += 1
            continue
        e, slots, bad = t + 4 * m, [], []
        for k in range(m):
            r = "%08x" % pe.u32(t + 4 * k)
            if r in home and r in named and len(H[named[r]]) == 1:
                slots.append(named[r])
            elif claims.get(r) in libs or claims.get(r) in vendor:
                slots.append(claims[r])
            else:
                bad.append(f"slot {k} at {r}: " + ("the row's name belongs to several rows" if r in named and len(H[named[r]]) > 1 else
                                                  "library function that no library of the link gives" if r in claims else "the row's name is not external"))
        inside = [x for x in order[bisect.bisect_right(order, t):bisect.bisect_left(order, e)]]
        nxt = sto[bisect.bisect_right(sto, t):][:1]
        if t in st and nxt and nxt[0] < e:
            inside.append(nxt[0])
        exact = t in st and nxt and (nxt[0] == e or nxt[0] == e + 4 and pe.region(pe.u32(e) or 0) == ".rdata")
        over = t in st and not inside and not exact and pe.region(pe.u32(e) or 0) != ".text"
        end = [w for w, y in (("store", exact), ("store<", over), ("table", e in starts), ("locator", e + 4 in locs), ("datum", e in datum), ("pdb", inpdb(n) == {m})) if y]
        if inside:
            bad.append("verified code refers into the table at " + " ".join("%08x" % x for x in inside[:3]))
        elif not end:
            bad.append("nothing but the last code address fixes its end")
        elif inpdb(n) and m > max(inpdb(n)):
            bad.append("longer than in the PDB")
        noend += not bad[:-1] and not inside and not end
        if bad:
            left.append((n, at[0], "no right copy; " + "; ".join(bad[:2]) + (f"; {len(bad) - 2} more" if len(bad) > 2 else "")))
            continue
        ends["+".join(end)] += 1
        made.append((n, t, m, "+".join(end), slots))
        for o in T[n]:
            cut[o][n] = ("table", "vft.obj")
    # an address with two names is written once per name
    os.makedirs(f"{a.out}/obj", exist_ok=True)
    for f in os.listdir(f"{a.out}/obj"):
        os.remove(f"{a.out}/obj/{f}")
    made.sort(key=lambda x: (x[1], x[0]))
    open(f"{a.out}/vft.obj", "wb").write(coffedit.tables([(n, t in locs, s) for n, t, m, _, s in made]))
    only = set(open(a.only).read().split()) if a.only else None
    jobs = [(o, set(cut.get(o, ())), words.get(o, set())) for o in objs if (o in cut or o in words) and (only is None or o in only)]
    size, failed = 0, []
    with ctx.Pool(a.jobs) as p:
        for o, n, e in p.imap(write, jobs, chunksize=100):
            size += n
            if e:
                failed.append((o, e))
    done = {j[0] for j in jobs} - {o for o, _ in failed}
    with open(f"{a.out}/cut.tsv", "w", encoding="utf-8") as f:
        f.write("object\tname\tkind\thome\n")
        for o in sorted(cut):
            f.writelines(f"{o}\t{n}\t{k}\t{h}\n" for n, (k, h) in sorted(cut[o].items()))
    with open(f"{a.out}/tables_written.tsv", "w", encoding="utf-8") as f:
        f.write("table\taddress\tslots\tend\tlocator\n")
        f.writelines(f"{n}\t{t:08x}\t{m}\t{e}\t{'yes' if t in locs else ''}\n" for n, t, m, e, _ in made)
    with open(f"{a.out}/tables_open.tsv", "w", encoding="utf-8") as f:
        f.write("table\taddress\treason\n")
        f.writelines("\t".join(x) + "\n" for x in left)
    near = {}                                            # the best wrong copy: the retail length first, then the slot of the first problem
    for q in tsv(f"{a.vft}/vft_copies.tsv"):
        if q[5] in ("wrong length", "wrong function", "unclear"):
            r = (q[3] != q[4], abs(int(q[3]) - int(q[4])), -int(q[6].split(":")[0][5:]) if q[6] else -999, q[1])
            if q[0] not in near or r < near[q[0]][0]:
                near[q[0]] = (r, q)
    wr = {x[0] for x in made}
    with open(f"{a.out}/tables_norightcopy.tsv", "w", encoding="utf-8") as f:
        f.write("table\taddress\tretail_slots\tcopies\tclosest_object\tslots_there\tverdict\tfirst_wrong_slot\tin_the_link\n")
        for q in sorted((q for q in vn if q[7] == "none right"), key=lambda q: (q[1], q[0])):
            x = near[q[0]][1]
            f.write("\t".join((q[0], q[1], x[4], q[3], x[1], x[3], x[5], x[6], "written from the exe" if q[0] in wr else "object copy (wrong)")) + "\n")
    with open(f"{a.out}/shared.tsv", "w", encoding="utf-8") as f:
        f.write("name\trows\n")
        f.writelines(f"{n}\t{' '.join(sorted(r for _, r in v))}\n" for n, v in sorted(shared.items()))
    with open(f"{a.out}/alias.rsp", "w", encoding="utf-8") as f:
        f.writelines(f"/ALTERNATENAME:{x}={y}\n" for x, y in sorted(alias.items()))
        f.write(open(os.path.join(os.path.dirname(a.dropped), "dropped_alias.rsp")).read())
    with open(f"{a.out}/objs.txt", "w") as f:
        f.writelines((f"{a.out}/obj/{o}.obj" if o in done else f"{a.objdir}/{o}.obj") + "\n" for o in objs)
        f.write(f"{a.out}/vft.obj\n")
    k = collections.Counter(x[0] for v in cut.values() for x in v.values())
    print(f"objects {len(objs)}, changed {len(done)} ({size >> 20} MB), could not be changed {len(failed)}")
    print("copies taken out: " + ", ".join(f"{x} {y}" for x, y in k.items()))
    print(f"tables: from an object {sum(1 for q in vn if q[6] and len(q[1].split()) == 1)}, written from the exe {len(made)} (end fixed by " +
          ", ".join(f"{x} {y}" for x, y in ends.most_common()) + f"), open {len(left)}")
    c = collections.Counter("nameable, end not fixed" if x[2].startswith("no right copy; nothing") else "nameable, referred into" if x[2].startswith("no right copy; verified")
                            else "slot not nameable" if x[2].startswith("no right") else x[2] for x in left)
    print("  open: " + ", ".join(f"{x} {y}" for x, y in c.items()) + f"; reserved locator words {sum(x[1] in locs for x in made)} + {sum(map(len, words.values()))}")
    if shapes:
        print("  PDB slot count against the tables that are right in an object: " + ", ".join(f"{x} {y}" for x, y in pdbsays.most_common()))
    print(f"names that several rows claim: {len(shared)}")
    for x in failed[:20]:
        print("  not changed:", *x)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
