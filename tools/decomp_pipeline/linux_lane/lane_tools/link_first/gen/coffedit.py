#!/usr/bin/env python3
"""Two writers for i386 COFF objects, build-only (nothing they write is committed):
cut()    a copy of an object without some of its external functions or tables. The name stays as an undefined external where the rest of
         the object still uses it, so it binds to the one definition the link keeps;
tables() an object of virtual tables: words that are relocations against named functions."""
import struct
import lkcommon as L

COMDAT, ASSOC = 0x1000, 5


def cut(b, names, word_before=()):
    """names: external names to take out (leaders of COMDAT sections; sections associated with them, i.e. funclets, exception tables and
    frame data, go too). word_before: tables that get an empty word in front, where retail has the type locator. ValueError when a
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
    gone, pad = set(), {}
    for i, (v, s, c, a) in raw.items():
        if s > 0 and c == 2 and name[i] in names:
            if v or not ob.secs[s - 1][9] & COMDAT:
                raise ValueError(f"{name[i]} does not lead a COMDAT section")
            gone.add(s)
        if s > 0 and c == 2 and name[i] in word_before:
            pad[s] = 4
    while True:
        more = {k for k, (num, how) in sel.items() if how == ASSOC and num in gone} - gone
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
        head += struct.pack("<8sIIIIIIHHI", s[0], s[1], s[2], s[3] + p, q if d else 0, q + len(d) if r else 0, q + len(d) + len(r) if ln else 0, s[7], s[8], s[9])
        body += d + r + ln
    return struct.pack("<HHIIIHH", mach, n, stamp, at + len(body), ns, 0, ch) + head + body + bytes(sym) + st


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
