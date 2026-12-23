#!/usr/bin/env python3
"""Variables of a PDB (MSF 7.00): place, size and kind, the full sizes of its classes, and the relocation table of the exe that goes with
it. Read from the user's own files at build time; nothing of it is written."""
import collections
import struct
import sys

KIND = {0x1002: "pointer", 0x1503: "array", 0x1504: "class", 0x1505: "class", 0x1506: "union", 0x1507: "plain"}


class Pdb:
    """vars: {name: {(section, offset): set of (size, kind)}} for public names (mangled, size None) and for global, class-static, file-static
    and function-static variables (plain names); classes: {name: size}; full: {name: type index of the class with its members}; typed: {(section, offset):
    {type index}} of the variables; secs: section headers of its exe."""

    def __init__(self, path):
        b = self.b = open(path, "rb").read()
        if b[:27] != b"Microsoft C/C++ MSF 7.00\r\n\x1a":
            sys.exit(f"{path}: not an MSF 7.00 file")
        page, _, _, dl, _, ma = struct.unpack_from("<IIIIII", b, 32)
        pages = lambda ps, n: b"".join(b[x * page:x * page + page] for x in ps)[:n]
        count = lambda n: (n + page - 1) // page
        d = pages(struct.unpack_from("<%dI" % count(dl), b, ma * page), dl)
        n = struct.unpack_from("<I", d, 0)[0]
        ln, o, st = struct.unpack_from("<%dI" % n, d, 4), 4 + 4 * n, []
        for i in range(n):
            k = 0 if ln[i] == 0xFFFFFFFF else count(ln[i])
            st.append((struct.unpack_from("<%dI" % k, d, o), ln[i]))
            o += 4 * k
        self.stream = lambda i: pages(*st[i])
        self._types()
        self._vars()
        del self.b

    def _types(self):
        t = self.stream(2)
        _, o, i, hi, _ = struct.unpack_from("<IIIII", t, 0)
        self.t, self.classes, self.full = {}, {}, {}
        while i < hi:
            n, k = struct.unpack_from("<HH", t, o)
            self.t[i] = (k, t[o + 4:o + 2 + n])
            o += 2 + n
            i += 1
        for i, (k, _) in self.t.items():
            if k in (0x1504, 0x1505, 0x1506):
                size, nm, fwd = self._class(i)
                if size and not fwd:
                    self.classes[nm] = size
                    self.full[nm] = i

    @staticmethod
    def _num(b, q):
        v = struct.unpack_from("<H", b, q)[0]
        if v < 0x8000:
            return v, q + 2
        f, n = {0x8000: ("<b", 1), 0x8001: ("<h", 2), 0x8002: ("<H", 2), 0x8003: ("<i", 4), 0x8004: ("<I", 4)}[v]
        return struct.unpack_from(f, b, q + 2)[0], q + 2 + n

    def _class(self, i):
        k, b = self.t[i]
        size, q = self._num(b, 8 if k == 0x1506 else 16)
        return size, b[q:].split(b"\0")[0].decode("latin-1"), struct.unpack_from("<H", b, 2)[0] & 0x80

    def size(self, i):
        if i < 0x1000:
            return 4 if i & 0xF00 else {0x10: 1, 0x20: 1, 0x30: 1, 0x70: 1, 0x68: 1, 0x69: 1, 0x11: 2, 0x21: 2, 0x71: 2, 0x72: 2, 0x73: 2, 0x12: 4, 0x22: 4,
                                        0x74: 4, 0x75: 4, 0x40: 4, 0x41: 8, 0x13: 8, 0x23: 8, 0x76: 8, 0x77: 8}.get(i)
        k, b = self.t[i]
        if k == 0x1001:                                  # const / volatile
            return self.size(struct.unpack_from("<I", b, 0)[0])
        if k == 0x1002:
            return 4
        if k == 0x1503:
            return self._num(b, 8)[0]
        if k in (0x1504, 0x1505, 0x1506):
            size, nm, _ = self._class(i)
            return size or self.classes.get(nm)
        return self.size(struct.unpack_from("<I", b, 4)[0]) if k == 0x1507 else None

    def kind(self, i):
        while i >= 0x1000 and self.t[i][0] == 0x1001:
            i = struct.unpack_from("<I", self.t[i][1], 0)[0]
        return ("pointer" if i & 0xF00 else "plain") if i < 0x1000 else KIND.get(self.t[i][0], "?")

    def words(self, i):
        """{offset: True / False / None} for every word of the type i: an address, a number, or not known (a union whose members differ, a virtual
        base, a word without a member). None if a type in it cannot be read. A pointer to a data member is a number, one to a function an address"""
        n, got = self.size(i), collections.defaultdict(set)
        try:
            self._fill(i, 0, got)
        except (KeyError, struct.error, IndexError, ValueError):
            return None
        return {k: next(iter(got[k])) if len(got[k]) == 1 else None for k in range(0, n, 4)} if n else None

    def _fill(self, i, at, got):
        """adds to got[word] what the type i, which starts at the offset `at`, says about each word it touches"""
        def put(size, what):
            for k in range(at & ~3, at + size, 4):
                got[k].add(what if what is not True or at % 4 == 0 else None)
        if i < 0x1000:
            return put(self.size(i), bool(i & 0xF00)) if self.size(i) else put(4, None)
        k, b = self.t[i]
        if k == 0x1001:
            return self._fill(struct.unpack_from("<I", b, 0)[0], at, got)
        if k == 0x1205:                                  # a bit field: its type, position in it
            return self._fill(struct.unpack_from("<I", b, 0)[0], at, got)
        if k == 0x1507:
            return put(self.size(i), False)
        if k == 0x1002:
            mode = struct.unpack_from("<I", b, 4)[0] >> 5 & 7
            return put(4, False if mode == 2 else True if mode in (0, 1, 3) else None)
        if k == 0x1503:
            e, n = struct.unpack_from("<I", b, 0)[0], self._num(b, 8)[0]
            z = self.size(e)
            if not z:
                return put(n, None)
            for j in range(0, n, z):
                self._fill(e, at + j, got)
            return
        if k not in (0x1504, 0x1505, 0x1506):
            return put(self.size(i) or 4, None)
        size, nm, fwd = self._class(i)
        if fwd or not size:
            if nm not in self.full:
                raise ValueError(nm)
            return self._fill(self.full[nm], at, got)
        for off, ty in self._fields(struct.unpack_from("<I", b, 4)[0]):
            if ty is None:                               # a virtual base: its place is not in the member list
                put(size, None)
            elif ty == "table":
                got[at + off].add(True)
            elif self.size(ty) is not None:              # a base class without members has no size of its own
                self._fill(ty, at + off, got)
            else:
                raise ValueError(nm)

    def _fields(self, i):
        """(offset, type) of the members and bases of a field list, (0, `table`) for its own virtual table, (0, None) for a virtual base"""
        out = []
        while i:
            k, b = self.t[i]
            if k != 0x1203:
                raise ValueError("no field list")
            o, i = 0, 0
            while o < len(b):
                if b[o] >= 0xF0:                         # padding
                    o += b[o] & 15
                    continue
                k = struct.unpack_from("<H", b, o)[0]
                if k in (0x1400, 0x150D):                # base class, member
                    v, q = self._num(b, o + 8)
                    out.append((v, struct.unpack_from("<I", b, o + 4)[0]))
                    o = q if k == 0x1400 else b.index(b"\0", q) + 1
                elif k in (0x1401, 0x1402):
                    out.append((0, None))
                    o = self._num(b, self._num(b, o + 12)[1])[1]
                elif k == 0x1409:
                    out.append((0, "table"))
                    o += 8
                elif k == 0x1404:                        # goes on in another list
                    i, o = struct.unpack_from("<I", b, o + 4)[0], len(b)
                elif k in (0x150E, 0x150F, 0x1510):      # static member, methods of one name, type inside
                    o = b.index(b"\0", o + 8) + 1
                elif k == 0x1511:                        # a method; a new virtual one has its slot behind it
                    o = b.index(b"\0", o + (12 if struct.unpack_from("<H", b, o + 2)[0] >> 2 & 7 in (4, 6) else 8)) + 1
                elif k == 0x1502:
                    o = b.index(b"\0", self._num(b, o + 4)[1]) + 1
                else:
                    raise ValueError("field %x" % k)
        return out

    def _vars(self):
        dbi = self.stream(3)
        self.typed = collections.defaultdict(set)
        self.vars = collections.defaultdict(lambda: collections.defaultdict(set))

        def recs(r, o, end):
            while o + 4 <= end:
                n, k = struct.unpack_from("<HH", r, o)
                if n < 2:
                    return
                if k in (0x110C, 0x110D, 0x110E):        # file-private, global, public
                    t, off, seg = struct.unpack_from("<IIH", r, o + 4)
                    nm = r[o + 14:r.index(b"\0", o + 14)].decode("latin-1")
                    self.vars[nm][(seg, off)].add((None, "public") if k == 0x110E else (self.size(t), self.kind(t)))
                    if k != 0x110E:
                        self.typed[(seg, off)].add(t)
                o += 2 + n
        r = self.stream(struct.unpack_from("<iIIHHHHHH", dbi, 0)[7])
        recs(r, 0, len(r))
        mod, sc, sm, fi, ts, _, dbg, ec = struct.unpack_from("<iiiiiIii", dbi, 24)
        o = 64
        while o < 64 + mod:
            sn, cb = struct.unpack_from("<H", dbi, o + 34)[0], struct.unpack_from("<I", dbi, o + 36)[0]
            e = dbi.index(b"\0", dbi.index(b"\0", o + 64) + 1)
            if sn != 0xFFFF and cb > 4:
                recs(self.stream(sn), 4, cb)
            o = (e + 1 + 3) & ~3
        ix = struct.unpack_from("<%dH" % (dbg // 2), dbi, 64 + mod + sc + sm + fi + ts + ec)
        s = self.stream(ix[5])
        self.secs = [struct.unpack_from("<8sIIIIIIHHI", s, 40 * i) for i in range(len(s) // 40)]


class Exe:
    """The exe of a PDB: first values, and which words its relocation table calls addresses."""

    def __init__(self, path, pdb):
        self.b, self.secs = open(path, "rb").read(), pdb.secs
        h = struct.unpack_from("<I", self.b, 0x3C)[0]
        own = [struct.unpack_from("<8sIIIIIIHHI", self.b, h + 24 + struct.unpack_from("<H", self.b, h + 20)[0] + 40 * i) for i in range(len(self.secs))]
        if [(x[0], x[1], x[2]) for x in own] != [(x[0], x[1], x[2]) for x in self.secs]:
            sys.exit(f"{path}: not the exe of the PDB (other sections)")
        rva, size = struct.unpack_from("<II", self.b, h + 24 + 96 + 40)
        o = next(x[4] + rva - x[2] for x in own if x[2] <= rva < x[2] + x[3])
        self.rel, end = set(), o + size
        while o < end:
            p, n = struct.unpack_from("<II", self.b, o)
            if n < 8:
                break
            self.rel.update(p + (w & 0xFFF) for w in struct.unpack_from("<%dH" % ((n - 8) // 2), self.b, o + 8) if w >> 12 == 3)
            o += n

    def read(self, seg, off, n):
        s = self.secs[seg - 1]
        return self.b[s[4] + off:s[4] + off + n] if off + n <= s[3] else None

    def is_address(self, seg, off):
        return self.secs[seg - 1][2] + off in self.rel
