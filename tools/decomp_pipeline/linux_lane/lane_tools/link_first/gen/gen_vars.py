#!/usr/bin/env python3
"""gen_vars.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --cut <folder of gen_cut.py>
               --pdb <Ego_r.pdb> --pdb <FableWin.pdb> --out <folder> [--jobs N]
One storage per writable variable, and only retail's start-up pointers. Build-only object copies; run it between gen_cut.py and gen_data.py,
which then defines the variables taken out here at retail's place, with retail's first value (`--vars vars.tsv`).

An object that defines a variable gives it a place of its own: two rows that use one variable of retail then work on two. A storage is an external
name (all its definitions and uses in the link) or one file-local symbol of one object. Its definition becomes a reference when
  - every readable use has one retail address, in .data. What a function that gen_cut.py took out of the object says about it counts too. A use that cannot be read is accepted if two objects, or two storages, say the address;
  - every definition has one size, which is the size in the PDBs if they have the variable (more only by zero bytes of alignment); all storages at the
    address have one size; and no other object uses more there, by this name or by another one, whose PDB size counts too. The offset of the end itself
    is accepted if the PDB confirms the size. The row that declares the variable may reach behind it (a loop's end pointer, also to a member of the
    element behind the last one; the use keeps retail's address in any case);
  - every definition has retail's first bytes there (relocations must end at the same thing), and no word of them can be an address;
  - every other storage that shares a byte with it goes too: else none of them goes.
All or nothing per external name: gen_data.py defines it, so no object may keep a definition, and every object that uses it means the new one.
A file-local variable gets a name made from its address (`__lkvar_<address>`); an external name always stays.

Start-up: a pointer in .CRT$XC* stays only if it leads to one of the functions of retail's own start-up table and stands in the object of that
row. The others become a zero word, which the start-up code skips.

Writes obj/ and objs.txt (instead of those of --cut), vars.tsv (name, address, size, size from, objects that define it, objects that use it, facts),
local.tsv (the generated names: name, address, object, and there its own name, section and value), left.tsv (writable variables that keep their storage: name, objects, addresses,
bytes, uses read, uses not read, reason), values.tsv (object, name, retail address, what differs: first value or size), split.tsv (addresses that
have more than one storage today: address, goes to one storage or not, storages as name@object, the rows that
use each), startup.tsv (object, pointers, pointers cut, functions cut, variables that keep their storage and lose their constructor)."""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import gen_data as D
import lkcommon as L
import uses as U

G = U.G
NOT = re.compile(r"\?\?_[7CR]|__real@|__xmm@|__mask@|\$|__sehtable|_?_TI\d|_?_CT(?:A\d|\?\?)|__unwindfunclet")
NONE = "no use at all"
DARK = "no use at a known address"
WAIT = "a use that cannot be read, and no second fact"


def secname(ob, k):
    return ob.secs[k - 1][0].rstrip(b"\0").decode("latin-1")


def startup(pe):
    """the functions of retail's start-up table, in its order"""
    a = next(s for s in pe.secs if s[0] == ".data")[1]
    out = []
    while True:
        v = pe.u32(a)
        if v and pe.region(v) != ".text":
            return out
        if v:
            out.append(v)
        a += 4


def pointers(o, ob, got):
    """[(section, offset, name of the function, its retail address if this object holds that row, else None)] of every start-up pointer"""
    out = []
    for k in range(1, len(ob.secs) + 1):
        for ra, si, _ in ob.relocs(k) if secname(ob, k).startswith(".CRT$XC") else ():
            s = ob.syms[si]
            t = {va for _, va, kind, _, bad in got.get((s[1], s[2]), ()) if bad is None and "%08x" % va in G["covers"].get(o, ())}
            out.append((k, ra, s[0], next(iter(t)) if len(t) == 1 else None))
    return out


def variables(ob):
    """{index: (name, section, value, class, section name, size, writable)} of the variables an object defines"""
    out = {}
    for i, s in ob.syms.items():
        if s[3] == 2 and s[1] == 0 and s[2]:
            out[i] = (s[0], 0, 0, 2, "common", s[2], True)
        elif s[1] > 0 and s[3] in (2, 3) and not ob.secs[s[1] - 1][9] & 0x20 and not NOT.match(s[0]):
            n = secname(ob, s[1])
            if s[0] != n and not n.startswith((".debug", ".drectve", ".xdata", ".CRT", ".sxdata")):
                out[i] = (s[0], s[1], s[2], s[3], n, D.width(ob, s), bool(ob.secs[s[1] - 1][9] & 0x80000000))
    return out


def scan(p):
    """(object, variables, uses [(key, addend, retail address of the variable or None, address of the use,
    read only from the object before gen_cut.py?)], start-up pointers,
    uses of names that nobody defines [(name, addend, retail address)]). key: the name of an external
    variable, or (section, value) of a file-local one"""
    o = os.path.basename(p)[:-4]
    if o == "vft":
        return o, [], [], [], []
    ob = L.Obj(open(p, "rb").read())
    got, rel = U.places(o, ob)
    va, more = variables(ob), []
    dat = {v[1] for v in va.values()} - {0}
    lead = {i: secname(ob, s[1]) for i, s in ob.syms.items() if s[1] in dat and s[3] == 3 and s[2] == 0 and s[0] == secname(ob, s[1])}
    by, us = collections.defaultdict(list), []
    for (sec, off), ps in got.items():
        by[sec] += [(off, x[0], x[1], 0) for x in ps if x[4] is None]
    if p != f'{G["objdir"]}/{o}.obj':                    # what a function that gen_cut.py took out said about the rest of its object
        old = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
        for (sec, off), ps in U.places(o, old)[0].items():
            if ob.secs[sec - 1][3] == old.secs[sec - 1][3]:
                by[sec] += [(off, x[0], x[1], 1) for x in ps if x[4] is None and (off, x[0], x[1], 0) not in by[sec]]
    for k in range(1, len(ob.secs) + 1):
        if secname(ob, k).startswith(".debug"):
            continue
        d = None
        for ra, si, rt in rel[k] if k in rel else ob.relocs(k):
            s = ob.syms[si]
            if si in lead:
                d = d or ob.data(k)
                add = struct.unpack_from("<i", d, ra)[0]
                x = [v for v in va.values() if v[1] == s[1] and v[2] <= add < v[2] + v[5]]
                for v in x:                              # through the section: the variable cannot be told apart safely
                    us.append((v[0] if v[3] == 2 else (v[1], v[2]), None, None, 0, 0))
                continue
            if si not in va and not (s[1] == 0 and s[3] == 2 and s[0] in G["defined"]):
                if s[1] == 0 and s[3] == 2 and rt == 6:  # a name that nobody defines as a variable: what it needs at its address
                    d = d or ob.data(k)
                    for off, end, a, old in set(by[k]):
                        x = U.target(G["pe"], d, ra, rt, a + ra - off) if off <= ra < end else None
                        if x is not None and G["pe"].region(x) == ".data":
                            more.append((s[0], struct.unpack_from("<i", d, ra)[0], x))
                continue
            key = s[0] if s[3] == 2 else (s[1], s[2])
            d = d or ob.data(k)
            t, u, add = None, 0, struct.unpack_from("<i", d, ra)[0]
            for off, end, a, old in sorted(set(by[k])):
                if off <= ra < end and rt == 6:
                    u = a + ra - off
                    x = U.target(G["pe"], d, ra, rt, u)
                    if x is not None and G["pe"].region(x) and x != t:
                        t = x
                        us.append((key, add, t, u, old))
            if t is None:
                us.append((key, add, None, 0, 0))
    return o, sorted(set(va.values())), us, pointers(o, ob, got), sorted(set(more))


def first_bytes(o, sec, val, size, at, zero, cache):
    """does the definition have retail's bytes at that address? (True / False, does it hold addresses)"""
    pe = G["pe"]
    r = pe.read(at, size) if at < zero else b""
    r += b"\0" * (size - len(r))
    if not sec:
        return not any(r), False
    ob = cache[o] = cache.get(o) or L.Obj(open(G["path"][o], "rb").read())
    if not ob.secs[sec - 1][9] & 0x40:
        return not any(r), False
    d = ob.data(sec)[val:val + size]
    ra = [x[0] - val for x in ob.relocs(sec) if val - 3 <= x[0] < val + size]
    m = {i for x in ra for i in range(x, x + 4)}
    return all(i in m or d[i] == r[i] for i in range(size)), bool(ra)


def write(job):
    o, away, nulls = job
    b = open(G["path"][o], "rb").read()
    ob = L.Obj(b)
    own = {k: n for k, n in away.items() if k[1] and ob.secs[k[1] - 1][9] & coffedit.COMDAT}          # in a section of its own: that goes
    b = coffedit.edit(b, away={k: n for k, n in away.items() if k not in own}, nulls=nulls, public={k: n for k, n in own.items() if n != k[0]})
    if own:
        b = coffedit.cut(b, set(own.values()), alone=True)
    open(f'{G["out"]}/obj/{o}.obj', "wb").write(b)
    return o, len(b)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "cut", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--pdb", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    pe, ctx = G["pe"], mp.get_context("fork")
    paths = open(f"{a.cut}/objs.txt").read().split()
    G["path"], G["out"] = {os.path.basename(p)[:-4]: p for p in paths}, a.out
    start = startup(pe)
    data = next(s for s in pe.secs if s[0] == ".data")
    ZERO = data[1] + data[3]
    END = max(s[1] + max(s[2], s[3]) for s in pe.secs)
    with ctx.Pool(a.jobs) as p:                          # the names of variables first: an undefined use must know them
        G["defined"] = set().union(*p.imap(names, paths, chunksize=200))
    st, ptr = {}, {}
    with ctx.Pool(a.jobs) as p:
        R = list(p.imap(scan, paths, chunksize=200))
    for o, vs, us, ps, _ in R:
        if ps:
            ptr[o] = ps
        for nm, sec, val, scl, sn, w, wr in vs:
            e = st.setdefault(nm if scl == 2 else (o, sec, val), dict(name=nm, ext=scl == 2, defs=[], at=collections.Counter(), dark=0, use=set(), most=0, who="", cut=0, wr=False, sect=0, where=collections.defaultdict(set)))
            e["defs"].append((o, sec, val, w, sn))
            e["wr"] |= wr
    for o, vs, us, ps, _ in R:
        for key, add, t, u, old in us:
            e = st.get(key if isinstance(key, str) else (o,) + key)
            if e is None:
                continue
            e["use"].add(o)
            if add is None:
                e["sect"] += 1
            elif t is None:
                e["dark"] += 1
            else:
                e["at"][t] += 1
                e["where"][t].add((o, u))
                e["cut"] += old
            if add is not None and 0 <= add < 0x20000 and o not in {d[0] for d in e["defs"]}:
                e["most"], e["who"] = max((e["most"], e["who"]), (add, o))
    W = {k: e for k, e in st.items() if e["wr"]}
    facts = D.Facts(a.pdb, None, a.root)
    at = collections.defaultdict(list)
    for k, e in W.items():
        for t in e["at"]:
            at[t].append(k)
    need = collections.defaultdict(int)                  # address -> bytes that the names nobody defines need there
    reach = collections.defaultdict(lambda: (0, ""))     # the largest offset they use, and an object that does
    for r in R:
        for x in r[4]:
            need[x[2]] = max(need[x[2]], facts.size(x[0]) or 0)
            if reach[x[2]][0] < x[1] < 0x20000:
                reach[x[2]] = x[1], r[0]
    why, go, cache, values = {}, {}, {}, []
    small = lambda k, t, w: values.extend((d[0], W[k]["name"], t, w) for d in W[k]["defs"])
    for k, e in sorted(W.items(), key=str):
        ts, sizes = sorted(e["at"]), {d[3] for d in e["defs"]}
        e["size"], e["from"] = max(sizes), "the object"
        if not ts:
            why[k] = DARK if e["dark"] or e["sect"] else NONE
            continue
        if len(ts) > 1:
            why[k] = "several retail addresses"
            continue
        t = ts[0]
        for d in e["defs"]:
            ok, rel = first_bytes(d[0], d[1], d[2], d[3], t, ZERO, cache)
            if not ok:
                values.append((d[0], e["name"], t, "first value"))
                why[k] = "another first value than retail"
            elif rel:
                why.setdefault(k, "holds an address")
        z = facts.size(e["name"]) if e["ext"] else None
        if pe.region(t) != ".data":
            why.setdefault(k, "the address is not in .data")
        elif t < ZERO < t + e["size"]:
            why.setdefault(k, "reaches from the stored into the zero part of .data")
        elif len(sizes) > 1:
            why.setdefault(k, "definitions of several sizes")
        elif z and not z <= e["size"] < z + 16:
            why.setdefault(k, "another size than in the PDB (%d, there %d)" % (e["size"], z))
        elif max(e["most"], reach[t][0]) >= e["size"] + (z == e["size"]) or need[t] >= e["size"] + 16:
            far = max((e["most"], e["who"]), reach[t])
            why.setdefault(k, "other objects use more there than its size (%d, offset %d in %s%s)" % (e["size"], *far, ", PDB size %d" % need[t] if need[t] else ""))
        elif e["sect"]:
            why.setdefault(k, "used through its section")
        elif e["dark"] and len(e["use"]) < 2 and len(at[t]) < 2:
            why.setdefault(k, WAIT)
        elif t < ZERO and any(pe.base <= (pe.u32(x) or 0) < END for x in range(t & ~3, t + e["size"], 4)):
            why.setdefault(k, "a word of retail's value lies inside the image")
        if z and z < e["size"]:
            e["size"], e["from"] = z, "PDB variable"
        if k not in why:
            go[k] = t
    for t, ks in at.items():
        zs = {W[k]["size"] for k in ks if k in go}
        if len(zs) > 1:
            for k in ks:
                if go.pop(k, None):
                    why[k] = "storages of several sizes at the address (" + ", ".join(map(str, sorted(zs))) + ")"
    for k, x in why.items():
        if x.startswith(("another size", "other objects use", "storages of")):
            small(k, next(iter(W[k]["at"])), "size: " + x)
    # storages that share bytes go together or not at all; what is known to be larger counts with that size
    span = sorted((t, t + (W[k]["size"] if k in go else max(W[k]["size"], need[t])), str(k), k) for k in W if len(W[k]["at"]) == 1 for t in W[k]["at"])
    while True:
        out, open_ = {}, []
        for x in span:
            open_ = [y for y in open_ if y[1] > x[0]]
            for y in open_:
                for p, q in ((x, y), (y, x)):
                    if p[3] in go and q[3] not in go:
                        out[p[3]] = "shares bytes with a variable that stays: " + W[q[3]]["name"]
            open_.append(x)
        if not out:
            break
        for k, r in out.items():
            del go[k]
            why[k] = r
    # sizes at one address: all storages that go must agree
    os.makedirs(f"{a.out}/obj", exist_ok=True)
    for f in os.listdir(f"{a.out}/obj"):
        os.remove(f"{a.out}/obj/{f}")
    away, nulls, new, local = collections.defaultdict(dict), collections.defaultdict(set), {}, []
    name = lambda k: k if W[k]["ext"] else L.var_name(go[k])
    for k, t in go.items():
        e = W[k]
        x = new.setdefault(name(k), dict(t=t, size=0, src=e["from"], defs=set(), use=set(), n=0))
        x["size"] = max(x["size"], e["size"])
        x["defs"] |= {d[0] for d in e["defs"]}
        x["use"] |= e["use"]
        x["n"] += 1
        if not e["ext"]:
            local.append((name(k), "%08x" % t, k[0], e["name"], k[1], k[2]))
        for d in e["defs"]:
            away[d[0]][(e["name"], d[1], d[2])] = name(k)
    seen = collections.Counter()
    for o, ps in ptr.items():
        for sec, ra, fn, t in ps:
            if t in set(start) and not seen[t]:
                seen[t] += 1
            else:
                nulls[o].add((sec, ra))
    jobs = [(o, away.get(o, {}), nulls.get(o, set())) for o in sorted(set(away) | set(nulls))]
    with ctx.Pool(a.jobs) as p:
        size = sum(n for _, n in p.imap(write, jobs, chunksize=20))
    done = {j[0] for j in jobs}
    open(f"{a.out}/objs.txt", "w").writelines((f"{a.out}/obj/{o}.obj" if o in done else q) + "\n" for o, q in G["path"].items())
    hexs = lambda ts: " ".join("%08x" % t for t in sorted(ts))
    show = lambda k: W[k]["name"] + "@" + ",".join(sorted({d[0] for d in W[k]["defs"]}))

    def table(f, head, rows):
        open(f"{a.out}/{f}", "w", encoding="utf-8").write(head.replace(" ", "\t") + "\n" + "".join("\t".join(map(str, x)) + "\n" for x in rows))
    table("vars.tsv", "name address size size_from defined_in used_in storages", [(n, "%08x" % x["t"], x["size"], x["src"], " ".join(sorted(x["defs"])), " ".join(sorted(x["use"])), x["n"])
                                                                                       for n, x in sorted(new.items(), key=lambda y: (y[1]["t"], y[0]))])
    table("local.tsv", "name address object own_name section value", sorted(local))
    table("left.tsv", "name objects addresses bytes uses_read uses_not_read reason", sorted(((W[k]["name"], ",".join(sorted({d[0] for d in W[k]["defs"]})), hexs(W[k]["at"]), W[k]["size"], sum(W[k]["at"].values()),
                                                                                             W[k]["dark"] + W[k]["sect"], r) for k, r in why.items()), key=lambda x: (x[6], x[0], x[1])))
    table("values.tsv", "object name retail_address what", sorted((o, n, "%08x" % t, w) for o, n, t, w in set(values)))
    split = {t: ks for t, ks in at.items() if len(ks) > 1}
    begin = {o: sorted(int(x, 16) for x in rs) for o, rs in G["covers"].items()}

    def rows(k, t):                                      # the rows whose code uses this storage
        return ",".join(sorted({"%08x" % begin[o][bisect.bisect_right(begin[o], u) - 1] for o, u in W[k]["where"][t]}))
    table("split.tsv", "address one_storage_in_the_build storages rows_that_use_them", [("%08x" % t, "yes" if all(k in go for k in ks) else "no", " ".join(map(show, sorted(ks, key=show))),
                                                                                         " ".join(rows(k, t) for k in sorted(ks, key=show))) for t, ks in sorted(split.items())])
    # a constructor whose pointer goes and whose variable stays
    bare = {}
    for o, zs in nulls.items():
        ob = L.Obj(open(G["path"][o], "rb").read())
        va = variables(ob)
        for sec, ra in zs:
            f = next(ob.syms[si] for x, si, _ in ob.relocs(sec) if x == ra)
            todo, seen_ = [f[1]], set()
            while todo:                                  # what it uses, through the private functions of its object
                k = todo.pop()
                if k <= 0 or k in seen_:
                    continue
                seen_.add(k)
                for _, si, _ in ob.relocs(k):
                    s = ob.syms[si]
                    if si in va:
                        key = va[si][0] if va[si][3] == 2 else (o,) + va[si][1:3]
                        if key in W and key not in go:
                            bare.setdefault(o, set()).add(va[si][0])
                    elif s[3] == 3 and s[1] > 0 and ob.secs[s[1] - 1][9] & 0x20:
                        todo.append(s[1])
    table("startup.tsv", "object pointers cut functions_cut variables_without_constructor", [(o, len(ps), len(nulls[o]), " ".join(f for s, r, f, t in ps if (s, r) in nulls[o]), " ".join(sorted(bare.get(o, ())))) for o, ps in sorted(ptr.items())])
    count = lambda x: ", ".join(f"{k} {v}" for k, v in collections.Counter(x).most_common())
    short = lambda r: re.sub(r" \(\d.*|: .*", "", r)
    print(f"writable variables {len(W)} ({sum(e['ext'] for e in W.values())} external, {sum(not e['ext'] for e in W.values())} file-local) in {len({d[0] for e in W.values() for d in e['defs']})} objects; read-only {len(st) - len(W)}, not touched")
    print(f"go to one storage: {len(go)} ({sum(W[k]['ext'] for k in go)} external, {len(local)} file-local) at {len(set(go.values()))} addresses; names for gen_data.py {len(new)}")
    print(f"stay {len(why)}: {count(map(short, why.values()))}")
    print(f"addresses with more than one storage {len(split)}: {sum(map(len, split.values()))} storages, {len({d[0] for ks in split.values() for k in ks for d in W[k]['defs']})} objects; one storage now {sum(all(k in go for k in ks) for ks in split.values())}")
    print(f"start-up pointers {sum(map(len, ptr.values()))} in {len(ptr)} objects, cut {sum(map(len, nulls.values()))} in {sum(bool(v) for v in nulls.values())}; retail's table has {len(start)} functions, "
          f"with a pointer {len(seen)}, objects with more than one pointer {sum(len(v) > 1 for v in ptr.values())}, after the cut {sum(len(v) - len(nulls.get(o, ())) > 1 for o, v in ptr.items())}")
    print(f"variables that stay and lose their constructor {sum(map(len, bare.values()))} in {len(bare)} objects; address known only from a function that gen_cut.py took out {sum(W[k]['cut'] == sum(W[k]['at'].values()) for k in go)} storages")
    print(f"objects written {len(done)} ({size >> 10} KB)")


def names(p):
    if p.endswith("/vft.obj"):
        return set()
    return {v[0] for v in variables(L.Obj(open(p, "rb").read())).values() if v[3] == 2}


if __name__ == "__main__":
    main()
