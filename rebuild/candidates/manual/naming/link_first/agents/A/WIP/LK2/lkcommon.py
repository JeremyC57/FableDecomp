#!/usr/bin/env python3
"""Shared readers for the link generators (stdlib only): the retail exe, i386 COFF objects, and which object holds which row.

Everything is passed in: the exe, the object folder, rows.tsv (addr, kind, toolset, flags, includes: written by probe/build_objs.py)
and self.tsv (addr, self symbol: written by probe/analyze.py). Nothing here writes a file."""
from __future__ import annotations
import collections
import os
import re
import struct

ANON = re.compile(r"\?A0x[0-9a-f]{8}")
REL_SIZE = {0x06: 4, 0x07: 4, 0x0B: 4, 0x0C: 4, 0x14: 4, 0x0A: 2, 0x01: 2, 0x02: 2, 0x0D: 1}


def blank(s):
    """An anonymous-namespace name without its per-path hash (the census compiled the rows under other paths)."""
    return ANON.sub("?A0x", s) if "?A0x" in s else s


class PE:
    """Fable.exe, read only. Addresses are virtual addresses (ImageBase included)."""

    def __init__(self, path):
        self.b = b = open(path, "rb").read()
        pe = struct.unpack_from("<I", b, 0x3C)[0]
        n, opt = struct.unpack_from("<H", b, pe + 6)[0], struct.unpack_from("<H", b, pe + 20)[0]
        self.base = struct.unpack_from("<I", b, pe + 24 + 28)[0]
        self.secs = []
        for i in range(n):
            nm, vs, va, rs, rp = struct.unpack_from("<8sIIII", b, pe + 24 + opt + 40 * i)
            self.secs.append((nm.rstrip(b"\0").decode("latin-1"), va + self.base, vs, rs, rp))
        self.dirs = [struct.unpack_from("<II", b, pe + 24 + 96 + 8 * i) for i in range(16)]
        self._imports()

    def region(self, va):
        for nm, lo, vs, rs, _ in self.secs:
            if lo <= va < lo + max(vs, rs):
                return nm
        return None

    def off(self, va):
        for _, lo, vs, rs, rp in self.secs:
            if lo <= va < lo + rs:
                return rp + va - lo
        return None

    def read(self, va, n):
        o = self.off(va)
        return b"" if o is None else self.b[o:o + n]

    def u32(self, va):
        r = self.read(va, 4)
        return struct.unpack("<I", r)[0] if len(r) == 4 else None

    def cstr(self, va):
        o = self.off(va)
        return self.b[o:self.b.index(b"\0", o)].decode("latin-1")

    def _imports(self):
        """self.imports = [(dll, [(slot va, name or None, hint or ordinal)])]; self.iat = {slot: (dll, name or '#ordinal')}"""
        self.imports, self.iat = [], {}
        d = self.dirs[1][0] + self.base
        while self.dirs[1][0]:
            ilt, _ts, _fc, nm, iat = struct.unpack("<IIIII", self.read(d, 20))
            d += 20
            if not nm:
                break
            dll, L, k = self.cstr(nm + self.base), [], 0
            while True:
                v = self.u32((ilt or iat) + self.base + 4 * k)
                if not v:
                    break
                slot = iat + self.base + 4 * k
                if v >> 31:
                    L.append((slot, None, v & 0xFFFF))
                else:
                    L.append((slot, self.cstr(v + 2 + self.base), struct.unpack("<H", self.read(v + self.base, 2))[0]))
                self.iat[slot] = (dll, L[-1][1] or "#%d" % L[-1][2])
                k += 1
            self.imports.append((dll, L))

    def thunk(self, va):
        """The IAT slot of a `jmp dword ptr [slot]` at va, or None."""
        r = self.read(va, 6)
        if len(r) == 6 and r[:2] == b"\xff\x25":
            s = struct.unpack_from("<I", r, 2)[0]
            return s if s in self.iat else None
        return None


class Obj:
    """One i386 COFF object. secs: [(name, vsize, vaddr, size, raw, relptr, lineptr, nreloc, nline, characteristics)];
    syms: {index: (name, section, value, storage class, is_function)}. weak: {index: the weak name itself}; syms gives its default, which
    counts only when no object defines the weak name."""
    __slots__ = ("b", "secs", "syms", "weak")

    def __init__(self, b):
        self.b = b
        _, n, _, symp, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
        self.secs = [struct.unpack_from("<8sIIIIIIHHI", b, 20 + opt + 40 * i) for i in range(n)]
        st = symp + 18 * nsym
        self.syms, skip, weak = {}, 0, []
        for i, (raw, val, sec, typ, scl, naux) in enumerate(struct.iter_unpack("<8sIhHBB", b[symp:st])):
            if skip:
                skip -= 1
                continue
            skip = naux
            if raw[:4] == b"\0\0\0\0":
                o = st + struct.unpack_from("<I", raw, 4)[0]
                nm = b[o:b.index(b"\0", o)].decode("latin-1")
            else:
                nm = raw.rstrip(b"\0").decode("latin-1")
            self.syms[i] = (nm, sec, val, scl, (typ >> 4) == 2)
            if scl == 105 and sec == 0 and naux:
                weak.append((i, struct.unpack_from("<I", b, symp + 18 * (i + 1))[0]))
        self.weak = {i: self.syms[i][0] for i, _ in weak}
        for i, d in weak:                       # a weak name (`??_EX` for a class without new[]) stands for its default (`??_GX`) here
            if d in self.syms:
                self.syms[i] = self.syms[d][:3] + (105, self.syms[d][4])
        here = {s[0]: s for s in self.syms.values() if s[1] > 0 and s[3] == 2}
        for i, s in self.syms.items():          # VC7.1 writes a second, undefined entry for a `??_GX` that the object defines itself
            if s[1] == 0 and s[2] == 0 and s[0] in here:
                self.syms[i] = here[s[0]][:3] + (s[3], here[s[0]][4])

    def data(self, k):
        s = self.secs[k - 1]
        return self.b[s[4]:s[4] + s[3]] if s[4] else b"\0" * s[3]

    def relocs(self, k):
        s = self.secs[k - 1]
        return [struct.unpack_from("<IIH", self.b, s[5] + 10 * r) for r in range(s[7])]


def read_rows(path):
    """{addr: (kind, [included rows])} from rows.tsv."""
    out = {}
    for l in open(path, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        out[q[0]] = (q[1], [x for x in q[4].split(",") if x])
    return out


def link_set(rows, objdir, slf=None):
    """(objects in the link, {object: rows its code holds}). As probe/analyze.py: a fat row replaces the parents it includes,
    a thin row (never compiled) sits in the object of the row it includes, a library row has no object.
    slf (self.tsv): a parent whose function the fat row's object does not define keeps its own object."""
    objs = {f[:-4] for f in os.listdir(objdir) if f.endswith(".obj")}
    fat_of = {}
    for a, (k, inc) in rows.items():
        if k == "fat":
            here = None
            for p in inc:
                if slf and p in slf and a in objs and p in objs:
                    here = here or {blank(s[0]) for s in Obj(open(f"{objdir}/{a}.obj", "rb").read()).syms.values() if s[1] > 0 and s[3] in (2, 3)}
                    if blank(slf[p]) not in here:
                        continue
                fat_of.setdefault(p, a)

    def home(a, depth=0):
        k, inc = rows.get(a, (None, []))
        if k is None or k == "library" or depth > 5:
            return None
        if k == "thin":
            return home(inc[0], depth + 1) if inc and not inc[0].startswith("?") else None
        if a in fat_of:
            return home(fat_of[a], depth + 1)
        return a if a in objs else None

    covers = collections.defaultdict(set)
    for a in rows:
        o = home(a)
        if o:
            covers[o].add(a)
    return sorted(objs - set(fat_of)), covers


def loose_names(paths):
    """external names that vendor objects (gen_vendor_objs.py) define"""
    return {s[0] for p in paths for s in Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2}


def lib_index(rsp, more=()):
    """every external name that the libraries of the link offer: rsp lists libraries, more are others (the linker's own index at the head of each file)"""
    out = set()
    for p in open(rsp).read().split() + list(more):
        b = open(p, "rb").read()
        if b[:8] != b"!<arch>\n" or b[8:24].rstrip() != b"/":
            raise SystemExit(f"{p}: no index")
        out |= {x.decode("latin-1") for x in b[72 + 4 * struct.unpack_from(">I", b, 68)[0]:68 + int(b[56:66])].split(b"\0") if x}
    return out


def own_name(row):
    """The name a build copy gives to a function whose self name belongs to several rows: from its address, visibly generated."""
    return "__lkfn_" + row


def var_name(va):
    """The name a build copy gives to a file-local variable that gets the one storage at retail's address."""
    return "__lkvar_%08x" % va


def vft_name(va):
    """The name a build copy gives to retail's class table at va when the name in the objects means several tables."""
    return "__lkvft_%08x" % va


def own_row(name):
    """The row such a name means, or None."""
    return name[7:] if name.startswith("__lkfn_") else None


def read_self(path):
    return dict(l.split("\t")[:2] for l in open(path, encoding="utf-8").read().splitlines() if "\t" in l)


def library_claims(root):
    """{address: claim} of every landed row that is library code: the stub's `// Toolchain-library:` / `// Vendor-library:` line, the
    `// Vendor-proof:` line of vendor source that landed as compiled C++, and library_signatures.tsv for CRT source that did.
    Of twins with equal bytes only the stub has the name: a compiled row whose proof names a stub's symbol is another function."""
    import sys
    sys.path.insert(0, f"{root}/tools/decomp_pipeline/libsig")
    import lib_verify as LV
    orc = lambda n: [l.split("\t") for l in open(f"{root}/rebuild/oracles/{n}", encoding="utf-8").read().splitlines()[1:]]
    vendor, out, stub = {q[0] for q in orc("vendor_signatures.tsv")}, {}, set()
    ps = open(f"{root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
    for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
        if kv.get("Grade") == "toolchain_library" or kv.get("Address") in vendor:
            c = LV.parse_claim(open(f"{root}/rebuild/src/compiled/{kv['Source']}", encoding="utf-8", errors="replace").read())
            if c:
                out[int(kv["Address"], 16)] = c
                if kv.get("Grade") == "toolchain_library":
                    stub.add(int(kv["Address"], 16))
    for q in orc("library_signatures.tsv"):
        out.setdefault(int(q[0], 16), dict(lib=q[2].split("/")[-1], member=q[3], symbol=q[4], length=int(q[1]), address=int(q[0], 16)))
    names = {(out[t]["lib"], out[t]["symbol"]) for t in stub}
    return {t: c for t, c in out.items() if t in stub or (c["lib"], c["symbol"]) not in names}
