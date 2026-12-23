#!/usr/bin/env python3
"""check_data.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt> --alias <alias.rsp>
                --data <data.obj> --libnames names.tsv --libs imports.rsp [--lib <library> ...] [--loose <vendor .obj> ...] --pdb <Ego_r.pdb> --pdb <FableWin.pdb> --pdb-exe <FableWin.exe>
                --out <folder> [--layouts <layouts.tsv>] [--jobs N]
Checks the data object of gen_data.py against retail. It reads data.obj, objs.txt and alias.rsp as they are on disk, never the lists of the
generator, and plays the link (check_link.py) to see which definition every name gets.
  address   every readable use of a name that ends in data.obj: retail's address minus the name's place is one number per section; the use
            (with its offset) stays inside the section and, where retail's value is not 0, off the words that are zero in the build only
            (an address that the code only compares with may be one of those)
  imports   an alias that leads to an import: its uses hold the address of that import's slot in retail
  object    a use that ends at a variable of another object: the variable has one retail address (a contradiction is an error if an alias of
            gen_data.py leads there) and retail's first value
  tables    an alias that leads to a virtual table: the table's own address (its direct uses, the list beside vft.obj, the type information) is
            the one retail holds at the uses of the alias
  double    a name of data.obj that another object defines, or that lies on a variable which another object defines; a file-local variable
            that an object keeps although data.obj has a name at that place of retail (gen_vars.py). A number in the read-only section is
            no error: the check of the bytes shows that it has retail's value, and nothing writes to it
  startup   a start-up pointer (.CRT$XC*) that does not lead to a function of retail's start-up table in the object of that row, a function of the
            table with two pointers, or one that has none although an object holds its row
  bytes     data.obj equals retail outside its relocations and the words set to zero; a relocation ends at retail's address
  words     a word whose retail value lies inside the image and that belongs to a name (from its start to its size by the PDB or the type in
            the name, at least to the last offset the code uses): it must be a relocation, or a number with retail's value, and the
            evidence for that is worked out again (decide() of gen_data.py)
  unnamed   what belongs to no name and is reached by an address: a block of --layouts must be whole, with a relocation at its address words and
            retail's value at the others; a relocation outside the blocks must be a slot of a table or the first word of an object that points at a table
  gaps      such a word that belongs to no name and to no string must be zero; a relocation to bytes without a name must find no such word up to the next name or used address
Prints one line per check and the first errors; writes errors.tsv and notes.tsv (variables of other objects with several retail addresses or another
first value, which no alias of gen_data.py leads to: object that supplies it, name, what, retail addresses, uses as object@address). Exit 1 on an error."""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_link as C
import gen_data as D
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G


def uses(p):
    """[(name, name of its default if weak, offset, retail address of the name, retail address of the use, this object)] of one object as linked"""
    o = os.path.basename(p)[:-4]
    if o in ("vft", "data"):
        return []
    ob, out = L.Obj(open(p, "rb").read()), set()
    got, rel = U.places(o, ob)
    for (sec, off), ps in got.items():
        d, code = ob.data(sec), ob.secs[sec - 1][9] & 0x20
        for end, va, kind, nm, bad in ps:
            for ra, si, rt in rel[sec] if bad is None and code else ():
                s = ob.syms[si]
                if off <= ra < end and rt == 6 and s[3] in (2, 105):
                    t = U.target(G["pe"], d, ra, rt, va + ra - off)
                    if t is not None and G["pe"].region(t) not in (None, ".text"):
                        x = ob.weak.get(si, s[0])
                        out.add((x, G["weak"].get(o, {}).get(x, ""), struct.unpack_from("<i", d, ra)[0], t, va + ra - off, o, va))
    return sorted(out)


def local(p):
    """([(object, name, size, retail address of the variable, retail address of the use)] of the writable file-local variables, start-up pointers)"""
    o = os.path.basename(p)[:-4]
    if o in ("vft", "data"):
        return [], []
    ob, out = L.Obj(open(p, "rb").read()), []
    got, rel = U.places(o, ob)
    for (sec, off), ps in got.items():
        for end, va, kind, nm, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                s = ob.syms[si]
                if off <= ra < end and rt == 6 and s[3] == 3 and s[1] > 0 and ob.secs[s[1] - 1][9] & 0x80000020 == 0x80000000:
                    t = U.target(G["pe"], ob.data(sec), ra, rt, va + ra - off)
                    if t is not None and s[0] != ob.secs[s[1] - 1][0].rstrip(b"\0").decode("latin-1"):
                        out.append((o, s[0], D.width(ob, s), t, va + ra - off))
    return out, [(o, f, t) for _, _, f, t in V.pointers(o, ob, got)]


def arguments(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "objs", "alias", "data", "libnames", "libs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--lib", action="append", default=[])
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--pdb", action="append", default=[])
    ap.add_argument("--pdb-exe")
    ap.add_argument("--vars", help="vars.tsv of gen_vars.py: sizes of the variables taken out of objects")
    ap.add_argument("--layouts", help="layouts.tsv of gen_layouts.py, as given to gen_data.py")
    ap.add_argument("--jobs", type=int, default=2)
    return ap.parse_args(argv)


def collect(a):
    """what does not depend on the data object: ({name: [objects that define it]}, first definitions, aliases inside objects, uses, PDB facts)"""
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    pe, ctx = G["pe"], mp.get_context("fork")
    G["lay"], G["tables"] = D.Layouts(a.layouts), U.rtti.stored(pe) | U.rtti.tables(pe)[1]
    paths = [p for p in open(a.objs).read().split() if os.path.basename(p) != "data.obj"]
    G["written"] = {q[0]: {int(q[1], 16)} for p in paths if os.path.basename(p) == "vft.obj"
                    for q in (l.split("\t") for l in open(os.path.dirname(p) + "/tables_written.tsv").read().splitlines()[1:])}
    G["path"] = {os.path.basename(p)[:-4]: p for p in paths}
    G["homeof"] = {r: o for o, rs in G["covers"].items() for r in rs}
    G["claims"] = {"%08x" % t: c["symbol"] for t, c in L.library_claims(a.root).items()}
    G["libs"] = {q[0] for q in (l.split("\t") for l in open(a.libnames, encoding="utf-8").read().splitlines()[1:]) if q[2] == "resolved"}
    G["slots"] = {q[0]: int(q[-1].split(" slot ")[1][:8], 16) for q in (l.split("\t") for l in open(a.libnames, encoding="utf-8").read().splitlines()[1:])
                  if q[2] == "resolved" and " slot " in q[-1]}
    G["vendor"] = {s[0] for p in a.loose for s in L.Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2}
    G["offered"] = L.lib_index(a.libs, a.lib) - G["libs"] - L.loose_names([a.data])       # what link.exe would take from a library although nobody asked
    G["weak"], defs, inner = {}, collections.defaultdict(list), []
    with ctx.Pool(a.jobs) as p:
        for path, (d, u, w, al) in zip(paths, p.imap(C.scan, paths, chunksize=200)):
            o = os.path.basename(path)[:-4]
            for nm, _, _ in d:
                defs[nm].append(o)
            if w:
                G["weak"][o] = w
            inner += al
    R = []
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(uses, paths, chunksize=200):
            R += r
    G["local"], G["pointers"] = [], []
    G["sizes"] = {q[0]: int(q[2]) for q in (l.split("\t") for l in open(a.vars, encoding="utf-8").read().split("\n")[1:] if l)} if a.vars else {}
    with ctx.Pool(a.jobs) as p:
        for x, y in p.imap(local, paths, chunksize=200):
            G["local"] += x
            G["pointers"] += y
    return defs, inner, R, D.Facts(a.pdb, a.pdb_exe, a.root)


def judge(state, data, alias):
    """(errors, counts, notes) for one data object and one alias file"""
    defs, inner, uses_, facts = state
    pe, errs, n, notes = G["pe"], [], collections.Counter(), []

    def err(kind, *x):
        errs.append((kind,) + tuple(str(y) for y in x))
    ob = L.Obj(open(data, "rb").read())
    G["al"] = dict(l.strip()[15:].split("=", 1) for l in open(alias, encoding="utf-8") if l.startswith("/ALTERNATENAME:"))
    led, led_from = set(G["al"].values()), set(G["al"])
    for x, y in inner:
        G["al"].setdefault(x, y)
    mine = {s[0]: (s[1], s[2]) for s in ob.syms.values() if s[1] > 0 and s[3] == 2}
    for nm in mine:
        if nm in defs:
            err("double", nm, "also defined in " + " ".join(defs[nm][:5]))
    G["first"] = {**{x: v[0] for x, v in defs.items()}, **{x: "data" for x in mine if x not in defs}}
    R, tables, through, far = [], collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(list)
    for x, w, add, t, u, o, start in uses_:
        by, y = C.bind(x, {x: w} if w else None)
        R.append((by or "", y, add, t, u, o, start))
        if 0 < add < 0x20000:
            far[(by or "", y)].append((add, u, start, x))
        if y.startswith("__imp_") and x in led_from:
            n["uses of an import behind an alias"] += 1
            if G["slots"].get(y) != t:
                err("imports", x, "%08x" % u, f"retail holds {t:08x}, not the slot of {y}")
        if y.startswith(("??_7", "__lkvft_")) and x == y:
            tables[y].add(t)
        elif x != y:
            through[y].add(t)
    # one distance per section: the most frequent one is taken, the others are errors
    votes = collections.defaultdict(collections.Counter)
    for by, x, add, t, u, o, _ in R:
        if by == "data":
            votes[mine[x][0]][t - mine[x][1]] += 1
    base = {k: votes[k].most_common(1)[0][0] if votes[k] else None for k in range(1, len(ob.secs) + 1)}
    for k in [k for k in base if base[k] is None]:       # only addresses in other sections lead there
        c = collections.Counter(pe.u32(base[j] + ra) - ob.syms[si][2] - struct.unpack_from("<I", ob.data(j), ra)[0]
                                for j in base if base[j] is not None and ob.secs[j - 1][9] & 0x40 for ra, si, _ in ob.relocs(j) if ob.syms[si][1] == k)
        base[k] = c.most_common(1)[0][0] if c else None
    if None in base.values():
        sys.exit("a section of the data object without a readable use")
    size = {k: ob.secs[k - 1][3] for k in base}
    body = {k: ob.data(k) if ob.secs[k - 1][9] & 0x40 else b"" for k in base}
    rels = {k: {ra: si for ra, si, rt in ob.relocs(k)} for k in base}
    word = lambda k, w: struct.unpack_from("<I", body[k], w)[0]
    end_, most, read, at = collections.defaultdict(list), collections.defaultdict(int), collections.defaultdict(set), collections.defaultdict(set)
    for by, x, add, t, u, o, start in R:
        if by != "data":
            at[(by, x)].add(t)
            continue
        k, v = mine[x]
        read[x].add(o)
        n["uses"] += 1
        n["of them before the name or 128 KB behind it"] += not 0 <= add < 0x20000
        w = (v + add) & ~3
        if t - v != base[k]:
            err("address", x, "%08x" % u, "retail %08x, in the build %08x" % (t, base[k] + v))
        elif not 0 <= v + add < size[k]:
            err("address", x, "%08x" % u, "offset %x leaves the section" % add)
        elif body[k] and word(k, w) == 0 and w not in rels[k] and pe.u32(base[k] + w):
            if D.compares(pe, start, u):
                n["comparisons with an address that is no value of the name"] += 1
            else:
                err("address", x, "%08x" % u, "offset %x is zero in the build, not in retail" % add)
        if 0 <= add < 0x20000:
            most[x] = max(most[x], add)
            end_[x].append((add, start, u))
    n["names without a readable use"] = len(set(mine) - set(read))
    for x, ts in through.items():
        if x in led and x.startswith(("??_7", "__lkvft_")):
            own_ = tables[x] or G["written"].get(x) or {G["rtti"].get(U.rtti.expand(x))} - {None}
            n["tables behind an alias"] += 1
            if not own_:
                err("tables", x, "no address of its own")
            elif own_ != ts:
                err("tables", x, "retail " + " ".join("%08x" % t for t in sorted(own_)) + ", through the alias " + " ".join("%08x" % t for t in sorted(ts)))
    # variables of other objects
    own, cache = [], {}
    for (o, x), ts in sorted(at.items()):
        if o in ("", "library") or x.startswith(("??_7", "??_C@")):
            continue
        b = cache[o] = cache.get(o) or L.Obj(open(G["path"][o], "rb").read())
        s = next(s for s in b.syms.values() if s[0] == x and s[3] == 2 and (s[1] > 0 or s[2]))
        if s[1] > 0 and b.secs[s[1] - 1][9] & 0x20:
            continue
        n["object variables"] += 1
        w = D.width(b, s)
        own += [(y, y + w, x) for y in ts]
        over = [y for y in far[(o, x)] if y[0] >= w > 0 and not D.taken(pe, y[2], y[1])]
        for add, u, start, y in over:                    # through an alias of gen_data.py: its mistake; by the variable's own name: the row declares it too small
            if y != x:
                err("object", y, "%08x" % u, f"reads or writes at offset {add:x} of {x}, which has {w} bytes")
        if over:
            n["object variables smaller than what the code uses"] += 1
            notes.append((o, x, f"{w} bytes, used to offset {max(over)[0]:x}", " ".join("%08x" % y for y in sorted(ts)), " ".join("%08x" % y[1] for y in sorted(over)[-4:])))
        d = b.data(s[1])[s[2]:s[2] + w] if s[1] > 0 and b.secs[s[1] - 1][9] & 0x40 else b"\0" * w
        m = {i for ra, _, rt in (b.relocs(s[1]) if s[1] > 0 else ()) for i in range(ra - s[2], ra - s[2] + 4)}
        differ = [y for y in sorted(ts) if any(i not in m and (pe.read(y + i, 1) or b"\0")[0] != d[i] for i in range(w))]
        if D.CONSTANT.match(x):                          # read only and named after its value: only the value counts
            n["compiler constants with several retail addresses"] += len(ts) > 1
            ts = set(differ or ts)
        bad = "another first value than retail" if differ and (len(ts) == 1 or D.CONSTANT.match(x)) else "several retail addresses" if len(ts) > 1 and not D.CONSTANT.match(x) else ""
        if bad:
            n["object variables with " + bad] += 1
            who = sorted({"%s@%08x" % (z, u) for by, y, add, t, u, z, _ in R if (by, y) == (o, x) and t in ts})
            notes.append((o, x, bad, " ".join("%08x" % y for y in sorted(ts)), " ".join(who)))
            if x in led and (not D.CONSTANT.match(x) or ts & through[x]):
                err("object", x, o, bad + " " + " ".join("%08x" % y for y in sorted(ts)))
    own.sort()
    for x, (k, v) in mine.items():
        i = bisect.bisect_right(own, (base[k] + v, 1 << 40, "")) - 1
        if i >= 0 and own[i][0] <= base[k] + v < own[i][1]:
            if not ob.secs[k - 1][9] & 0x80000000 and D.named_type(x)[0] == "number" and body[k]:
                n["read-only numbers that an object holds under another name"] += 1
                continue
            err("double", x, "%08x lies on %s of an object" % (base[k] + v, own[i][2]))
    table, lead = V.startup(pe), collections.Counter(t for _, _, t in G["pointers"])
    n["start-up pointers"] = len(G["pointers"])
    for o, f, t in G["pointers"]:
        if t not in table:
            err("startup", o, f + " is not a function of retail's table")
    for t in table:
        if lead[t] > 1 or not lead[t] and G["homeof"].get("%08x" % t) in G["path"]:
            err("startup", "%08x" % t, f"{lead[t]} pointers")
    # which words belong to which name, and what they must be
    lay, points = G["lay"], {}                           # points: bytes of a class that the rows declare as nothing but pointers
    for y, (_, _, x, what) in lay.at.items():
        if what == "guid" and x in mine and base[mine[x][0]] + mine[x][1] != y:
            err("address", x, "%08x" % y, "the vendor object uses it there")
    member, form, known, raw, same = collections.defaultdict(list), {}, {}, {}, collections.defaultdict(int)
    for x, at_ in mine.items():
        same[at_] = max(same[at_], facts.size(x) or 0)
    for x, (k, v) in mine.items():
        form[x] = facts.form(x, most[x], read[x])
        ty, z = D.named_type(x)
        cls = {p.classes[z] for p in facts.pdbs if z in p.classes} if ty == "class" else set()
        end = min([base[k] + y for kk, y in mine.values() if kk == k and y > v] + [base[k] + size[k]])
        if body[k] and not facts.size(x):
            raw[x] = D.vertex_table(pe, x, base[k] + v, end) or D.plain_bytes(pe, facts.bytes_class(x, read[x]), base[k] + v, end - base[k] - v)
        inlay = lay.at.get(base[k] + v)
        points[x] = 0 if inlay or facts.size(x) else facts.pointers_only(x, read[x])
        known[x] = (inlay[0] if inlay else 0) or facts.size(x) or raw.get(x) or (z if ty == "number" else 0) or (min(cls) if cls else 0) or same[(k, v)] or (4 if form[x] == "pointer" else 0) or points[x] or facts.declared(x, read[x])
        if body[k] and most[x] >= known[x]:              # behind the end: only what the code does not just compare with
            most[x] = next((add for add, start, u in sorted(end_[x], reverse=True) if add < known[x] or not D.compares(pe, start, u)), 0)
        for w in range(v & ~3, v + max(known[x], most[x] + 1), 4) if body[k] else ():
            member[(k, w)].append(x)
    n["file-local variables that objects keep"] = len({x[:2] + (x[3],) for x in G["local"]})
    reach = sorted((base[k] + v, base[k] + v + max(known[x], G["sizes"].get(x, 0), 1), x) for x, (k, v) in mine.items())
    for o, x, w, t, u in sorted(set(G["local"])):
        for lo, hi, y in reach[:bisect.bisect_left(reach, (t + w,))]:
            if hi > t:
                err("double", y, f"{o} keeps {x} of its own at {t:08x}")

    def proof(k, w):
        """what the evidence says about a word: {True}, {False}, or something else"""
        ns = member[(k, w)]
        ns = [x for x in ns if facts.size(x)] or ns if len(ns) > 1 else ns
        if lay.word(base[k] + w):
            return {lay.word(base[k] + w)[0]}
        if any(points[x] and w - mine[x][1] < points[x] for x in ns):
            return {True}
        if any(raw.get(x) for x in ns):                  # a vertex table, or a class of plain bytes
            return {False}
        return {D.decide(x, w - mine[x][1], facts, form[x], w - mine[x][1] < max(known[x], most[x] + 1), pe.read(base[k] + w, 4))[0] for x in ns} - {None}
    # data without a name: the blocks of --layouts that something leads to, tables, objects
    lead_to = {ob.syms[si][2] + word(k, ra) + base[ob.syms[si][1]] for k in base for ra, si in rels[k].items() if ob.syms[si][1] > 0}
    need = {lay.holds(t) for t in lead_to} - {None}
    code = lambda w: any(base[k] <= w < base[k] + size[k] and w - base[k] in rels[k] for k in base) and pe.region(pe.u32(w)) == ".text"

    def unnamed(k, ra):
        """a relocation that belongs to no name: an address word of a block, a slot of a table that something leads to, or the table of an object"""
        w = base[k] + ra
        if lay.word(w):
            return lay.word(w)[0] and lay.holds(w) in need
        if pe.region(pe.u32(w)) != ".text":
            return w in lead_to and pe.u32(w) in G["tables"]
        while w not in lead_to and w not in G["tables"] and code(w - 4):
            w -= 4
        return w in lead_to
    for x in sorted(need):
        k = next((k for k in base if base[k] <= x and x + lay.at[x][0] <= base[k] + size[k]), None)
        n["blocks without a name of vendor data"] += 1
        for w in range(x & ~3, x + lay.at[x][0], 4) if k else ():
            if lay.word(w)[0] != (w - base[k] in rels[k]) or not lay.word(w)[0] and word(k, w - base[k]) != pe.u32(w):
                err("words", "%08x" % w, f"not as the vendor's {lay.at[x][2]} has it")
        if not k:
            err("bytes", "%08x" % x, f"{lay.at[x][2]} is not whole in the build")
    strings, TOP = set(), max(s[1] + max(s[2], s[3]) for s in pe.secs)
    seen_at = sorted({x[3] for x in uses_} | {base[k] + v for k, v in mine.values()} | lead_to | {y - 4 for y in U.rtti.tables(pe)[1]} | U.rtti.descriptors(pe))
    for k in base:
        for ra, si in rels[k].items():
            s, add, v = ob.syms[si], word(k, ra), pe.u32(base[k] + ra)
            n["relocations"] += 1
            if s[1] > 0:
                t = base[s[1]] + s[2] + add
                if s[3] == 3 and lay.holds(t) is None:   # section + addend: a string
                    j = add
                    while body[s[1]] and j < size[s[1]] and body[s[1]][j]:
                        j += 1 if body[s[1]][add + 1:add + 2] != b"\0" else 2
                    i = bisect.bisect_right(seen_at, t)
                    if j > add and all(32 <= c < 127 or c in (0, 9, 10, 13) for c in body[s[1]][add:j]):
                        strings.update((s[1], w) for w in range(add & ~3, j + 2, 4))
                    else:                                # bytes without a name
                        n["relocations to bytes without a name"] += 1
                        for w in range(t & ~3, min(seen_at[i] if i < len(seen_at) else t + 4, base[s[1]] + size[s[1]]), 4):
                            if w - base[s[1]] not in rels[s[1]] and pe.base <= (pe.u32(w) or 0) < TOP:
                                err("words", "%08x" % (base[k] + ra), f"leads to bytes with an address at {w:08x}")
                                break
            else:
                by, x = C.bind(s[0])
                y = (v - add) & 0xFFFFFFFF
                r = "%08x" % y
                good = by == "library" and x == G["claims"].get(r) or by and by == G["homeof"].get(r) and L.blank(x) == L.blank(G["self"].get(r, "")) or at.get((by, x)) == {y}
                t = v if good else None
            if t != v:
                err("bytes", "%08x" % (base[k] + ra), f"the relocation to {s[0]}+{add:x} does not end where retail's does")
            if (k, ra) not in member and unnamed(k, ra):
                n["relocations in data without a name"] += 1
            elif (k, ra) not in member:                  # behind the proven part of a name: an unbroken row of addresses in a table of pointers
                n["relocations behind the last offset the code uses"] += 1
                ns = [x for x, (kk, y) in mine.items() if kk == k and y <= ra]
                y = max((mine[x][1] for x in ns), default=0)
                if not any(mine[x][1] == y and D.named_type(x)[0] == "pointer" for x in ns) or \
                        any(w not in rels[k] for w in range(y, ra, 4)) or s[3] == 3 and pe.read(v - 1, 1) != b"\0" and pe.read(v, 1) != b"\0":
                    err("words", "%08x" % (base[k] + ra), "an address in the build that belongs to no name")
            if (k, ra) in member and proof(k, ra) != {True}:
                err("words", "%08x" % (base[k] + ra), member[(k, ra)][0], "an address in the build, not proven to be one")
    END = max(s[1] + max(s[2], s[3]) for s in pe.secs)
    for k in base:
        r = pe.read(base[k], len(body[k])) if body[k] else b""
        if len(r) != len(body[k]):
            err("bytes", "section %d" % k, "retail has no bytes for it")
            continue
        for w in range(0, len(r) - 3, 4):
            v, x = struct.unpack_from("<I", r, w)[0], word(k, w)
            if w in rels[k]:
                continue
            if pe.base <= v < END and (k, w) in member:
                n["number words"] += 1
                if proof(k, w) != {False}:
                    err("words", "%08x" % (base[k] + w), member[(k, w)][0], "a number in the build, not proven to be one" if x else "zero in the build, not in retail")
                    continue
                if not x:
                    err("words", "%08x" % (base[k] + w), member[(k, w)][0], "zero in the build, not in retail")
                    continue
            elif pe.base <= v < END and lay.holds(base[k] + w) in need and lay.word(base[k] + w)[0] is False:
                n["number words"] += 1
            elif pe.base <= v < END and (k, w) not in strings:
                n["gap words that are zero"] += 1
                if x:
                    err("gaps", "%08x" % (base[k] + w), "a value inside the image that belongs to no name")
                continue
            if x != v:
                err("bytes", "%08x" % (base[k] + w), "differs from retail")
    print(f"names {len(mine)} in {len(base)} sections; " + ", ".join(f"{k} {v}" for k, v in n.items()))
    return errs, notes


def main():
    a = arguments(None)
    errs, notes = judge(collect(a), a.data, a.alias)
    os.makedirs(a.out, exist_ok=True)
    for f, x in (("errors.tsv", errs), ("notes.tsv", notes)):
        open(f"{a.out}/{f}", "w", encoding="utf-8").writelines("\t".join(y) + "\n" for y in x)
    c = collections.Counter(x[0] for x in errs)
    print("errors: " + ", ".join(f"{k} {c[k]}" for k in ("address", "imports", "object", "tables", "double", "startup", "bytes", "words", "gaps")))
    for x in errs[:8]:
        print("  ", *x)
    print("CHECK " + ("FAILED" if errs else "OK"))
    return 1 if errs else 0


if __name__ == "__main__":
    sys.exit(main())
