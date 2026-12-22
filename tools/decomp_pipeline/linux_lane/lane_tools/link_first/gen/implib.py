#!/usr/bin/env python3
"""Write a Microsoft import library (short import records) from a list of imports. Deterministic, no linker or LIB.EXE needed.
A .def file cannot say "the C name is _bind@12, the DLL gives it as ordinal 2" or "_waveOutOpen@24 is exported as waveOutOpen"
without a stub DLL, so the records are written directly, in the layout LIB 7.10 uses (its own user32.lib was the model)."""
import struct

SCN_IDATA = 0xC0300040     # initialised data, read, write, 4-byte alignment


def _coff(sections, symbols):
    """sections: [(name, data, [(offset, symbol index, type)])]; symbols: [(name, section, value, storage)]"""
    head = 20 + 40 * len(sections)
    body, hdrs = b"", b""
    for nm, data, rel, ch in sections:
        raw = head + len(body)
        body += data
        rp = head + len(body) if rel else 0
        for r in rel:
            body += struct.pack("<IIH", *r)
        hdrs += struct.pack("<8sIIIIIIHHI", nm.encode(), 0, 0, len(data), raw, rp, 0, len(rel), 0, ch)
    strs, syms = b"", b""
    for nm, sec, val, scl in symbols:
        n = nm.encode("latin-1")
        if len(n) > 8:
            f = struct.pack("<II", 0, 4 + len(strs))
            strs += n + b"\0"
        else:
            f = n.ljust(8, b"\0")
        syms += f + struct.pack("<IhHBB", val, sec, 0, scl, 0)
    return struct.pack("<HHIIIHH", 0x14C, len(sections), 0, head + len(body), len(symbols), 0, 0x100) + hdrs + body + syms \
        + struct.pack("<I", 4 + len(strs)) + strs


def _record(symbol, dll, kind, name_type, hint):
    s = symbol.encode("latin-1") + b"\0" + dll.encode("latin-1") + b"\0"
    return struct.pack("<HHHHIIHH", 0, 0xFFFF, 0, 0x14C, 0, len(s), hint, kind | (name_type << 2)) + s


def name_type(symbol, export):
    """How the DLL's name follows from the C symbol: 1 same, 2 without the leading _ or @ or ?, 3 also without @N."""
    if symbol == export:
        return 1
    s = symbol[1:] if symbol[:1] in "?@_" else symbol
    if s == export:
        return 2
    if s.split("@", 1)[0] == export:
        return 3
    raise ValueError(f"{symbol} does not give the export name {export}")


def build(dll, imports):
    """imports: [(symbol, export name or None, hint or ordinal, 'CODE' or 'DATA')] -> the bytes of the .lib"""
    stem = dll.rsplit(".", 1)[0]
    nul = "\x7f" + stem + "_NULL_THUNK_DATA"
    nm = dll.encode() + b"\0"
    nm += b"\0" * (len(nm) & 1)
    desc = _coff([(".idata$2", b"\0" * 20, [(12, 2, 7), (0, 3, 7), (16, 4, 7)], SCN_IDATA),
                  (".idata$6", nm, [], 0xC0200040)],
                 [("__IMPORT_DESCRIPTOR_" + stem, 1, 0, 2), (".idata$2", 1, 0xC0000040, 104), (".idata$6", 2, 0, 3),
                  (".idata$4", 0, 0xC0000040, 104), (".idata$5", 0, 0xC0000040, 104),
                  ("__NULL_IMPORT_DESCRIPTOR", 0, 0, 2), (nul, 0, 0, 2)])
    end = _coff([(".idata$3", b"\0" * 20, [], SCN_IDATA)], [("__NULL_IMPORT_DESCRIPTOR", 1, 0, 2)])
    null = _coff([(".idata$5", b"\0" * 4, [], SCN_IDATA), (".idata$4", b"\0" * 4, [], SCN_IDATA)], [(nul, 1, 0, 2)])
    mem = [(desc, ["__IMPORT_DESCRIPTOR_" + stem]), (end, ["__NULL_IMPORT_DESCRIPTOR"]), (null, [nul])]
    for sym, export, hint, kind in imports:
        t = 0 if export is None else name_type(sym, export)
        mem.append((_record(sym, dll, 0 if kind == "CODE" else 1, t, hint), ["__imp_" + sym] + ([sym] if kind == "CODE" else [])))

    def hdr(name, size):
        return f"{name:<16}{0:<12}{'':<6}{'':<6}{0:<8}{size:<10}`\n".encode()

    longn = b"" if len(dll) < 16 else dll.encode() + b"\0"
    mname = dll + "/" if not longn else "/0"
    allsym = [(s, i) for i, (_, ss) in enumerate(mem) for s in ss]
    strs1 = b"".join(s.encode("latin-1") + b"\0" for s, _ in allsym)
    by = sorted(allsym, key=lambda x: x[0].encode("latin-1"))
    strs2 = b"".join(s.encode("latin-1") + b"\0" for s, _ in by)
    n1, n2 = 4 + 4 * len(allsym) + len(strs1), 4 + 4 * len(mem) + 4 + 2 * len(allsym) + len(strs2)
    pos = 8 + 60 + n1 + (n1 & 1) + 60 + n2 + (n2 & 1) + (60 + len(longn) + (len(longn) & 1) if longn else 0)
    offs = []
    for d, _ in mem:
        offs.append(pos)
        pos += 60 + len(d) + (len(d) & 1)
    m1 = struct.pack(">I", len(allsym)) + b"".join(struct.pack(">I", offs[i]) for _, i in allsym) + strs1
    m2 = struct.pack("<I", len(mem)) + b"".join(struct.pack("<I", o) for o in offs) + struct.pack("<I", len(by)) \
        + b"".join(struct.pack("<H", i + 1) for _, i in by) + strs2
    out = b"!<arch>\n"
    for name, d in [("/", m1), ("/", m2)] + ([("//", longn)] if longn else []) + [(mname, d) for d, _ in mem]:
        out += hdr(name, len(d)) + d + (b"\n" if len(d) & 1 else b"")
    return out
