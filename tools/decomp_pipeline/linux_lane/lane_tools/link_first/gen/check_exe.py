#!/usr/bin/env python3
"""check_exe.py --built build.exe --map build.map --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs_sorted.txt of
             gen_exe.py> [--loose <vendor .obj> ...] [--gaps gaps.tsv of gen_data.py] --out <folder> [--partial] [--jobs N]
The linked exe against retail, read from the two files. Nothing of the link's play (check_link.py) is used, only the linker's map and the retail address of each proven place:
  header      machine, base, alignments, versions, subsystem, stack, heap, no relocations; the entry point is the row at retail's entry
  resources   type, name, language and bytes of each
  imports     nothing that retail does not import (an error); what retail imports and the build does not (listed); an export directory only if retail has one
  start-up    the linker's own table (___xc_a to ___xc_z) holds retail's functions in retail's order: exactly one pointer each, no other
  rows        every landed row stands in the exe, with retail's bytes outside its relocations; a library function comes from its library: its member is compared
  uses        each relocation of every proven place, where it leads in the exe and in retail. To a function: the row at retail's address, or a function that is equal to
              retail's in its bytes and in everything it uses (e.g. a destructor that the compiler writes beside a constructor, or two functions of one body). To data:
              the whole text, table or variable, from its first byte to its end, must hold what retail holds there: equal numbers, and addresses that mean the same.
              A variable that code can change must be one in both: not two for one of retail's, nor one for two.
Lists in --out: rows.tsv, uses.tsv (wrong ones), by_name.tsv (functions and data of a library that has no proof here: retail always leads to one address and the build, too), values.tsv (data whose content differs, with the first place that does): names and addresses only. --partial: an exe of
some objects, for tests: missing rows, imports and pointers are counted, no error. Exit 1 on an error.
--gaps: the words between the variables of data.obj that gen_data.py left zero because retail has an address or the data of another thing there. They are no part of the
variable before them and are passed over (counted); gap_words.py says what each of them is and which reached code could read it.
Not seen here: code and data that no proven place uses, and everything that only a running program shows."""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_exe as X
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G
Use = collections.namedtuple("Use", "retail build at place name start here")  # start, here: where the thing the use names begins, in retail and in the build


def read_map(path):
    """({(name, object): address or None if it stands there twice}, the entry point)"""
    at, entry, base = {}, None, {}
    for l in open(path, encoding="latin-1"):
        q = l.split()
        if len(q) >= 4 and re.fullmatch(r"[0-9a-f]{4}:[0-9a-f]{8}", q[0]) and re.fullmatch(r"[0-9a-f]{8}", q[2]):
            k, v = (q[1], re.sub(r"\.obj$", "", q[-1].split(":")[-1].lower())), int(q[2], 16)
            at[k] = v if at.get(k, v) == v else None
            base[q[0][:4]] = v - int(q[0][5:], 16)
        elif l.startswith(" entry point at"):
            entry = q[-1]
    return at, base[entry[:4]] + int(entry[5:], 16) if entry and entry[:4] in base else None


def raw(pe, va, rt):
    """the address a relocated field of an image leads to"""
    w = pe.u32(va)
    return None if w is None else (va + 4 + w) & 0xFFFFFFFF if rt == 0x14 else w


def image(pe, va, n):
    """n bytes of the loaded image: what the file does not have is zero"""
    b = pe.read(va, n)
    return b + bytes(n - len(b))


def bases(o, ob):
    """{section: where it stands in the build}, from the names that the map has"""
    out = {}
    for s in ob.syms.values():
        if s[1] > 0 and s[3] in (2, 3) and G["at"].get((s[0], o.lower())) is not None:
            out.setdefault(s[1], G["at"][(s[0], o.lower())] - s[2])
    return out


def things(ob, base):
    """[(address in the build, length, relocated fields, name, can code change it)] of the data"""
    out = []
    for k, b in base.items():
        sec = ob.secs[k - 1]
        if sec[9] & 0x20 or sec[0].startswith((b".debug", b".drectve")):
            continue
        cuts = {}
        for s in ob.syms.values():
            if s[1] == k and s[3] in (2, 3):
                cuts[s[2]] = min(cuts.get(s[2], "~"), s[0])
        cuts.setdefault(0, "")
        at, rel = sorted(cuts), [r[0] for r in ob.relocs(k)]
        for v, e in zip(at, at[1:] + [sec[3]]):
            if cuts[v].startswith(("??_7", "__lkvft_")):          # gen_cut.py makes the slots of a stand-in class behind retail's last one zero: no slot of a table is zero
                e = max([r + 4 for r in rel if v <= r < e], default=e)
            if e > v:
                out.append((b + v, e - v, tuple(r - v for r in rel if v <= r < e), cuts[v], bool(sec[9] & 0x80000000)))
    return out


def follow(p, given=None):
    """(object, [(row, address in the build, bytes equal)], [Use], [(retail address or None, build address, length, relocated fields)] of its code, things())
    given: ({function of a library's object: its retail address}, its bytes), for objects that hold no landed row"""
    o = os.path.basename(p)[:-4]
    ob, new, old = L.Obj(given[1] if given else open(p, "rb").read()), G["new"], G["pe"]
    base = bases(o, ob)
    if o in ("vft", "data") and not given:
        return o, [], [], [], things(ob, base)
    if given:
        ext = [s for s in ob.syms.values() if s[1] > 0 and s[4]]
        got = {(s[1], s[2]): [(min([x[2] for x in ext if x[1] == s[1] and x[2] > s[2]] + [len(ob.data(s[1]))]), given[0][s[0]], "library", s[0], None)] for s in ext if s[0] in given[0]}
        rel = {k: ob.relocs(k) for k in range(1, len(ob.secs) + 1)}
        own = {"%08x" % t for t in given[0].values()}
    else:
        got, rel = U.places(o, ob)
        own = G["covers"].get(o, ())
    rows, uses, done, code = {}, [], set(), {}
    for (sec, off), ps in got.items():
        if sec not in base:
            continue
        data = ob.data(sec)
        for end, va, kind, nm, bad in ps:
            if bad is not None:
                continue
            here, busy, fields = base[sec] + off, set(), []
            for ra, si, rt in rel[sec]:
                if off <= ra < end and rt in (6, 0x14):
                    busy |= set(range(ra - off, ra - off + 4))
                    fields.append((ra - off, rt))
                    if (sec, ra, va) not in done:
                        done.add((sec, ra, va))
                        s, add = ob.syms[si], struct.unpack_from("<i", data, ra)[0]
                        t, x = raw(old, va + ra - off, rt), raw(new, here + ra - off, rt)
                        uses.append(Use(t, x, va + ra - off, nm, ob.weak.get(si, s[0]), None if t is None else (t - add) & 0xFFFFFFFF, None if x is None else (x - add) & 0xFFFFFFFF))
                        if s[1] > 0 and x is not None and s[3] == 3:
                            base.setdefault(s[1], x - add - s[2])
            a, b = new.read(here, end - off), old.read(va, end - off)
            r = "%08x" % va
            is_code = ob.secs[sec - 1][9] & 0x20
            while is_code and len(a) == len(b) > 1 and a[-1] in (0xCC, 0x90) and len(a) - 1 not in busy:     # padding behind the function
                a, b = a[:-1], b[:-1]
            ok = len(a) == len(b) and len(a) > 0 and all(x == y or i in busy for i, (x, y) in enumerate(zip(a, b)))
            if is_code and ok:
                code[(va, here)] = (va, here, len(a), tuple(fields))
            if r in own:
                rows[r] = here, ok and rows.get(r, (0, True))[1]
    return o, [(r, *x) for r, x in rows.items()], uses, list(code.values()) + functions(ob, base), things(ob, base)


def functions(ob, base):
    """[(None, address in the build, length, relocated fields)] of all code: for functions that no proven place of this object is"""
    out = []
    for k, b in base.items():
        if ob.secs[k - 1][9] & 0x20:
            at, rel, n = sorted({s[2] for s in ob.syms.values() if s[1] == k and s[4]} | {0}), ob.relocs(k), len(ob.data(k))
            out += [(None, b + v, e - v, tuple((ra - v, rt) for ra, _, rt in rel if v <= ra < e and rt in (6, 0x14))) for v, e in zip(at, at[1:] + [n]) if e > v]
    return out


class Same:
    """do an address of retail and one of the build mean the same? Two things that refer to each other are taken as equal until something in them differs: the rounds
    begin again until no new difference is found."""

    def __init__(self, old, new, place, code, data):
        self.old, self.new, self.place = old, new, place
        self.code, self.data = {}, {}
        for c in sorted(code, key=lambda c: c[0] is None):            # the proven ones first: their length is known
            self.code.setdefault(c[1], c)
        for d in data:
            if d[1] > self.data.get(d[0], (0, 0))[1]:
                self.data[d[0]] = d
        self.starts = sorted(self.data)
        self.sure = sorted((c[1], c[0], c[2]) for c in code if c[0] is not None)
        self.no, self.seen, self.first, self.gap, self.passed = set(), set(), {}, set(), set()

    def thing(self, x):
        i = bisect.bisect_right(self.starts, x) - 1
        d = self.data[self.starts[i]] if i >= 0 else None
        return d if d and x < d[0] + d[1] else None

    def jump(self, pe, va):
        """the import that a jump at va leads to"""
        return pe.iat.get(pe.u32(va + 2)) if pe.read(va, 2) == b"\xff\x25" else None

    def address(self, p, q):
        """True, False, or None when nothing is known about the place in the build"""
        old, new = self.old, self.new
        if p in old.iat or q in new.iat:
            return old.iat.get(p) == new.iat.get(q)
        a, b = old.region(p), new.region(q)
        if a is None or b is None:
            return p == q
        if b == ".text" and a != ".text":
            return False
        if b == ".text":
            if self.place.get(p) == q:
                return True
            i = bisect.bisect_right(self.sure, (q, 1 << 32)) - 1
            if i >= 0 and self.sure[i][0] < q < self.sure[i][0] + self.sure[i][2] and p - self.sure[i][1] == q - self.sure[i][0]:
                return True                              # a label at the same place of the same function, for a jump table
            j, k = self.jump(old, p), self.jump(new, q)
            if j or k:
                return j == k
            return self.body(p, q, self.code[q][2], [f[0] for f in self.code[q][3]], dict(self.code[q][3])) if q in self.code else None
        d = self.thing(q)
        if not d:
            return None
        r = self.whole((p - (q - d[0])) & 0xFFFFFFFF, d)
        if not r and q != d[0]:                          # a text inside a larger piece without a name of its own
            t = image(new, q, 512).split(b"\0")[0]
            r = len(t) > 1 and all(9 <= c < 127 for c in t) and image(old, p, len(t) + 1) == t + b"\0"
        return r

    def whole(self, p, d):
        return self.body(p, d[0], d[1], d[2], {})

    def body(self, p, q, n, fields, kind):
        if (p, q) in self.no:
            return False
        if (p, q) in self.seen:
            return True
        self.seen.add((p, q))
        a, b = bytearray(image(self.old, p, n)), bytearray(image(self.new, q, n))
        why = None
        for f in range(-p % 4, n - 3, 4) if self.gap else ():
            if p + f in self.gap and not any(b[f:f + 4]):
                a[f:f + 4] = bytes(4)
                self.passed.add(p + f)
        for f in fields:
            t, x = raw(self.old, p + f, kind.get(f, 6)), raw(self.new, q + f, kind.get(f, 6))
            a[f:f + 4] = b[f:f + 4] = bytes(min(4, n - f))
            if why is None and self.address(t, x) is False:
                why = f, "address", t, x
        if a != b:
            i = next(i for i in range(n) if a[i] != b[i])
            if why is None or i < why[0]:
                w = struct.unpack("<I", image(self.old, p + (i & ~3), 4))[0]
                y = struct.unpack("<I", image(self.new, q + (i & ~3), 4))[0]
                why = i, "empty, retail has an address" if not y and self.old.region(w) else "number", w, y
        if why:
            self.no.add((p, q))
            self.first[(p, q)] = why
            return False
        return True


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("built", "map", "exe", "root", "rows", "self", "objdir", "objs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--gaps")
    ap.add_argument("--partial", action="store_true")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    os.makedirs(a.out, exist_ok=True)
    sys.setrecursionlimit(100000)
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    old, new, errors = G["pe"], L.PE(a.built), []
    G["new"] = new
    G["at"], entry = read_map(a.map)
    name = collections.defaultdict(set)
    for k, v in G["at"].items():
        if v is not None:
            name[v].add(k)
    say = lambda x: " ".join(sorted(m for m, _ in name[x]))[:100]
    # header
    h, k = X.header(a.exe), X.header(a.built)
    errors += [f"header: {f} is {k[f]}, retail has {h[f]}" for f in h if f != "entry" and h[f] != k[f]]
    # rows, uses, data
    place, uses, bad, code, data = {}, [], set(), [], []

    def take(o, rs, us, cs, ds):
        for r, va, ok in rs:
            place[int(r, 16)] = va
            if not ok:
                bad.add(r)
                errors.append(f"row {r} in {o}: other bytes than retail")
        uses.extend((o, u) for u in us)
        code.extend(cs)
        data.extend(ds)
    with mp.get_context("fork").Pool(a.jobs) as p:
        for x in p.imap(follow, open(a.objs).read().split(), chunksize=100):
            take(*x)
    want = {int(r, 16) for rs in G["covers"].values() for r in rs}
    lib = collections.defaultdict(dict)                  # library functions: from the member of the library, or the vendor object
    for t, c in L.library_claims(a.root).items():
        if t not in place:
            lib[(c["lib"], c["member"])][c["symbol"]] = t
    stem = lambda x: re.split(r"[/\\]", x)[-1].rsplit(".", 1)[0].lower()
    import coff_lib
    n_lib = 0
    for (l, m), fs in sorted(lib.items()):
        path = os.path.join(os.environ.get("FABLE_VS2003_LIB", ""), l)
        body = [open(p, "rb").read() for p in a.loose if stem(p) == stem(m)] or ([x.data for x in coff_lib.Archive(path).members if x.name == m] if l and os.path.isfile(path) else [])
        if body and any((n, stem(m)) in G["at"] for n in fs):
            x = follow(stem(m) + ".obj", (fs, body[0]))
            n_lib += len(x[1])
            take(*x)
    lost = sorted(want - set(place))
    if lost and not a.partial:
        errors += [f"row {t:08x} is not in the exe, or not found" for t in lost]
    with open(f"{a.out}/rows.tsv", "w", encoding="utf-8") as f:
        f.write("row\tbuild_address\tresult\n")
        f.writelines(f"{t:08x}\t{place.get(t, 0):08x}\t{'missing' if t not in place else 'other bytes' if '%08x' % t in bad else 'equal'}\n" for t in sorted(want))
    e, start = old.base + h["entry"], new.base + k["entry"]
    if entry != start:
        errors.append(f"entry point {start:08x}: the linker's map says {entry or 0:08x}")
    if place.get(e) != start:
        errors.append(f"entry point {start:08x}: not the row {e:08x}")
    print(f"header {len(h) - 1} fields, different {sum(h[f] != k[f] for f in h if f != 'entry')}; the entry point is row {e:08x}: {'yes' if place.get(e) == start else 'no'}")
    for nm, pe in (("retail", old), ("build", new)):
        print(f"sections of {nm}: " + ", ".join(f"{s[0]} {s[1]:08x} {s[2]} bytes, in the file {s[3]}" for s in pe.secs) + f"; file {len(pe.b)} bytes")
    # resources, imports
    r, s = X.resources(old), X.resources(new)
    if r != s:
        errors.insert(0, f"resources: {len(set(r) - set(s))} of retail missing or changed, {len(set(s) - set(r))} others")
    if bool(old.dirs[0][1]) != bool(new.dirs[0][1]):
        errors.append(f"export directory: {new.dirs[0][1]} bytes, retail {old.dirs[0][1]}")
    slots = lambda pe: {(d.lower(), n) for d, n in pe.iat.values()}
    more, less = slots(new) - slots(old), slots(old) - slots(new)
    errors += [f"import that retail does not have: {d} {n}" for d, n in sorted(more, key=str)]
    print(f"resources {len(s)} of {len(r)}; imports {len(slots(new))} from {len(new.imports)} DLLs, retail {len(slots(old))} from {len(old.imports)}; not in retail {len(more)}, not in the build {len(less)}" +
          "".join(f"\n  not in the build: {d} {n}" for d, n in sorted(less, key=str)))
    # start-up
    table, back = V.startup(old), {v: t for t, v in place.items()}
    ends = [next((v for (n, _), v in G["at"].items() if n == x), None) for x in ("___xc_a", "___xc_z")]
    mine = [w for w in struct.unpack(f"<{(ends[1] - ends[0]) // 4}I", new.read(ends[0], ends[1] - ends[0])) if w] if all(ends) else V.startup(new)
    cookie = {v for v, ks in name.items() if any("security_init_cookie" in n for n, _ in ks)}
    said = [back.get(v, table[0] if v in cookie else None) for v in mine]
    errors += [f"start-up pointer to {v:08x} ({' '.join(sorted(n + ' in ' + o for n, o in name[v]))[:80]}): none of retail's" for v, t in zip(mine, said) if t not in set(table)]
    seq = [table.index(t) for t in said if t in set(table)]
    x = next((x for x in zip(seq, seq[1:]) if x[1] <= x[0]), None)
    if x:
        errors.append(f"start-up order: {table[x[1]]:08x} comes after {table[x[0]]:08x}")
    if len(set(seq)) < len(table) and not a.partial:
        errors.append(f"start-up functions missing: {len(table) - len(set(seq))}, first {next(t for i, t in enumerate(table) if i not in set(seq)):08x}")
    print(f"start-up pointers {len(mine)}, retail {len(table)}; in retail's order: {'no' if x else 'yes'}")
    # uses
    eq = Same(old, new, place, code, data)
    for l in open(a.gaps, encoding="utf-8").read().splitlines()[1:] if a.gaps else ():
        eq.gap.update(range(int(l.split("\t")[0], 16), int(l.split("\t")[0], 16) + 4 * int(l.split("\t")[1]), 4))
    hole = {new.base, 0}                                 # what /FORCE leaves of a name that nobody defines
    twofold = lambda: collections.defaultdict(lambda: collections.defaultdict(list))
    while True:                                          # until no new difference turns up
        before, eq.seen = len(eq.no), set()
        n, lines, one, two, only = collections.Counter(), [], twofold(), twofold(), twofold()
        sure = collections.defaultdict(set)
        for o, u in uses:
            t, x = u.retail, u.build
            if t is None or old.region(t) is None and old.region(u.start) is None:
                n["no address in retail" + ("" if t == x else ", another number")] += 1
                if t != x:
                    lines.append((o, u, "number"))
            elif x in hole or new.region(x) is None and new.region(u.here) is None:
                n["open"] += 1
            elif old.region(t) == ".text" and new.region(x) == ".text" or t in old.iat or x in new.iat:
                r = eq.address(t, x)
                r = False if r is None and t in place else r              # retail's function stands elsewhere, and what is here is unknown
                what = "import" if t in old.iat else "row" if t in want else "code"
                if r is None:                            # a function of a library without a row: at least always the same one
                    only[t][x].append((o, u))
                    what += ", known only by its name"
                else:
                    what += ", right" if place.get(t) == x or r and what == "import" else ", equal code" if r else ", wrong"
                    if not r:
                        lines.append((o, u, what))
                n[what] += 1
            else:
                d = eq.data.get(u.here) or eq.thing(u.here)
                if not d:                                # data of a library, or the end of the last thing of a section
                    only[u.start][u.here].append((o, u))
                    n["data without a length"] += 1
                    continue
                p = (u.start - (u.here - d[0])) & 0xFFFFFFFF
                r = eq.whole(p, d)
                sure[u.start].add(u.here)
                if d[4]:
                    one[p][d[0]].append((o, u))
                    two[d[0]][p].append((o, u))
                n["data, equal" if r else "data, differs"] += 1
                if not r:
                    lines.append((o, u, "content"))
        if len(eq.no) == before:
            break
    with open(f"{a.out}/by_name.tsv", "w", encoding="utf-8") as f:
        f.write("retail_address\tbuild_address\tuses\tname\tretail_bytes\tbuild_bytes\n")
        for t, xs in sorted(only.items()):
            for x, us in xs.items():
                nm, p, q = us[0][1].name, "", ""
                if old.region(t) != ".text":             # a library's data: a GUID has 16 bytes, the others that a row uses are words
                    size = 16 if nm.startswith(("_IID_", "_CLSID_", "_GUID_")) else 4
                    p, q = image(old, t, size), image(new, x, size)
                    if p != q:
                        errors.append(f"library data {nm} at {t:08x}: retail {p.hex()}, build {q.hex()}")
                    n["library data, equal" if p == q else "library data, differs"] += 1
                    p, q = p.hex(), q.hex()
                f.write(f"{t:08x}\t{x:08x}\t{len(us)}\t{nm}\t{p}\t{q}\n")
    writable = lambda t: old.region(t) not in (".rdata", ".text")
    for what, table_ in (("several places in the build", only), ("one variable of retail is several", {t: v for t, v in one.items() if writable(t)}),
                         ("several variables of retail are one", {x: v for x, v in two.items() if any(map(writable, v))})):
        lines += [(o, u, what) for v in table_.values() if len(v) > 1 for us in v.values() for o, u in us]
    lines += [(o, u, "another place than its other uses") for t, xs in only.items() if t in sure for x, us in xs.items() if x not in sure[t] for o, u in us]
    if n["open"] and not a.partial:
        errors.append(f"uses of names that nobody defines: {n['open']}")
    lines = sorted(set(lines), key=lambda l: (l[2], l[1].retail or 0, l[0], l[1].at))
    errors += [f"{what}: {o} {u.place[:60]} at {u.at:08x}: retail leads to {u.retail or 0:08x}, the build to {u.build or 0:08x} {say(u.build)}" for o, u, what in lines if what != "content"]
    with open(f"{a.out}/uses.tsv", "w", encoding="utf-8") as f:
        f.write("what\tobject\tfunction\tuse\tretail_address\tbuild_address\tname_used\tbuild_names\n")
        f.writelines(f"{what}\t{o}\t{u.place}\t{u.at:08x}\t{u.retail or 0:08x}\t{u.build or 0:08x}\t{u.name}\t{say(u.build)}\n" for o, u, what in lines)
    print(f"uses {len(uses)}: " + ", ".join(f"{k} {v}" for k, v in sorted(n.items())))
    # contents
    c = collections.Counter()
    with open(f"{a.out}/values.tsv", "w", encoding="utf-8") as f:
        f.write("retail_address\tbuild_address\toffset\twhat\tretail_word\tbuild_word\tname\n")
        for (p, q), (i, what, v, w) in sorted(eq.first.items()):
            d = eq.data.get(q)
            what = what if d else "code"
            c[what] += 1
            f.write(f"{p:08x}\t{q:08x}\t{i:x}\t{what}\t{v:08x}\t{w:08x}\t{say(q) or d and d[3] or ''}\n")
            if d:
                errors.append(f"content at {p:08x} (build {q:08x} {say(q)}), byte {i:x}: {what}, retail {v:08x}, build {w:08x}")
    print(f"rows {len(set(place) & want)} of {len(want)} in the exe, {n_lib} functions from libraries, other bytes {len(bad)}; things compared {len(eq.seen)}, different: " + (", ".join(f"{k} {v}" for k, v in c.items()) or "none"))
    if a.gaps:
        print(f"words passed over behind variables of data.obj, zero in the build and not in retail: {len(eq.passed)}")
    for e in errors[:15]:
        print("  error:", e)
    print(f"EXE {'FAILED: ' + str(len(errors)) + ' errors' if errors else 'OK'}")
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
