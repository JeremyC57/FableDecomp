#!/usr/bin/env python3
"""gen_cut.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <objects> --coff coff.tsv --alias <alias folder>
              --vft <census folder> --libnames names.tsv --libs imports.rsp [--lib <library> ...] --dropped dropped.txt [--loose <vendor .obj> ...] [--pdb <file.pdb> ...] --out <dir>
              [--only <objects.txt>] [--jobs N]
Rows that share a name, and names without a home whose copies differ, are handled here too, in the build copies only.
A name that has a home keeps only the home's definition, so that the order of the objects does not matter for it. Of names without a
home the first copy counts, as before, if all copies are equal; if they differ, each object keeps its own (see below). Build-only: objects are copied, never changed in place, and
the tables are read from the user's exe.

The rule: an object keeps a function or a virtual table only if it is the home of that name, or if no object is its home.
  function  the home is the object of the landed row whose self name it is. A name that is no self name but stands, at every readable
            use, for the address of one landed row (gen_alias.py --defined) has its home there too: every copy goes, the name becomes an
            alias of the row's name.
  table     the home is the first object whose copy equals retail's table (vft_census.py). When no copy is right, every copy goes and the
            table is written from the exe (vft.obj), its slots pointing at the landed rows.
A table is written only when each slot can be named (one landed row, or a library function of the link) and a second fact fixes its end:
  table    retail has another known table there         locator  retail's word there is the type locator of the next table
  datum    verified code refers to the address behind the last slot, and to none inside the table. A reference inside means that the table ends
           there, if a text starts at that place (its first letters can look like the address of a row)
  store    retail stores the table's address into an object, and the next address it stores that way is the end or the locator word
           before it (rtti.stored: true for every table with type information, and for no word inside one)
  store<   as store, but the next stored address lies further on: the words from the end to there are no code addresses (text, zeros),
           so the only thing left open is ruled out, a second table that follows directly
  pdb      every given PDB that has the class gives its main table this number of slots (pdbslots.py)
The others keep their object copies and go to tables_open.tsv with the reason. Where retail has a type locator before a table, the word
before it is reserved (zero): in vft.obj and in the home copies. Known difference: no object has type locators.

Rows that share their self name (253 names): the definition in each home gets a name made from its address (`__lkfn_<address>`). A use goes to
such a row, or to the row with a name of its own, only if its retail address can be read, one relocation at a time: one object can mean
two rows by one name. Nobody defines the shared name afterwards, so a use that cannot be read stays open.
Every other readable use is bound the same way when its name means something else than the row at its retail address (own copies with retail's
bytes stay): the use goes to that row. A row whose name is not external in its object gets the name made from its address there, too.
A table name that means several tables of retail is bound per store: to the settled table at that address, or to one written from the exe
as `__lkvft_<address>`; so is a table without a name that a data name of the rows stands for.
Functions without a home whose copies differ (in bytes, in what they call, or because they call such a function) become private: storage class 3,
as cl compiles a static function. Uses in objects that have no copy are open then (private.tsv). Tables are not touched.
Functions without a home whose copies are all equal, but of which an object holds one as `no duplicates` (written outside a class, so not inline):
link.exe refuses the second one (LNK2005). Every copy gets the selection `any`, as an inline function has it (duplicates.tsv).
A function that an object defines and an import library too (`X` beside `__imp_X`) is refused the same way and becomes private. A use of a name that a library has and names.tsv
does not list goes to the row at its retail address: an alias would have no effect, link.exe takes the library's function.
Every use of a copy that is taken out for an alias is written over to the home's name, so that nothing but the home can answer it. At the end the finished objects are read again, and
each such use is followed as link.exe does it: one that does not end at the home is an error (stray.tsv).
An object that orders an export (dllexport) loses the order when retail exports nothing (exports.tsv).

Writes cut.tsv (object, name, kind, home), obj/ (the changed objects), vft.obj, alias.rsp, objs.txt (every object of the link, in order),
tables_written.tsv, tables_open.tsv, tables_norightcopy.tsv (every table that no object has right, for repairing the rows: the object
that comes closest and its first wrong slot; names and addresses only, so it can be committed), shared.tsv (names that several rows claim), moved.tsv (every use of
such a name: where it goes, or why it stays open), private.tsv (the private functions: copies, why, objects that need one and have none),
exports.tsv, duplicates.tsv (functions with equal copies that link.exe would refuse: copies, the objects that hold one as `no duplicates`)."""
import argparse
import bisect
import collections
import hashlib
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


def digest(o):
    """({external function without a home that has several copies: (hash of its bytes and of what it refers to, functions it refers to)}, moves())
    What it refers to is taken after the move: equal copies can mean different rows by a shared name, or only one of them can be read."""
    ob, out = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read()), {}
    mv = moves(o, ob)
    goes = {x[:2]: x[2] for x in mv}
    lead = {s[1]: s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and s[0] in G["several"]}
    for k, n in lead.items():
        d, to, calls = bytearray(ob.data(k)), [], set()
        for ra, si, rt in ob.relocs(k):
            s = ob.syms[si]
            x = ob.weak.get(si, s[0])
            x = s[0] if x not in G["code"] else x        # a weak name that nobody defines means its default
            to.append((ra, rt, "$" if s[3] == 3 and (x.startswith("$") or x == ob.secs[s[1] - 1][0].rstrip(b"\0").decode("latin-1")) else goes.get((k, ra)) or L.blank(G["alias"].get(x, x))))
            calls.add(x)
        out[n] = (hashlib.md5(bytes(d) + repr(to).encode()).digest(), calls & G["several"])
    return o, out, mv


def other(o, ob, got, ps, k, ra, s, rt, n, covers):
    """(name, retail address, what) when the use at (k, ra) has one retail address and its name does not mean that place in the link"""
    ts = {U.target(G["pe"], ob.data(k), ra, rt, va + ra - off) for off, end, va in ps if off <= ra < end}
    if len(ts) != 1 or None in ts:
        return None
    t = next(iter(ts))
    if n in G["split"]:                                  # a class table's name that means several tables
        return (L.vft_name(t), "%08x" % t, "table of several addresses") if rt == 6 else None
    if G["pe"].region(t) != ".text" or s[3] == 3 and (s[0] == ob.secs[s[1] - 1][0].rstrip(b"\0").decode("latin-1") or not s[4]):
        return None
    r = "%08x" % t
    goal = G["to"].get(r)
    if not goal or r in covers and s[1] > 0 and L.blank(s[0]) == L.blank(G["self"].get(r, "")) or s[3] != 3 and (goal == n or goal == G["alias"].get(n) and n not in G["offered"]):
        return None
    if s[1] > 0 and (s[3] == 3 or n not in G["home"] and n not in G["alias"]) and any(x[1] == t and x[4] is None for x in got.get((s[1], s[2]), ())):
        return None                                      # the object's own copy has retail's bytes
    return goal, r, "row at the use's own address"


def moves(o, ob):
    """[(section, offset, name it goes to, name in the object, retail address, what)] for every use of a name that several rows claim, and
    for every use whose name means something else in the link than the row at the use's own retail address"""
    got, rel = U.places(o, ob)
    pe, out, here = G["pe"], [], G["shared"]
    covers = G["covers"].get(o, ())
    mine = {s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2}
    for nm, sec, val, scl, _ in list(ob.syms.values()):  # tables of a known address that no code of this object points at
        if sec > 0 and scl == 2 and nm in G["vaddr"] and (sec, val) not in got:
            va, m = G["vaddr"][nm]
            got[(sec, val)] = [(val + 4 * m, va, "table", nm, None)]
    bysec = collections.defaultdict(list)
    for (sec, off), ps in got.items():
        bysec[sec] += [(off, x[0], x[1]) for x in ps if x[4] is None]
    for k in range(1, len(ob.secs) + 1):
        debug = ob.secs[k - 1][0].startswith(b".debug")
        for ra, si, rt in ob.relocs(k):
            s = ob.syms[si]
            n = ob.weak.get(si, s[0])
            n = s[0] if n not in G["code"] else n
            if n not in here and not debug and rt in (6, 0x14) and k in bysec:
                x = other(o, ob, got, bysec[k], k, ra, s, rt, n, covers)
                if x:
                    out.append((k, ra, x[0], n, x[1], x[2]))
            if n not in here or debug and (n in mine or s[1] > 0):          # debug data about a function of this object stays with it
                continue
            ts = {U.target(pe, ob.data(k), ra, rt, va + ra - off) for (sec, off), ps in got.items() if sec == k
                  for end, va, kind, nm, bad in ps if off <= ra < end and bad is None and rt in (6, 0x14)}
            t = "%08x" % next(iter(ts)) if len(ts) == 1 and None not in ts else ""
            if t and t in G["to"]:
                out.append((k, ra, G["to"][t], n, t, "shared" if L.own_row(G["to"][t]) and t in here[n] else "row of another name"))
            else:
                out.append((k, ra, n, n, t, "address without a landed row that can be named" if t else "several addresses" if ts else "debug data" if debug else "address not readable"))
    return out


def write(job):
    o, names, words, own, private, to, pub, more, bind = job
    b = open(f'{G["objdir"]}/{o}.obj', "rb").read()
    ob, n = L.Obj(b), 0
    for i, w in ob.weak.items() if private else ():      # a weak name whose default is private: link.exe finds no definition (tested)
        if ob.syms[i][0] in private and w not in G["code"]:
            for k in range(1, len(ob.secs) + 1):
                for ra, si, _ in ob.relocs(k):
                    if si == i:
                        to[(k, ra)] = ob.syms[i][0]
                        n += 1
    for k in range(1, len(ob.secs) + 1) if bind else ():                    # the name of a copy that goes: its uses name the home instead
        for ra, si, _ in ob.relocs(k):
            if (k, ra) not in to and ob.weak.get(si, ob.syms[si][0]) in bind:
                to[(k, ra)] = bind[ob.syms[si][0]]
    try:
        if to or own or private or pub or more:
            b = coffedit.edit(b, own, to, private, public=pub, select={n: 2 for n in more})
        c = coffedit.cut(b if G["exports"] else coffedit.silent(b), names, words)
    except ValueError as e:
        return o, 0, str(e), 0
    open(f'{G["out"]}/obj/{o}.obj', "wb").write(c)
    return o, len(c), "", n


def followed(o):
    """[(name of a copy that was taken out, where a use of it ends now)]: every use in the finished object, read again. `home`, `row` (at the use's own retail address, moves()),
    `own` (a private copy), `several` (a name of several rows at an address that cannot be read: open until gen_reach.py takes the code out that nothing reaches; check_link.py --reach
    fails if one is left), `other`, `library`, `open`"""
    a, b = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read()), L.Obj(open(G["now"][o], "rb").read())
    want, out = G["cuts"][o], []
    for k in range(1, len(a.secs) + 1):
        hit = [(ra, a.weak.get(si, a.syms[si][0]) if a.weak.get(si) in want else a.syms[si][0]) for ra, si, _ in a.relocs(k)]
        if not any(n in want for _, n in hit) or not b.secs[k - 1][7] and not b.secs[k - 1][3]:              # a section that went with a copy
            continue
        pad = b.secs[k - 1][3] - a.secs[k - 1][3]
        now = {ra - pad: si for ra, si, _ in b.relocs(k)}
        for ra, n in hit:
            if n not in want:
                continue
            kind, home = want[n]
            s = b.syms[now[ra]]
            m, x = b.weak.get(now[ra], s[0]), None
            if s[1] > 0:
                x = o
            else:                                        # as link.exe looks for it: the objects, the libraries, the default of a weak name, the alias
                for y in (m, s[0]):
                    x = x or G["at"].get(y) or ("library" if y in G["offered"] or y in G["given"] else None)
                x = x or next((G["at"].get(G["alias"][y]) or ("library" if G["alias"][y] in G["given"] else None) for y in (m, s[0]) if y in G["alias"]), None)
            mv = G["went"].get((o, k, ra))
            if x == "library" and (home == "vendor object" or kind == "alias" and home in G["given"]):
                r = "home"
            elif x is None or x == "library":
                r = x or ("several" if n in G["shared"] else "open")
            elif kind == "alias":
                r = "home" if x == G["at"].get(home) else "other"
            else:
                r = "home" if x in home.replace("vft.obj", "vft").split() else "other"
            if mv and r in ("home", "other"):
                r = "row" if x == G["at"].get(mv) else "other"
            elif r == "other" and x == o and s[3] == 3:
                r = "own"
            out.append((kind, n, r, x or "", "%x" % ra, k))
    return o, out


def defined(p):
    return os.path.basename(p)[:-4], [s[0] for s in L.Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2]


def orders(o):
    return o, [x[2] for x in coffedit.exports(open(f'{G["objdir"]}/{o}.obj', "rb").read())]


def letters(b):
    """does a text of at least three printable letters start here, narrow or wide?"""
    return len(b) == 8 and (all(32 <= c < 127 for c in b[:3]) or all(32 <= c < 127 for c in b[:6:2]) and not any(b[1:6:2]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "coff", "alias", "vft", "libnames", "libs", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--lib", action="append", default=[])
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
    G["home"] = set()
    claims = {"%08x" % t: c["symbol"] for t, c in L.library_claims(a.root).items()}
    libs = {q[0] for q in tsv(a.libnames) if q[2] == "resolved"}
    vendor = L.loose_names(a.loose)
    D, own = collections.defaultdict(list), collections.defaultdict(dict)       # code name -> objects; home object -> {blanked: name}
    T = collections.defaultdict(list)                                           # table name -> objects
    single = collections.defaultdict(set)                                       # code name -> objects that hold it as `no duplicates`
    homes, inlink, lines = set(home.values()), set(objs), {}        # lines: the /alternatename lines inside the objects
    for l in open(a.coff, encoding="latin-1"):
        q = l.split("\t", 4)
        if q[1] == "A" and q[0] in inlink:
            lines.setdefault(q[2], q[3])
        if q[1] != "D" or q[0] not in inlink:
            continue
        if q[3].startswith(".text"):
            D[q[2]].append(q[0])
            if q[4].split("\t", 1)[0] not in ("2", "3", "4"):
                single[q[2]].add(q[0])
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
    rename = collections.defaultdict(dict)               # home object -> {shared name: name made from the row's address}
    for n, v in shared.items():
        if len({o for o, _ in v}) < len(v) or n in vendor or n in libs:
            sys.exit(f"{n}: two of its rows are in one object, or a library has it")
        for o, r in v:
            rename[o][n] = L.own_name(r)
    G["shared"] = {n: {r for _, r in v} for n, v in shared.items()}
    G["to"] = {r: rename[home[r]][n] if n in shared else n for r, n in named.items()}
    G["to"].update({r: n for r, n in claims.items() if r not in home and (n in libs or n in vendor)})
    # a row whose name is not external in its object gets the name made from its address there
    open_ = {}
    for r, o in home.items():
        if r not in named and r in slf:
            b = L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read())
            x = [s for s in b.syms.values() if s[1] > 0 and s[3] == 3 and s[4] and L.blank(s[0]) == L.blank(slf[r])]
            if len(x) == 1:
                open_[r] = (o, x[0][:3])
                G["to"][r] = L.own_name(r)
    G["home"] = set(H)
    G["code"] = set(D)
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
    # functions without a home whose copies differ
    G["alias"] = alias
    G["offered"] = L.lib_index(a.libs, a.lib) - libs     # an alias of such a name has no effect: link.exe takes the library's function
    vn = tsv(f"{a.vft}/vft_names.tsv")
    length = {q[0]: int(q[4] or 0) for q in tsv(f"{a.vft}/vft_copies.tsv") if q[2]}
    G["vaddr"] = {q[0]: (int(q[1], 16), length[q[0]]) for q in vn if q[1] and " " not in q[1] and q[0] in length}
    G["split"] = {q[0] for q in vn if q[7] == "several addresses"}
    moved = []
    G["several"] = {n for n, v in D.items() if len(v) > 1 and n not in H and n not in vendor and n not in alias and n not in lines}
    forms, calls, where = collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(list)
    with ctx.Pool(a.jobs) as p:
        for o, r, mv in p.imap(digest, objs, chunksize=200):
            moved += [(o,) + x for x in mv]
            for n, (h, c) in r.items():
                forms[n].add(h)
                calls[n] |= c
                where[n].append(o)
    private = {n: "copies differ" for n, v in forms.items() if len(v) > 1}
    for n in sorted({n[6:] for n in libs if n.startswith("__imp_")} & set(D) - libs):
        if n in H or n in alias:
            sys.exit(f"{n}: a landed row and an import library have it")
        private[n], where[n] = "an import library defines it too", D[n]
    user = collections.defaultdict(set)
    for n, c in calls.items():
        for x in c:
            user[x].add(n)
    todo = list(private)
    while todo:
        for n in user[todo.pop()]:
            if n not in private:
                private[n] = "calls one whose copies differ"
                todo.append(n)
    double = {n: single[n] for n in forms if n not in private and len(where[n]) > 1 and single[n] & set(where[n])}
    G["code"] -= set(private)                            # nobody defines these for others any more
    # tables
    names, locs = rtti.tables(pe)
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
    def table(n, t, m):
        """writes the table at t with m slots, if every slot has a name and something fixes its end"""
        nonlocal noend
        e, slots, bad = t + 4 * m, [], []
        for k in range(m):
            r = "%08x" % pe.u32(t + 4 * k)
            if r in G["to"]:
                slots.append(G["to"][r])
            else:
                bad.append(f"slot {k} at {r}: " + ("library function that no library of the link gives" if r in claims else "the row's name is not external"))
        inside = [x for x in order[bisect.bisect_right(order, t):bisect.bisect_left(order, e)]]
        if inside and inside[0] % 4 == 0 and letters(pe.read(inside[0], 8)):
            return table(n, t, (inside[0] - t) // 4)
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
            left.append((n, "%08x" % t, "no right copy; " + "; ".join(bad[:2]) + (f"; {len(bad) - 2} more" if len(bad) > 2 else "")))
            return False
        ends["+".join(end)] += 1
        made.append((n, t, m, "+".join(end), slots))
        for o in T.get(n, ()):
            cut[o][n] = ("table", "vft.obj")
        return True

    for q in vn:
        n, at, state = q[0], q[1].split(), q[7]
        if n in G["split"]:
            continue
        if state == "no retail address":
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
        table(n, t, m)
    # tables of a name that means several: each address by itself. A name that means only this table is taken if its table is settled.
    settled = {int(q[1], 16): q[0] for q in vn if q[6] and len(q[1].split()) == 1}
    settled.update({x[1]: x[0] for x in made})
    known, split, goes = {int(r, 16) for r in rows}, collections.defaultdict(set), {}
    for x in moved:
        if x[4] in G["split"]:
            split[int(x[5], 16)].add(x[4])
    for q in tsv(f"{a.alias}/names_alias.tsv"):          # a data name at the start of a table that has no name
        t = int(q[3], 16) if q[2] == "data" and q[3] else 0
        if t in st and (pe.u32(t) or 0) in known and t not in settled:
            split[t]
    starts |= set(st) | set(split)
    for t in sorted(split):
        v = L.vft_name(t)
        if t in settled:
            goes[v] = settled[t]
        elif table(v, t, rtti.length(pe, t, starts, known)):
            goes[v] = v
    for n in sorted(G["split"]):
        left.append((n, " ".join("%08x" % t for t in sorted(split) if n in split[t]), "several addresses"))
    # an address with two names is written once per name
    os.makedirs(f"{a.out}/obj", exist_ok=True)
    for f in os.listdir(f"{a.out}/obj"):
        os.remove(f"{a.out}/obj/{f}")
    made.sort(key=lambda x: (x[1], x[0]))
    open(f"{a.out}/vft.obj", "wb").write(coffedit.tables([(n, t in locs, s) for n, t, m, _, s in made]))
    alike = collections.defaultdict(set)
    for n, os_ in double.items():
        for o in os_:
            alike[o].add(n)
    need = collections.defaultdict(set)                  # private function -> objects that need it from outside
    for l in open(a.coff, encoding="latin-1"):
        q = l.split("\t", 3)
        if q[1] in "UW" and q[0] in inlink and q[2] in private:
            need[q[2]].add(q[0])
    priv = collections.defaultdict(set)
    for n in private:
        for o in where[n]:
            priv[o].add(n)
        need[n] -= set(where[n])
    moved = [x if not x[3].startswith("__lkvft_") else x[:3] + (goes.get(x[3], x[4]),) + x[4:] for x in moved]
    G["exports"] = pe.dirs[0][1]
    with ctx.Pool(a.jobs) as p:
        export = {o: x for o, x in p.imap(orders, objs, chunksize=200) if x and not G["exports"]}
    with open(f"{a.out}/exports.tsv", "w", encoding="utf-8") as f:
        f.write("object\torder\n" + "".join(f"{o}\t{y}\n" for o, x in sorted(export.items()) for y in x))
    to, pub = collections.defaultdict(dict), collections.defaultdict(dict)
    for x in moved:
        to[x[0]][x[1:3]] = x[3]
    for r in {x[5] for x in moved if x[3] == L.own_name(x[5] or "0")} | {L.own_row(s) for x in made for s in x[4] if L.own_row(s)}:
        if r in open_:
            pub[open_[r][0]][open_[r][1]] = L.own_name(r)
    bind = {o: {n: h for n, (k, h) in v.items() if k == "alias"} for o, v in cut.items()}
    bind = collections.defaultdict(dict, {o: v for o, v in bind.items() if v})
    for l in open(a.coff, encoding="latin-1"):           # and a name that an object only uses, when a library has it as well: the alias would have no effect
        q = l.split("\t", 3)
        if q[1] == "U" and q[0] in inlink and q[2] in alias and q[2] in G["offered"]:
            bind[q[0]][q[2]] = alias[q[2]]
    only = set(open(a.only).read().split()) if a.only else None
    jobs = [(o, set(cut.get(o, ())), words.get(o, set()), rename.get(o, {}), priv.get(o, set()), to.get(o, {}), pub.get(o, {}), alike.get(o, set()), bind.get(o, {})) for o in objs
            if (o in bind or o in cut or o in words or o in rename or o in priv or o in to or o in pub or o in alike or o in export) and (only is None or o in only)]
    size, failed, weak = 0, [], 0
    with ctx.Pool(a.jobs) as p:
        for o, n, e, w in p.imap(write, jobs, chunksize=100):
            size += n
            weak += w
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
    with open(f"{a.out}/moved.tsv", "w", encoding="utf-8") as f:
        f.write("object\tsection\toffset\tgoes_to\tname\tretail\twhy\n")
        f.writelines(f"{o}\t{k}\t{ra:x}\t{to if to != n else ''}\t{n}\t{t}\t{w}\n" for o, k, ra, to, n, t, w in moved)
    with open(f"{a.out}/private.tsv", "w", encoding="utf-8") as f:
        f.write("name\tcopies\twhy\tobjects_without_a_copy\n")
        f.writelines(f"{n}\t{len(where[n])}\t{w}\t{' '.join(sorted(need[n]))}\n" for n, w in sorted(private.items()))
    with open(f"{a.out}/duplicates.tsv", "w", encoding="utf-8") as f:
        f.write("name\tcopies\tno_duplicates_in\n")
        f.writelines(f"{n}\t{len(where[n])}\t{' '.join(sorted(os_))}\n" for n, os_ in sorted(double.items()))
    with open(f"{a.out}/alias.rsp", "w", encoding="utf-8") as f:
        f.writelines(f"/ALTERNATENAME:{x}={y}\n" for x, y in sorted(alias.items()))
        f.write(open(os.path.join(os.path.dirname(a.dropped), "dropped_alias.rsp")).read())
    with open(f"{a.out}/objs.txt", "w") as f:
        f.writelines((f"{a.out}/obj/{o}.obj" if o in done else f"{a.objdir}/{o}.obj") + "\n" for o in objs)
        f.write(f"{a.out}/vft.obj\n")
    # every use of a copy that was taken out must end at its home
    G["now"] = {os.path.basename(p)[:-4]: p for p in open(f"{a.out}/objs.txt").read().split()}
    G["at"], G["given"], G["cuts"] = {}, libs | vendor, cut
    G["went"] = {x[:3]: x[3] for x in moved if x[3] != x[4]}
    end, stray = collections.Counter(), []
    with ctx.Pool(a.jobs) as p:
        for o, ns in p.imap(defined, G["now"].values(), chunksize=200):
            for n in ns:
                G["at"].setdefault(n, o)
    with ctx.Pool(a.jobs) as p:
        for o, xs in p.imap(followed, sorted(o for o in cut if o in done), chunksize=100):
            for kind, n, r, x, ra, k in xs:
                end[r] += 1
                if r in ("other", "library", "open"):
                    stray.append((o, str(k), ra, kind, n, r, x))
    with open(f"{a.out}/stray.tsv", "w", encoding="utf-8") as f:
        f.write("object\tsection\toffset\tkind\tname\tends_at\tobject_there\n")
        f.writelines("\t".join(x) + "\n" for x in stray)
    by = collections.defaultdict(list)
    for x in moved:
        by[(x[0], x[4])].append(x)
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
    k = collections.Counter(x[6] for x in moved)
    print(f"names that several rows claim: {len(shared)} ({sum(map(len, shared.values()))} rows); their uses: " + ", ".join(f"{x} {y}" for x, y in k.most_common()) +
          f"; objects that mean several rows by one name {len({x[0] for x in moved if x[4] in shared and len({y[3] for y in by[(x[0], x[4])] if y[3] != x[4]}) > 1})}")
    k = collections.Counter(private.values())
    print(f"private functions {len(private)} ({', '.join(f'{x} {y}' for x, y in k.most_common())}), copies {sum(len(where[n]) for n in private)}, "
          f"needed by an object without a copy {sum(bool(need[n]) for n in private)}; "
          f"uses of a weak name that go straight to the private function {weak}")
    print(f"functions with equal copies that link.exe would refuse as defined twice {len(double)}, copies that take the selection `any` {sum(map(len, double.values()))}; objects that ordered an export {len(export)}")
    print(f"uses of the names of copies that were taken out {sum(end.values())}: at the home {end['home']}, at the row of the use's own retail address {end['row']}, at a private copy of the object {end['own']}, "
          f"at another object {end['other']}, at a library {end['library']}, open {end['open']}, open because several rows have the name {end['several']}")
    for x in stray[:20]:
        print("  ends elsewhere:", *x)
    for x in failed[:20]:
        print("  not changed:", *x)
    return 1 if failed or stray else 0


if __name__ == "__main__":
    sys.exit(main())
