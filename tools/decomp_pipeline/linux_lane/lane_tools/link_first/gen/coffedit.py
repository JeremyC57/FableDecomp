#!/usr/bin/env python3
"""Writers for i386 COFF objects, build-only (nothing they write is committed):
edit()   a copy of an object in which definitions have another name, single uses go to another name, functions are private, variables are references;
cut()    a copy of an object without some of its external functions or tables. The name stays as an undefined external where the rest of
         the object still uses it, so it binds to the one definition the link keeps;
silent() a copy without the orders to export something;
tables() an object of virtual tables: words that are relocations against named functions."""
import re
import struct
import lkcommon as L

COMDAT, ASSOC = 0x1000, 5


def edit(b, rename=None, moves=None, private=(), away=None, nulls=(), public=None, select=None):
    """rename: {external name: new name} for definitions of this object; frame data follows, other undefined uses of the old name keep it.
    moves: {(section number, offset of the field): name}: this one use goes to that name (defined here or, if not, undefined).
    private: external functions that become static, in the form cl gives a static function under /Gy: storage class 3 and, for a COMDAT,
    the selection `no duplicates`. An undefined or weak name whose last use has moved away is taken out: link.exe reports it even without a use.
    away: {(name, section, value) of a variable: name}: its definition, external or file-local, becomes a reference to that external name; the bytes
    stay unused in the section (for a COMDAT use cut()). public: {(name, section, value) of a file-local variable or function: external name}. nulls: {(section number, offset)}: the address there becomes a zero word.
    select: {external COMDAT function: selection}: 1 `no duplicates`, 2 `any` (as cl marks an inline function).
    Section numbers, contents and relocation offsets stay as they are."""
    rename, moves = rename or {}, moves or {}
    ob = L.Obj(b)
    mach, n, stamp, sp, ns, opt, ch = struct.unpack_from("<HHIIIHH", b, 0)
    out, st, new = bytearray(b[:sp + 18 * ns]), bytearray(b[sp + 18 * ns:]), bytearray()
    raw, i = {}, 0
    while i < ns:
        v, s, _, c, a = struct.unpack_from("<IhHBB", b, sp + 18 * i + 8)
        raw[i] = (v, s, c, a)
        i += 1 + a

    def spell(nm):
        r = nm.encode("latin-1")
        if len(r) <= 8:
            return r.ljust(8, b"\0")
        st.extend(r + b"\0")
        return struct.pack("<II", 0, len(st) - len(r) - 1)

    def text(i):                                         # the name as stored: L.Obj merges some records
        r = b[sp + 18 * i:sp + 18 * i + 8]
        if r[:4] != b"\0\0\0\0":
            return r.rstrip(b"\0").decode("latin-1")
        o = sp + 18 * ns + struct.unpack_from("<I", r, 4)[0]
        return b[o:b.index(b"\0", o)].decode("latin-1")
    name = {i: text(i) for i in raw}
    here = {name[i]: i for i, (v, s, c, a) in raw.items() if c == 2 and s > 0}
    if set(rename) - set(here) or set(private) - set(here):
        raise ValueError(f"{sorted((set(rename) | set(private)) - set(here))[0]} is not defined here")
    where = {name[i]: i for i, (v, s, c, a) in raw.items() if c == 2 and s == 0 and not v}
    where.update({k: i for k, i in here.items() if k not in rename})
    for old, to in rename.items():
        struct.pack_into("<8s", out, sp + 18 * here[old], spell(to))
        where[to] = here[old]
    static = {k: next(i for i, (v, x, c, a) in raw.items() if (name[i], x, v) == k and c == 3) for k in public or {}}
    where.update({public[k]: i for k, i in static.items()})
    added = 0

    def index(nm):
        nonlocal added
        if nm not in where:
            where[nm] = ns + added
            new.extend(struct.pack("<8sIhHBB", spell(nm), 0, 0, 0x20, 2, 0))
            added += 1
        return where[nm]
    lost = set()
    for (k, ra), nm in moves.items():
        s = ob.secs[k - 1]
        q = next(q for q in range(s[5], s[5] + 10 * s[7], 10) if struct.unpack_from("<I", b, q)[0] == ra)
        lost.add(struct.unpack_from("<I", b, q + 4)[0])
        struct.pack_into("<I", out, q + 4, index(nm))
    for old in rename:                                   # frame data that goes through cl's second, undefined record of the name means the definition
        twin = {j for j, (v, x, c, a) in raw.items() if name[j] == old and x == 0 and c == 2 and not v}
        for s in ob.secs if twin else ():
            for q in range(s[5], s[5] + 10 * s[7], 10) if s[0].startswith(b".debug") else ():
                if struct.unpack_from("<I", b, q + 4)[0] in twin:
                    lost.add(struct.unpack_from("<I", b, q + 4)[0])
                    struct.pack_into("<I", out, q + 4, here[old])
    for nm, how in (select or {}).items():
        s = raw[here[nm]][1]
        if not ob.secs[s - 1][9] & COMDAT:
            raise ValueError(f"{nm} is no COMDAT")
        j = next(j for j, (v, x, c, a) in raw.items() if x == s and c == 3 and v == 0 and a)
        struct.pack_into("<B", out, sp + 18 * (j + 1) + 14, how)
    for nm in private:
        i = here[nm]
        s = raw[i][1]
        struct.pack_into("<B", out, sp + 18 * i + 16, 3)
        if ob.secs[s - 1][9] & COMDAT:
            j = next(j for j, (v, x, c, a) in raw.items() if x == s and c == 3 and v == 0 and a)
            struct.pack_into("<B", out, sp + 18 * (j + 1) + 14, 1)
        twin = {j for j, (v, x, c, a) in raw.items() if name[j] == nm and x == 0 and c == 2}       # cl's second, undefined record of the name
        for k in range(1, n + 1) if twin else ():
            for q in range(ob.secs[k - 1][5], ob.secs[k - 1][5] + 10 * ob.secs[k - 1][7], 10):
                if struct.unpack_from("<I", out, q + 4)[0] in twin:
                    struct.pack_into("<I", out, q + 4, i)
        for j, (v, x, c, a) in raw.items():
            if c == 105 and struct.unpack_from("<I", b, sp + 18 * (j + 1))[0] in twin:
                struct.pack_into("<I", out, sp + 18 * (j + 1), i)
        for j in twin:
            struct.pack_into("<8sIhHBB", out, sp + 18 * j, b"$cut", 0, -1, 0, 3, 0)
    if lost:
        kept = {struct.unpack_from("<I", out, q + 4)[0] for s in ob.secs for q in range(s[5], s[5] + 10 * s[7], 10)}
        default = lambda j: struct.unpack_from("<I", b, sp + 18 * (j + 1))[0]
        weak = {j for j, (v, x, c, a) in raw.items() if c == 105}
        gone = (lost - kept) & weak                      # the weak names first: they need their default
        free = {j for j in lost - kept - gone | {default(j) for j in gone} - kept if raw[j][1] == 0 and raw[j][2] == 2 and not raw[j][0]}
        gone |= free - {default(j) for j in weak - gone}
        for j in gone:
            for i in range(j, j + 1 + raw[j][3]):
                struct.pack_into("<8sIhHBB", out, sp + 18 * i, b"$cut", 0, -1, 0, 3, 0)
    for (nm, sec, val), to in (away or {}).items():
        i = [i for i, (v, x, c, a) in raw.items() if name[i] == nm and x == sec and c in (2, 3) and not a and (v == val if sec else v > 0)]
        if len(i) != 1:
            raise ValueError(f"{nm} is not one variable of section {sec}")
        struct.pack_into("<8sIhHBB", out, sp + 18 * i[0], spell(to), 0, 0, struct.unpack_from("<H", b, sp + 18 * i[0] + 14)[0], 2, 0)
    for (nm, sec, val), i in static.items():
        to = public[(nm, sec, val)]
        struct.pack_into("<8s", out, sp + 18 * i, spell(to))
        struct.pack_into("<B", out, sp + 18 * i + 16, 2)
    for k in {k for k, _ in nulls}:
        s = ob.secs[k - 1]
        keep = b""
        for q in range(s[5], s[5] + 10 * s[7], 10):
            if (k, struct.unpack_from("<I", out, q)[0]) in nulls:
                struct.pack_into("<I", out, s[4] + struct.unpack_from("<I", out, q)[0], 0)
            else:
                keep += out[q:q + 10]
        out[s[5]:s[5] + 10 * s[7]] = keep.ljust(10 * s[7], b"\0")
        struct.pack_into("<H", out, 20 + opt + 40 * (k - 1) + 32, len(keep) // 10)
        if not keep:
            struct.pack_into("<I", out, 20 + opt + 40 * (k - 1) + 24, 0)
    struct.pack_into("<I", out, 12, ns + added)
    struct.pack_into("<I", st, 0, len(st))
    return bytes(out + new + st)


def cut(b, names, word_before=(), alone=False, sections=()):
    """names: external names to take out (leaders of COMDAT sections; sections associated with them, i.e. funclets, exception tables and
    frame data, go too). word_before: tables that get an empty word in front, where retail has the type locator. alone: for variables;
    what is associated with their section (constructor, start-up pointer) stays and stands for itself. sections: numbers of sections to
    take out, whoever leads them. ValueError when a
    section that stays refers to something inside a section that goes."""
    ob = L.Obj(b)
    mach, n, stamp, sp, ns, opt, ch = struct.unpack_from("<HHIIIHH", b, 0)
    sym, st = bytearray(b[sp:sp + 18 * ns]), b[sp + 18 * ns:]
    raw, i = {}, 0                                       # index -> (value, section, class, aux count) as stored, without L.Obj's merging
    while i < ns:
        v, s, _, c, a = struct.unpack_from("<IhHBB", sym, 18 * i + 8)
        raw[i] = (v, s, c, a)
        i += 1 + a
    name = {i: ob.syms[i][0] for i in raw if raw[i][2] != 105}
    secname = lambda k: ob.secs[k - 1][0].rstrip(b"\0").decode("latin-1")
    issec = {i for i, (v, s, c, a) in raw.items() if s > 0 and c == 3 and v == 0 and a and name[i] == secname(s)}
    sel = {raw[i][1]: struct.unpack_from("<HB", sym, 18 * (i + 1) + 12) for i in issec}      # section -> (associated section, selection)
    gone, pad = set(sections), {}
    for i, (v, s, c, a) in raw.items():
        if s > 0 and c == 2 and name[i] in names:
            if v or not ob.secs[s - 1][9] & COMDAT:
                raise ValueError(f"{name[i]} does not lead a COMDAT section")
            gone.add(s)
        if s > 0 and c == 2 and name[i] in word_before:
            pad[s] = 4
    free = {k for k, (num, how) in sel.items() if alone and how == ASSOC and num in gone} - gone
    while True:
        more = {k for k, (num, how) in sel.items() if how == ASSOC and num in gone} - gone - free
        if not more:
            break
        gone |= more
    rel = {k: ob.relocs(k) for k in range(1, n + 1)}
    used = {r[1] for k in rel if k not in gone for r in rel[k]}
    before = {r[1] for k in rel for r in rel[k]}

    def blank(i):                                        # the record and its auxiliary records become unused absolute names; indexes stay
        for k in range(i, i + 1 + raw[i][3]):
            struct.pack_into("<8sIhHBB", sym, 18 * k, b"$cut", 0, -1, 0, 3, 0)

    keepdef = set()                                      # defaults of weak names that are still used
    for i, (v, s, c, a) in raw.items():
        if c == 105:
            if i in used or i not in before:
                keepdef.add(struct.unpack_from("<I", sym, 18 * (i + 1))[0])
            else:
                blank(i)
    for i, (v, s, c, a) in raw.items():
        if c == 105:
            continue
        need = i in used or i in keepdef
        if s in gone:
            if i in issec:
                struct.pack_into("<IHHIHB", sym, 18 * (i + 1), 0, 0, 0, 0, 0, 0)
                if need:
                    raise ValueError(f"section {s} ({secname(s)}) is still used")
            elif c == 2 and need:
                struct.pack_into("<Ih", sym, 18 * i + 8, 0, 0)
                if a:
                    struct.pack_into("<B", sym, 18 * i + 17, 0)
                    for k in range(i + 1, i + 1 + a):
                        struct.pack_into("<8sIhHBB", sym, 18 * k, b"$cut", 0, -1, 0, 3, 0)
            elif need:
                raise ValueError(f"{name[i]} in {secname(s)} is still used")
            else:
                blank(i)
        elif s == 0 and c == 2 and v == 0 and i in before and not need:
            blank(i)
        elif s in free and i in issec:
            struct.pack_into("<HB", sym, 18 * (i + 1) + 12, 0, 0)
        elif s in pad:
            if i in issec:
                struct.pack_into("<I", sym, 18 * (i + 1), struct.unpack_from("<I", sym, 18 * (i + 1))[0] + 4)
            else:
                struct.pack_into("<I", sym, 18 * i + 8, v + 4)
    head, body, at = b"", b"", 20 + 40 * n
    for k in range(1, n + 1):
        s = ob.secs[k - 1]
        if k in gone:
            head += struct.pack("<8sIIIIIIHHI", s[0], 0, 0, 0, 0, 0, 0, 0, 0, s[9] & ~(COMDAT | 0xF00000) | 0x100000)
            continue
        p = pad.get(k, 0)
        d = b"\0" * p + b[s[4]:s[4] + s[3]] if s[4] else b""
        r = b"".join(struct.pack("<IIH", x + p, y, z) for x, y, z in rel[k])
        ln = b[s[6]:s[6] + 6 * s[8]] if s[8] else b""
        q = at + len(body)
        head += struct.pack("<8sIIIIIIHHI", s[0], s[1], s[2], s[3] + p, q if d else 0, q + len(d) if r else 0, q + len(d) + len(r) if ln else 0, s[7], s[8],
                            s[9] & ~COMDAT if k in free else s[9])
        body += d + r + ln
    return struct.pack("<HHIIIHH", mach, n, stamp, at + len(body), ns, 0, ch) + head + body + bytes(sym) + st


def exports(b):
    """[(offset in the file, length, text)] of the `/EXPORT:` orders that an object gives the linker"""
    out = []
    for s in L.Obj(b).secs:
        if s[0].startswith(b".drectve") and s[3]:
            out += [(s[4] + m.start(), len(m[0]), m[0].decode("latin-1")) for m in re.finditer(rb'(?i)[/-]export:(?:"[^"]*"|[^ \0])+', b[s[4]:s[4] + s[3]])]
    return out


def silent(b):
    """the object without these orders: blanks stand there"""
    b = bytearray(b)
    for at, n, _ in exports(bytes(b)):
        b[at:at + n] = b" " * n
    return bytes(b)


def tables(ts):
    """ts: [(name, word before?, [function names])] -> an object with one read-only section, every table an external name in it. The
    word before a table is zero: retail has the type locator there, no object has one."""
    data, rel, where, funcs = bytearray(), [], [], {}
    for nm, word, slots in ts:
        data += b"\0" * (4 if word else 0)
        where.append((nm, len(data)))
        for f in slots:
            rel.append((len(data), funcs.setdefault(f, len(funcs))))
            data += b"\0\0\0\0"
    strs, syms = bytearray(b"\0\0\0\0"), b""

    def sym(nm, v, s, t):
        r = nm.encode("latin-1")
        if len(r) > 8:
            o = len(strs)
            strs.extend(r + b"\0")
            r = struct.pack("<II", 0, o)
        return struct.pack("<8sIhHBB", r, v, s, t, 2, 0)
    syms = b"".join([sym(f, 0, 0, 0x20) for f in funcs] + [sym(nm, o, 1, 0) for nm, o in where])
    struct.pack_into("<I", strs, 0, len(strs))
    big = len(rel) > 0xFFFE                              # more relocations than the header field holds: the count goes into the first one
    r = (struct.pack("<IIH", len(rel) + 1, 0, 0) if big else b"") + b"".join(struct.pack("<IIH", o, i, 6) for o, i in rel)
    at = 60
    h = struct.pack("<8sIIIIIIHHI", b".rdata", 0, 0, len(data), at, at + len(data), 0, 0xFFFF if big else len(rel), 0, 0x40300040 | (0x01000000 if big else 0))
    return struct.pack("<HHIIIHH", 0x14C, 1, 0, at + len(data) + len(r), len(funcs) + len(where), 0, 0) + h + bytes(data) + r + syms + bytes(strs)


def image(parts, names):
    """An object made of whole stretches of data. parts: [(section name, flags, bytes, or a length for a section without bytes,
    [(offset, name or part number, addend)])]; names: [(name, part number, offset)], external. A relocation against a part number
    means that section plus the addend."""
    strs, syms, index, body = bytearray(b"\0\0\0\0"), [], {}, b""

    def sym(nm, v, s, cl):
        r = nm.encode("latin-1")
        if len(r) > 8:
            o = len(strs)
            strs.extend(r + b"\0")
            r = struct.pack("<II", 0, o)
        syms.append(struct.pack("<8sIhHBB", r, v, s, 0, cl, 0))
        return len(syms) - 1
    for k, p in enumerate(parts):
        index[k] = sym(p[0], 0, k + 1, 3)
    for nm, k, o in names:
        index[nm] = sym(nm, o, k + 1, 2)
    head, at = b"", 20 + 40 * len(parts)
    for nm, flags, data, rel in parts:
        if isinstance(data, int):
            head += struct.pack("<8sIIIIIIHHI", nm.encode(), 0, 0, data, 0, 0, 0, 0, 0, flags)
            continue
        d, r = bytearray(data), b""
        for o, to, add in sorted(rel, key=lambda x: x[0]):
            if to not in index:
                index[to] = sym(to, 0, 0, 2)
            struct.pack_into("<I", d, o, add & 0xFFFFFFFF)
            r += struct.pack("<IIH", o, index[to], 6)
        if len(rel) > 0xFFFE:
            raise ValueError("too many relocations")
        q = at + len(body)
        head += struct.pack("<8sIIIIIIHHI", nm.encode(), 0, 0, len(d), q, q + len(d) if r else 0, 0, len(rel), 0, flags)
        body += bytes(d) + r
    struct.pack_into("<I", strs, 0, len(strs))
    return struct.pack("<HHIIIHH", 0x14C, len(parts), 0, at + len(body), len(syms), 0, 0) + head + body + b"".join(syms) + bytes(strs)
