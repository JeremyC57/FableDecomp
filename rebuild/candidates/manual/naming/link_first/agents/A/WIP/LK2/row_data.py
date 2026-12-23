#!/usr/bin/env python3
"""row_data.py <object of a row> <row address> <Fable.exe>                       one row, for the landing gate
row_data.py --all <objdir> <rows.tsv> <self.tsv> <Fable.exe> --out <file.tsv> [--jobs N]        all rows of a probe folder
What a row's code points at, compared with Fable.exe. The byte check of a row leaves its relocated fields out, so a wrong text or constant passes it. This check follows
each such field to the thing that the object defines, and compares all its bytes with those at the address that retail has in the field:
  string       a text of the source (??_C@), to its end
  constant     a floating point or SSE constant that the compiler made
  exception    the record of a throw or of a catch: the type's name (`.?AV` class, `.?AU` struct), its base classes, its size, and the tables of the function for them
  jump table   a label inside the function itself, or a table of labels
  data         any other read-only data that the object defines (a table, a static const), and the first value of a variable
A pointer inside a thing is followed in the same way. Not compared: names that the object only uses (other checks do that), class tables and their type records, and
functions. A thing of which retail's address cannot be right (code instead of data) is a difference as well.
The row's function is found by its bytes: outside the relocated fields they are retail's at that address. Without such a function the row is not checked: exit 2.
Exit 0: nothing differs; 1: a line for each difference: row, place of the use, kind, name, offset, what retail has, what the object has."""
import argparse
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

PE = None


def show(b, kind):
    """a short form for people; texts only to their end"""
    if kind == "string":
        w = b[1:2] == b"\0" and len(b) > 2
        t = b.decode("utf-16-le", "replace") if w else b.decode("latin-1")
        t = t.split("\0")[0]
        return ("L" if w else "") + repr(t)[:70].replace("\t", " ") if t.isprintable() or any(c in t for c in "\r\n\t") else b[:16].hex()
    if kind == "constant" and len(b) in (4, 8):
        return "%r (%s)" % (struct.unpack("<f" if len(b) == 4 else "<d", b)[0], b[::-1].hex())
    m = re.search(rb"\.\?A[UVTW][ -~]+", b)
    return m[0].decode() if m else b[:16].hex()


def kind_of(n):
    return ("string" if n.startswith("??_C@") else "constant" if re.match(r"__(real|xmm|mask)@", n) else "exception" if n.startswith(("??_R0", "__TI", "__CT", "__catchsym$", "__tryblock", "__ehfuncinfo",
            "__unwindtable", "__catchable")) else "class" if n.startswith(("??_7", "??_8", "??_R")) else "data")


class Row:
    def __init__(self, ob, pe):
        self.ob, self.pe = ob, pe
        self.rel, self.cut = {}, collections.defaultdict(set)
        for s in ob.syms.values():
            if s[1] > 0 and s[3] in (2, 3):
                self.cut[s[1]].add(s[2])

    def relocs(self, k):
        if k not in self.rel:
            self.rel[k] = sorted(self.ob.relocs(k))
        return self.rel[k]

    def retail(self, va, n):
        """n bytes of the loaded image"""
        b = self.pe.read(va, n)
        return b + bytes(n - len(b))

    def fits(self, k, off, end, va):
        """number of relocated fields of [off, end) in section k if the other bytes are retail's at va, else None"""
        a, b = self.ob.data(k)[off:end], self.pe.read(va, end - off)
        fields = [r for r in self.relocs(k) if off <= r[0] < end]
        busy = {i for r in fields for i in range(r[0] - off, r[0] - off + L.REL_SIZE.get(r[2], 4))}
        n = len(a)
        while n > 1 and a[n - 1] in (0xCC, 0x90) and n - 1 not in busy:              # padding behind the function
            n -= 1
        return len(fields) if len(b) >= n and all(i in busy or a[i] == b[i] for i in range(n)) else None

    def functions(self, va):
        """[(relocated fields, length, section, offset)] of the object's functions that can be the row"""
        out = []
        for s in self.ob.syms.values():
            if s[1] > 0 and s[4] and s[3] in (2, 3) and self.ob.secs[s[1] - 1][9] & 0x20:
                end = min([x[2] for x in self.ob.syms.values() if x[1] == s[1] and x[4] and x[2] > s[2]] + [len(self.ob.data(s[1]))])
                n = self.fits(s[1], s[2], end, va)
                if n is not None:
                    out.append((n, end - s[2], s[1], s[2]))
        return sorted(set(out), reverse=True)

    def check(self, va, sec, off, end):
        """[(place of the use, kind, name, offset, retail's, the object's)] for everything that this function leads to"""
        self.out, self.seen, self.count = [], set(), collections.Counter()
        self.follow(sec, off, end, va, None)
        return self.out

    def follow(self, sec, off, end, va, first):
        """the fields of [off, end) of a section that stands at va in retail"""
        ob, data = self.ob, self.ob.data(sec)
        for ra, si, rt in self.relocs(sec):
            if not off <= ra < end or rt not in (6, 0x14):
                continue
            use, s = va + ra - off, ob.syms[si]
            w = self.pe.u32(use)
            if w is None:
                continue
            t = (w + (use + 4 if rt == 0x14 else 0) - struct.unpack_from("<i", data, ra)[0]) & 0xFFFFFFFF        # where retail has the symbol
            at = first or use
            if s[1] <= 0 or ob.weak.get(si):
                continue
            if ob.secs[s[1] - 1][9] & 0x20:              # code: a label of the function itself, a handler, a funclet; other functions are not our business
                if s[1] == self.fn[0] and self.fn[1] <= s[2] < self.fn[2] and not s[4]:
                    self.count["jump table"] += 1
                    if t - self.va == s[2] - self.fn[1]:
                        continue
                    self.out.append((at, "jump table", s[0], 0, "%08x" % t, "%08x" % (self.va + s[2] - self.fn[1])))
                continue
            self.thing(s, t, at)

    def thing(self, s, t, at):
        k = s[1]
        size = len(self.ob.data(k))
        nxt = min([x for x in self.cut[k] if x > s[2]] + [size])
        kind = kind_of(s[0])
        if kind == "class" or (k, s[2], t, at) in self.seen or self.ob.secs[k - 1][0].startswith((b".debug", b".CRT")):
            return
        self.seen.add((k, s[2], t, at))
        self.count[kind] += 1
        a = self.ob.data(k)[s[2]:nxt]
        if nxt < size:                                   # zeros between two things of one section
            n = len(a) - next((i for i, c in enumerate(reversed(a)) if c), 0)
            a = a[:max(n, len(a) - 15)] if len(a) > 4 else a
        if self.pe.region(t) is None:
            self.out.append((at, kind, s[0], 0, "%08x is no address of the exe" % t, show(a, kind)))
            return
        b = bytearray(self.retail(t, len(a)))
        fields = [r for r in self.relocs(k) if s[2] <= r[0] < s[2] + len(a)]
        c = bytearray(a)
        for ra, _, _ in fields:
            c[ra - s[2]:ra - s[2] + 4] = b[ra - s[2]:ra - s[2] + 4]
        if bytes(c) != bytes(b):
            i = next(i for i in range(len(a)) if b[i] != c[i])
            j = 0 if kind in ("string", "constant", "exception") else i & ~3
            r = self.retail(t, max(len(a), 80)) if kind == "string" or s[0].startswith("??_R0") else bytes(b)
            word = (lambda x: "%d type(s) that can catch it" % struct.unpack_from("<I", x)[0]) if s[0].startswith("__CTA") and i < 4 else lambda x: show(x[j:], kind)
            self.out.append((at, kind, s[0], i, word(r), word(a)))
        self.follow(k, s[2], s[2] + len(a), t, at)

    def row(self, va):
        """(differences, number of things compared by kind) of the row at va; None when no function of the object has its bytes. Of several functions with these bytes
        (short ones) the one with the fewest differences counts"""
        best = None
        fs = self.functions(va)
        for n, size, k, off in [f for f in fs if f[:2] == fs[0][:2]]:
            self.va, self.fn = va, (k, off, off + size)
            r = self.check(va, k, off, off + size), dict(self.count)
            if best is None or len(r[0]) < len(best[0]):
                best = r
        return best


def one(job):
    path, rows = job
    r = Row(L.Obj(open(path, "rb").read()), PE)
    return [(x, r.row(int(x, 16))) for x in rows]


def lines(x, out):
    return ["\t".join((x, "%08x" % at, kind, name, "%x" % i, a, b)) for at, kind, name, i, a, b in out]


HEAD = "row\tuse\tkind\tname_in_the_object\toffset\tretail\tobject"


def main():
    global PE
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--out")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("what", nargs="+")
    a = ap.parse_args()
    if not a.all:
        path, row, exe = a.what
        PE = L.PE(exe)
        x = "%08x" % int(row, 16)
        got = one((path, [x]))[0][1]
        if got is None:
            print(f"ROW DATA {x}: not checked, no function of the object has retail's bytes there")
            return 2
        for l in lines(x, got[0]):
            print("  " + l.replace("\t", "  "))
        print(f"ROW DATA {x}: {'DIFFERS in ' + str(len(got[0])) + ' places' if got[0] else 'OK'}; compared: " + (", ".join(f"{k} {v}" for k, v in sorted(got[1].items())) or "nothing to compare"))
        return bool(got[0])
    objdir, rows, slf, exe = a.what
    PE = L.PE(exe)
    objs, covers = L.link_set(L.read_rows(rows), objdir, L.read_self(slf))
    n, res, miss = collections.Counter(), [], []
    with mp.get_context("fork").Pool(a.jobs) as p:
        for r in p.imap(one, [(f"{objdir}/{o}.obj", sorted(covers.get(o, ()))) for o in objs], chunksize=100):
            for x, got in r:
                if got is None:
                    miss.append(x)
                    continue
                n["rows"] += 1
                n["rows with a difference"] += bool(got[0])
                n.update(got[1])
                res += lines(x, got[0])
    with open(a.out, "w", encoding="utf-8") as f:
        f.write(HEAD + "\n" + "".join(l + "\n" for l in sorted(res)))
    print(f"rows compared {n['rows']}, without a function of these bytes {len(miss)} {miss[:5]}; things compared: " + ", ".join(f"{k} {v}" for k, v in sorted(n.items()) if not k.startswith("rows")))
    print(f"rows with a difference {n['rows with a difference']}, differences {len(res)}: " + ", ".join(f"{k} {v}" for k, v in collections.Counter(l.split("\t")[2] for l in res).most_common()))
    return bool(res)


if __name__ == "__main__":
    sys.exit(main())
