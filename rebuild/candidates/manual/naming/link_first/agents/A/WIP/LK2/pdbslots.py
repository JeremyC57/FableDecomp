#!/usr/bin/env python3
"""Slots of the main virtual table of each class, from the type records of a PDB (MSF 7.00): the class record names its table shape
(LF_VTSHAPE), the shape says how many slots. Read from the user's own PDB at build time; nothing of it is written.
Checked against retail (gen_cut.py prints it): where a class has debug-only virtual functions the PDB count is higher, never lower."""
import collections
import re
import struct
import sys


def _types(p):
    b = open(p, "rb").read()
    if b[:27] != b"Microsoft C/C++ MSF 7.00\r\n\x1a":
        sys.exit(f"{p}: not an MSF 7.00 file")
    size, _, _, dirlen, _, mapat = struct.unpack_from("<IIIIII", b, 32)
    pages = lambda ps, n: b"".join(b[x * size:x * size + size] for x in ps)[:n]
    count = lambda n: (n + size - 1) // size
    d = pages(struct.unpack_from("<%dI" % count(dirlen), b, mapat * size), dirlen)
    n = struct.unpack_from("<I", d, 0)[0]
    lens, o = struct.unpack_from("<%dI" % n, d, 4), 4 + 4 * n
    for i in range(n):
        k = 0 if lens[i] == 0xFFFFFFFF else count(lens[i])
        if i == 2:
            return pages(struct.unpack_from("<%dI" % k, d, o), lens[i])
        o += 4 * k


def slots(p):
    """{class name: set of slot counts}"""
    t = _types(p)
    _, o, i, hi, _ = struct.unpack_from("<IIIII", t, 0)
    shape, cls, out = {}, [], collections.defaultdict(set)
    while i < hi:
        n, k = struct.unpack_from("<HH", t, o)
        r = t[o + 4:o + 2 + n]
        if k == 0xA:
            shape[i] = struct.unpack_from("<H", r, 0)[0]
        elif k in (0x1504, 0x1505):                      # LF_CLASS, LF_STRUCTURE
            vs, v = struct.unpack_from("<IH", r, 12)
            q = 18 + ({0x8000: 1, 0x8001: 2, 0x8002: 2, 0x8003: 4, 0x8004: 4}[v] if v >= 0x8000 else 0)
            if vs:
                cls.append((r[q:].split(b"\0")[0].decode("latin-1"), vs))
        o += 2 + n
        i += 1
    for nm, vs in cls:
        if vs in shape:
            out[nm].add(shape[vs])
    return out


def cname(table):
    """`??_7X@Y@@6B@` -> `Y::X`; None for templates, anonymous namespaces and tables of a second base."""
    m = re.fullmatch(r"\?\?_7((?:[A-Za-z_]\w*@)+)@6B@", table)
    return "::".join(reversed(m.group(1).split("@")[:-1])) if m else None
